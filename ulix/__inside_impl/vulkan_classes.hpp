#pragma once
#define NOMINMAX
#define WIN32_LEAN_AND_MEAN
#define VK_USE_PLATFORM_WIN32_KHR

#include <windows.h>
#include <vulkan/vulkan_core.h>
#include <ulix/types.hpp>
#include <ulix/__inside_impl/log_utils.hpp>

namespace ulx::vkc {
    struct queue_family_indices final {
        opt<u32> graphics_queue_family_index;
        opt<u32> present_queue_family_index;

        inline constexpr auto is_complete() const noexcept -> bool {
            return graphics_queue_family_index.has_value() &&
                    present_queue_family_index.has_value();
        }
    };

    struct swapchain_support_details final {
        VkSurfaceCapabilitiesKHR surface_capabilities;
        dynarr<VkSurfaceFormatKHR> surface_formats;
        dynarr<VkPresentModeKHR> present_modes;

        inline constexpr swapchain_support_details() noexcept = default;
        inline constexpr swapchain_support_details(VkPhysicalDevice device, VkSurfaceKHR window_surface) noexcept {
            vkGetPhysicalDeviceSurfaceCapabilitiesKHR(device, window_surface, &surface_capabilities);

            u32 surface_format_count = 0;
            vkGetPhysicalDeviceSurfaceFormatsKHR(device, window_surface, &surface_format_count, VK_NULL_HANDLE);
            if (surface_format_count) {
                surface_formats.resize(surface_format_count);
                vkGetPhysicalDeviceSurfaceFormatsKHR(device, window_surface, &surface_format_count, surface_formats.data());
            }

            u32 present_mode_count = 0;
            vkGetPhysicalDeviceSurfacePresentModesKHR(device, window_surface, &present_mode_count, VK_NULL_HANDLE);
            if (present_mode_count) {
                present_modes.resize(present_mode_count);
                vkGetPhysicalDeviceSurfacePresentModesKHR(device, window_surface, &present_mode_count, present_modes.data());
            }
        }

        inline constexpr auto is_adequate() noexcept -> bool {
            return !surface_formats.empty() &&
                    !present_modes.empty();
        }
    };

    struct physical_device_info final {
        VkPhysicalDeviceProperties properties;
        VkPhysicalDeviceMemoryProperties memory_properties;
        VkPhysicalDeviceFeatures features;
        queue_family_indices queue_family_indices;
        swapchain_support_details swapchain_details;
        bool extension_support;

        inline constexpr physical_device_info() = default;
        inline constexpr physical_device_info(VkPhysicalDevice device, VkSurfaceKHR surface) noexcept {
            vkGetPhysicalDeviceProperties(device, &properties);
            vkGetPhysicalDeviceMemoryProperties(device, &memory_properties);
            vkGetPhysicalDeviceFeatures(device, &features);

            u32 queue_family_count = 0;
            vkGetPhysicalDeviceQueueFamilyProperties(device, &queue_family_count, VK_NULL_HANDLE);
            dynarr<VkQueueFamilyProperties> queue_family_properties_list = dynarr<VkQueueFamilyProperties>(queue_family_count);
            vkGetPhysicalDeviceQueueFamilyProperties(device, &queue_family_count, queue_family_properties_list.data());

            for (u64 i = 0; i < queue_family_count; i++) {
                if (queue_family_properties_list[i].queueFlags & VK_QUEUE_GRAPHICS_BIT)
                    queue_family_indices.graphics_queue_family_index = i;

                VkBool32 present_queue_family_support = false;
                vkGetPhysicalDeviceSurfaceSupportKHR(device, i, surface, &present_queue_family_support);
                if (present_queue_family_support) queue_family_indices.present_queue_family_index = i;
                if (queue_family_indices.is_complete()) break;
            }

            extension_support = check_extension_support(device);
            if (!extension_support) return;
            swapchain_details = swapchain_support_details(device, surface);
        }

