#pragma once
#include <ulix/element.hpp>
#include <ulix/pixmap.hpp>
#include <ulix/appinfo.hpp>
#include <ulix/renderinfo.hpp>
#include <ulix/wininfo.hpp>
#include <ulix/scene.hpp>
#include <ulix/cursor.hpp>
#include <ulix/path.hpp>
#include <ulix/types.hpp>
#include <ulix/__inside_impl/log_utils.hpp>
#include <ulix/__inside_impl/vulkan_classes.hpp>
#include <ulix/__inside_impl/vulkan_shader_data_classes.hpp>
#include <ulix/__inside_impl/atlas_texture_merger.hpp>
#include <ulix/__inside_impl/texture_image_manager.hpp>

#include <d3d11.h>
#include <dxgi1_2.h>
#include <wrl/client.h>
#undef GetObject

namespace ulx {
    template<typename t_dxobj> using dxptr = Microsoft::WRL::ComPtr<t_dxobj>;

    class context final {
        // texture caches
        private:
            hashmap<element::texture::bitmap, ats::idx> m_bitmap_cache;
            hashmap<element::texture::vector, ats::idx> m_vector_cache;
            hashmap<element::texture::text, ats::idx>   m_font_cache;

            u32 m_atlas_x = 0,
                m_atlas_y = 0;
            u32 m_atlas_index = 1;
            u32 m_atlas_height = 0;

            u32 m_staging_atlas_x = 0,
                m_staging_atlas_y = 0;
            u32 m_staging_atlas_index = 0;
            u32 m_staging_atlas_height = 0;

            constexpr auto save_texture_caches() noexcept -> void;

        // tick callback & configs
        public: using tickcallback = callback<void(context&, u64)>;
        private:
            time<steady> m_lasttime      = steady::now();
            tickcallback m_tickcallback;
            u64          m_delay         = 0;

        // render callback & vulkan datas & scene datas
        public: using rendercallback = renderinfo::render_callback;
        private:
            rendercallback m_rendercallback;

            vec<vks::vertex>  m_vertices;
            vec<u32>          m_indices;
            vks::pushconstant m_pushconstant;

            scene m_scene;
            color m_background_color;
            cursor m_cursor = cursor::resetcur;

            bool m_first = true,
                 m_dirty = false;
        private:
            constexpr auto update_push_constant() noexcept -> void;
            constexpr auto update_scene_objects() noexcept -> void;

            constexpr auto push_elements(
                vec<element>& elements, u32& render_index,
                const size& parent_size, const point& parent_pos,
                box parent_layout, f32 parent_padding,
                f32& x_offset, f32& y_offset, u8 align,
                POINT& cursor_pt, HWND pt_hwnd,
                int left_mouse_state) noexcept -> void;
            constexpr auto push_element(
                const element& elem,
                const size& siz, const point& pos,
                u32& render_index, u32 texture_index,
                ats::uv& uv, u8 elemtype) noexcept -> void;
            constexpr auto compute_layout(
                size& siz, point& pos,
                const size& parent_size, const point& parent_pos,
                box parent_layout,
                f32& x_offset, f32& y_offset,
                f32 padding, u8 align) noexcept -> void;
            constexpr auto event_valid(
                const element::event::pressed& pressed_event,
                const element::event::released& released_event,
                const element::event::hovered& hovered_event) noexcept -> bool;
            constexpr auto read_cache() noexcept -> void;

        // window handle & window configs & native window states
        private:
            u32 m_win_title_h, m_client_title_h;

            HWND m_mainwin = nullptr,
                 m_snapwin = nullptr;
            bool m_mainwin_titled = false,
                 m_mainwin_resizable = false;
            u32  m_mainwin_width = 0,
                 m_mainwin_height = 0;
            size m_mainwin_minsize,
                 m_mainwin_maxsize;

            u32  m_vtitlebar_height,
                 m_vclosebtn_width,
                 m_vminbtn_width,
                 m_vmaxbtn_width;
            bool m_maxtag = false,
                 m_mintag = false,
                 m_restoretag = false;

            constexpr auto create_window(const wininfo& window_info, const appinfo& app_info) noexcept -> void;

