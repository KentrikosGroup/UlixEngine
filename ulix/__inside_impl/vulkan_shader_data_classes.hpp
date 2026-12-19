#pragma once
#define VK_USE_PLATFORM_WIN32_KHR
#include <vulkan/vulkan.h>
#include <ulix/dynarr.hpp>
#include <ulix/__inside_impl/vulkan_maths.hpp>

namespace ulx::vks {
    enum elemtype {
        charelem,
        svgelem,
        pixmelem,
        shadelem
    };

    struct vertex final {
        vm::vec2 position;
        vm::vec4 color;
        f32 corner_radius;
        vm::vec2 half_size;
        f32 border_width;
        vm::vec4 border_color;
        vm::vec2 center;
        vm::vec2 uv;
        u32 tex_index;
        u8 elemtype;
        vm::vec4 data;

        inline static constexpr auto get_bindingdesc() noexcept -> VkVertexInputBindingDescription {
            VkVertexInputBindingDescription binding_description{};
            binding_description.binding = 0;
            binding_description.stride = sizeof(vertex);
            binding_description.inputRate = VK_VERTEX_INPUT_RATE_VERTEX;

            return binding_description;
        }

        inline static ulx::u32 location = 0;
        template<typename M> inline static constexpr auto attrdesc(VkFormat format, M vertex::*member) noexcept -> VkVertexInputAttributeDescription {
            VkVertexInputAttributeDescription vinput_attrdesc{};
            vinput_attrdesc.location = location;
            vinput_attrdesc.binding = 0;
            vinput_attrdesc.format = format;
            vinput_attrdesc.offset = static_cast<ulx::u32>(reinterpret_cast<std::ptrdiff_t>(&(reinterpret_cast<vertex const volatile*>(0)->*member)));
            location++;

            return vinput_attrdesc;
        }

        inline static constexpr auto get_attrdescs() noexcept -> dynarr<VkVertexInputAttributeDescription> {
            dynarr<VkVertexInputAttributeDescription> descs = {
                attrdesc(VK_FORMAT_R32G32_SFLOAT, &vertex::position),
                attrdesc(VK_FORMAT_R32G32B32A32_SFLOAT, &vertex::color),
                attrdesc(VK_FORMAT_R32_SFLOAT, &vertex::corner_radius),
                attrdesc(VK_FORMAT_R32G32_SFLOAT, &vertex::half_size),
                attrdesc(VK_FORMAT_R32_SFLOAT, &vertex::border_width),
                attrdesc(VK_FORMAT_R32G32B32A32_SFLOAT, &vertex::border_color),
                attrdesc(VK_FORMAT_R32G32_SFLOAT, &vertex::center),
                attrdesc(VK_FORMAT_R32G32_SFLOAT, &vertex::uv),
                attrdesc(VK_FORMAT_R32_UINT, &vertex::tex_index),
                attrdesc(VK_FORMAT_R8_UINT, &vertex::elemtype),
                attrdesc(VK_FORMAT_R32G32B32A32_SFLOAT, &vertex::data)
            };

            return descs;
        }
    };

    struct pushconstant final {
        vm::mat4 projection;
    };
}