        inline constexpr auto get_unique_queue_family_indices() noexcept -> set<u32> {
            set<u32> unique_queue_family_indices = {
                queue_family_indices.graphics_queue_family_index.value(),
                queue_family_indices.present_queue_family_index.value()
            };

            return unique_queue_family_indices;
        }

        inline constexpr auto match_gpu_type(VkPhysicalDeviceType gpu_type) const noexcept -> bool {
            return properties.deviceType == gpu_type;
        }

        inline constexpr auto is_suitable() noexcept -> bool {
            return (
                 match_gpu_type(VK_PHYSICAL_DEVICE_TYPE_INTEGRATED_GPU) ||
                 match_gpu_type(VK_PHYSICAL_DEVICE_TYPE_DISCRETE_GPU)
            ) && features.geometryShader && features.tessellationShader &&
                 queue_family_indices.is_complete() &&
                 extension_support &&
                 swapchain_details.is_adequate() &&
                 features.samplerAnisotropy;
        }

        inline constexpr auto check_extension_support(VkPhysicalDevice device) noexcept -> bool {
            u32 extension_count = 0;
            vkEnumerateDeviceExtensionProperties(device, VK_NULL_HANDLE, &extension_count, VK_NULL_HANDLE);
            dynarr<VkExtensionProperties> available_extensions = dynarr<VkExtensionProperties>(extension_count);
            vkEnumerateDeviceExtensionProperties(device, VK_NULL_HANDLE, &extension_count, available_extensions.data());

            for (const auto& extension : available_extensions) {
                if (std::strcmp(extension.extensionName, VK_KHR_SWAPCHAIN_EXTENSION_NAME) == 0)
                    return true;
            }
            return false;
        }
    };

    struct device_queues final {
        VkQueue graphics_queue;
        VkQueue present_queue;

        inline constexpr device_queues() = default;
        inline constexpr device_queues(VkDevice logical_device, const physical_device_info& device_infos) noexcept {
            vkGetDeviceQueue(logical_device, device_infos.queue_family_indices.graphics_queue_family_index.value(), 0, &graphics_queue);
            vkGetDeviceQueue(logical_device, device_infos.queue_family_indices.present_queue_family_index.value(), 0, &present_queue);
        }
    };

    struct buffer final {
        VkBuffer       m_buffer = VK_NULL_HANDLE;
        VkDeviceMemory m_memory;
        VkDeviceSize   m_size;

        inline constexpr buffer() noexcept = default;
        inline constexpr buffer(VkPhysicalDevice physical_device, VkDevice logical_device, VkDeviceSize size, VkBufferUsageFlags usage, VkMemoryPropertyFlags properties) noexcept: m_size(size) {
            VkBufferCreateInfo buffer_create_info{};
            buffer_create_info.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO;
            buffer_create_info.size = size;
            buffer_create_info.usage = usage;
            buffer_create_info.sharingMode = VK_SHARING_MODE_EXCLUSIVE;
            log::uassert(vkCreateBuffer(logical_device, &buffer_create_info, nullptr, &m_buffer) == VK_SUCCESS,
                "create buffer failed");

            VkMemoryRequirements buffer_memory_requirements;
            vkGetBufferMemoryRequirements(logical_device, m_buffer, &buffer_memory_requirements);

            VkMemoryAllocateInfo buffer_memory_allocate_info{};
            buffer_memory_allocate_info.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
            buffer_memory_allocate_info.allocationSize = buffer_memory_requirements.size;
            buffer_memory_allocate_info.memoryTypeIndex = find_memory_type(physical_device, buffer_memory_requirements.memoryTypeBits, properties);
            log::uassert(vkAllocateMemory(logical_device, &buffer_memory_allocate_info, nullptr, &m_memory) == VK_SUCCESS,
                "allocate buffer memory failed");

            log::uassert(vkBindBufferMemory(logical_device, m_buffer, m_memory, 0) == VK_SUCCESS,
                "bind buffer memory failed");
        }

        inline constexpr auto map_memory(VkDevice device, const void* data, VkDeviceSize size) noexcept -> void {
            void* dst_data;
            vkMapMemory(device, m_memory, 0, size, 0, &dst_data);
                memcpy(dst_data, data, static_cast<u64>(size));
            vkUnmapMemory(device, m_memory);
        }