        // window interfaces
        public:
            constexpr auto exec() noexcept -> int;
            constexpr auto exit() const noexcept -> void;
            constexpr auto set_tick(const tickcallback& callback, u64 delay) noexcept -> void;

            constexpr auto win_show() const noexcept -> void;
            constexpr auto win_hide() const noexcept -> void;
            constexpr auto win_size() const noexcept -> ulx::size;
            constexpr auto win_pos() const noexcept -> point;
            constexpr auto win_width() const noexcept -> f32;
            constexpr auto win_height() const noexcept -> f32;
            constexpr auto win_x() const noexcept -> f32;
            constexpr auto win_y() const noexcept -> f32;
            constexpr auto win_cursor() const noexcept -> point;
            constexpr auto win_maxed() const noexcept -> bool;
            constexpr auto win_mined() const noexcept -> bool;

            constexpr auto win_resize(const ulx::size& size) noexcept -> void;
            constexpr auto win_move(const point& pos) noexcept -> void;
            constexpr auto win_set_minsize(const ulx::size& size) noexcept -> void;
            constexpr auto win_set_maxsize(const ulx::size& size) noexcept -> void;
            constexpr auto win_max() noexcept -> void;
            constexpr auto win_min() noexcept -> void;
            constexpr auto win_restore() noexcept -> void;

        // vulkan objects & application states
        private:
            VkInstance                 m_vulkan_instance;
            VkDebugUtilsMessengerEXT   m_debug_messenger = VK_NULL_HANDLE;
            VkPhysicalDevice           m_physical_device = VK_NULL_HANDLE;
            VkDevice                   m_logical_device;
            VkSurfaceKHR               m_window_surface;
            VkRenderPass               m_render_pass;
            VkPipelineLayout           m_pipeline_layout;
            VkPipeline                 m_graphics_pipeline;
            VkCommandPool              m_command_pool;
            VkDescriptorSetLayout      m_descriptor_set_layout;
            VkDeviceMemory             m_texture_image_memory;
            VkSampler                  m_texture_image_sampler;
            VkDescriptorUpdateTemplate m_descriptor_update_template = VK_NULL_HANDLE;
            VkDeviceSize               m_vertex_size = 0,
                                       m_index_size = 0,
                                       m_texture_size = 0;
            VkDescriptorPool           m_descriptor_pool;
            VkDeviceMemory             m_shared_memory      = VK_NULL_HANDLE;
            VkFramebuffer              m_shared_framebuffer = VK_NULL_HANDLE;
            HANDLE                     m_shared_handle      = nullptr;


            vkc::buffer                m_texture_buffer,
                                       m_vertex_buffer,
                                       m_index_buffer;
            vkc::physical_device_info  m_physical_device_infos;
            vkc::device_queues         m_device_queues;
            vkc::image                 m_shared_image;


            vec<pixmap>                m_texture_image_pixmaps;
            vec<VkDescriptorSet>       m_descriptor_sets;
            vec<vkc::image>            m_texture_images;
            vec<VkCommandBuffer>       m_command_buffers;
            vec<VkSemaphore>           m_image_available_semaphores;
            vec<VkFence>               m_in_flight_fences;
            vec<VkSemaphore>           m_render_finished_semaphores;
            vec<vec<VkSemaphore>>      m_pending_semaphores;
            vec<VkDescriptorImageInfo> m_descriptor_image_infos;

            path                       m_cache_path;
            stablestr<>                m_appid;
            bool                       m_texture_pushtag = true;
            u32                        m_max_frames = 2,
                                       m_current_frame = 0;