        inline constexpr auto copy_buffer_to(const buffer& buffer, VkDevice device, VkCommandPool command_pool, VkQueue graphics_queue, VkDeviceSize size) noexcept -> void {
            VkCommandBufferAllocateInfo command_buffer_allocate_info{};
            command_buffer_allocate_info.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
            command_buffer_allocate_info.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
            command_buffer_allocate_info.commandBufferCount = 1;
            command_buffer_allocate_info.commandPool = command_pool;

            VkCommandBuffer command_buffer;
            vkAllocateCommandBuffers(device, &command_buffer_allocate_info, &command_buffer);

            VkCommandBufferBeginInfo command_buffer_begin_info{};
            command_buffer_begin_info.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
            command_buffer_begin_info.flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT;
            vkBeginCommandBuffer(command_buffer, &command_buffer_begin_info);

            VkBufferCopy buffer_copy_region{};
            buffer_copy_region.srcOffset = 0;
            buffer_copy_region.dstOffset = 0;
            buffer_copy_region.size = size;
            vkCmdCopyBuffer(command_buffer, m_buffer, buffer.m_buffer, 1, &buffer_copy_region);
            vkEndCommandBuffer(command_buffer);

            VkSubmitInfo submit_info{};
            submit_info.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;
            submit_info.commandBufferCount = 1;
            submit_info.pCommandBuffers = &command_buffer;
            vkQueueSubmit(graphics_queue, 1, &submit_info, VK_NULL_HANDLE);
            vkQueueWaitIdle(graphics_queue);

            vkFreeCommandBuffers(device, command_pool, 1, &command_buffer);
        }

        inline constexpr auto release(VkDevice device) noexcept -> void {
            vkDestroyBuffer(device, m_buffer, nullptr);
            vkFreeMemory(device, m_memory, nullptr);
        }

        inline static auto find_memory_type(VkPhysicalDevice device, u32 type_filter, VkMemoryPropertyFlags properties) noexcept -> u32 {
            VkPhysicalDeviceMemoryProperties physical_device_memory_properties;
            vkGetPhysicalDeviceMemoryProperties(device, &physical_device_memory_properties);

            for (u32 index = 0; index < physical_device_memory_properties.memoryTypeCount; index++) {
                if ((type_filter & (1 << index)) && (physical_device_memory_properties.memoryTypes[index].propertyFlags & properties) == properties) {
                    return index;
                }
            } log::uerror("find suitable memory type failed");
        }

        inline constexpr auto valid() const noexcept -> bool {
            return m_buffer != VK_NULL_HANDLE;
        }
    };

    struct image final {
        VkImage m_image;
        VkImageView m_view;

        inline constexpr image() noexcept = default;
        inline constexpr auto release(VkDevice device) noexcept -> void {
            vkDestroyImageView(device, m_view, VK_NULL_HANDLE);
            vkDestroyImage(device, m_image, VK_NULL_HANDLE);
            m_image = VK_NULL_HANDLE;
            m_view = VK_NULL_HANDLE;
        }
    };

    struct texture final {
        VkImage        m_image = VK_NULL_HANDLE;
        VkImageView    m_view = VK_NULL_HANDLE;
        VkDeviceMemory m_memory = VK_NULL_HANDLE;

        inline constexpr texture() noexcept = default;
        inline constexpr auto release(VkDevice device) noexcept -> void {
            if (m_view != VK_NULL_HANDLE) {
                vkDestroyImageView(device, m_view, VK_NULL_HANDLE);
                m_view = VK_NULL_HANDLE;
            }

            if (m_image != VK_NULL_HANDLE) {
                vkDestroyImage(device, m_image, VK_NULL_HANDLE);
                m_image = VK_NULL_HANDLE;
            }

            if (m_memory != VK_NULL_HANDLE) {
                vkFreeMemory(device, m_memory, VK_NULL_HANDLE);
                m_memory = VK_NULL_HANDLE;
            }
        }
    };
}