            constexpr auto render_frame() noexcept -> void;
            constexpr auto create_vulkan_objects(const appinfo& application_info, const renderinfo& render_info) noexcept -> void;
            constexpr auto destroy_vulkan_objects() noexcept -> void;
            constexpr auto record_command_buffer(VkCommandBuffer command_buffer, u32 image_index) noexcept -> void;
            constexpr auto create_vulkan_instance() noexcept -> void;
            constexpr auto create_debug_messenger() noexcept -> void;
            constexpr auto destroy_debug_utils_messenger() noexcept -> void;
            constexpr auto populate_debug_messenger_create_info(VkDebugUtilsMessengerCreateInfoEXT& debug_utils_messenger_create_info) noexcept -> void;
            constexpr auto select_physical_device() noexcept -> void;
            constexpr auto create_logical_device() noexcept -> void;
            constexpr auto create_window_surface() noexcept -> void;
            constexpr auto create_shader_module(unsigned char* code, unsigned int length) noexcept -> VkShaderModule;
            constexpr auto populate_pipeline_shader_stage_create_info(VkPipelineShaderStageCreateInfo& create_info, VkShaderModule shader_module, VkShaderStageFlagBits stage) noexcept -> void;
            constexpr auto create_graphics_pipeline() noexcept -> void;
            constexpr auto create_render_pass() noexcept -> void;
            constexpr auto create_swapchain_frame_buffers() noexcept -> void;
            constexpr auto create_command_pool() noexcept -> void;
            constexpr auto create_command_buffers() noexcept -> void;
            constexpr auto create_sync_objects() noexcept -> void;
            constexpr auto create_texture_buffer() noexcept -> void;
            constexpr auto create_vertex_buffer() noexcept -> void;
            constexpr auto create_index_buffer() noexcept -> void;
            constexpr auto update_object_buffers() noexcept -> void;
            constexpr auto create_descriptor_set_layout() noexcept -> void;
            constexpr auto create_descriptor_pools() noexcept -> void;
            constexpr auto map_texture_images() noexcept -> void;
            constexpr auto create_texture_image(u64 index) noexcept -> VkMemoryRequirements;
            constexpr auto create_texture_image_views() noexcept -> void;
            constexpr auto create_texture_image_sampler() noexcept -> void;
            constexpr auto push_texture_image(const pixmap& pixmap) noexcept -> void;
            constexpr auto push_texture_images() noexcept -> void;
            constexpr auto recreate_texture_buffer() noexcept -> void;
            constexpr auto create_texture_images() noexcept -> VkDeviceSize;
            constexpr auto update_texture_images(ulx::size& siz, const element& object, u32& texture_index, u8& elemtype) noexcept -> ats::uv;
            constexpr auto create_descriptor_update_template() noexcept -> void;
            constexpr auto update_texture_descriptors() noexcept -> void;
            constexpr auto create_render_finished_semaphores() noexcept -> void;
            constexpr auto init_descriptor_image_infos() noexcept -> void;
            constexpr auto create_shared_image() noexcept -> void;
            constexpr auto allocate_shared_image_memory() noexcept -> void;
            constexpr auto create_shared_image_view() noexcept -> void;
            constexpr auto create_shared_framebuffer() noexcept -> void;


        // DXGI objects
        private:
            ID3D11Device*           m_d3d_device                = nullptr;
            ID3D11DeviceContext*    m_d3d_device_context        = nullptr;
            IDXGISwapChain1*        m_swapchain                 = nullptr;
            ID3D11RenderTargetView* m_render_target_view        = nullptr;
            ID3D11Texture2D*        m_shared_texture            = nullptr;
            ID3D11RenderTargetView* m_shared_render_target_view = nullptr;

            constexpr auto create_d3d_objects() noexcept -> void;
            constexpr auto create_render_target_view() noexcept -> void;
            constexpr auto create_swapchain() noexcept -> void;
            constexpr auto check_shared_image_support() noexcept -> void;
            constexpr auto resize_swapchain() noexcept -> void;
            constexpr auto create_shared_texture() noexcept -> void;

        private:
            static constexpr auto WINAPI win32_process(HWND hwnd, UINT message, WPARAM wparam, LPARAM lparam) noexcept -> LRESULT;
            static constexpr auto CALLBACK snapwin_process(HWND hwnd, UINT message, WPARAM wparam, LPARAM lparam) noexcept -> LRESULT;
            static constexpr VKAPI_ATTR auto VKAPI_CALL debug_callback(VkDebugUtilsMessageSeverityFlagBitsEXT message_severity, [[maybe_unused]] VkDebugUtilsMessageTypeFlagsEXT message_type, const VkDebugUtilsMessengerCallbackDataEXT* callback_data, [[maybe_unused]] auto* user_data) noexcept -> VkBool32;

        public:
            inline constexpr context() noexcept = default;
            constexpr context(const appinfo& appinfo, const wininfo& wininfo, const renderinfo& renderinfo) noexcept;
            constexpr ~context() noexcept;
    };
}
