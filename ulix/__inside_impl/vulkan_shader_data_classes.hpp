#pragma once
#define VK_USE_PLATFORM_WIN32_KHR
#include <vulkan/vulkan.h>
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
        ulx::f32 corner_radius;
        vm::vec2 half_size;
        ulx::f32 border_width;
        vm::vec4 border_color;
        vm::vec2 center;
        vm::vec2 uv;
        ulx::u32 tex_index;
        ulx::u8 elemtype;
        vm::vec4 data;

        inline static constexpr auto get_binding_description() noexcept -> VkVertexInputBindingDescription {
            VkVertexInputBindingDescription binding_description{};
            binding_description.binding = 0;
            binding_description.stride = sizeof(vertex);
            binding_description.inputRate = VK_VERTEX_INPUT_RATE_VERTEX;

            return binding_description;
        }

        inline static ulx::u32 location = 0;
        template<typename M> inline static constexpr auto attrdesc(VkFormat format, M vertex::*member) noexcept -> VkVertexInputAttributeDescription {
            VkVertexInputAttributeDescription vertex_input_attribute_description{};
            vertex_input_attribute_description.location = location;
            vertex_input_attribute_description.binding = 0;
            vertex_input_attribute_description.format = format;
            vertex_input_attribute_description.offset = static_cast<ulx::u32>(reinterpret_cast<std::ptrdiff_t>(&(reinterpret_cast<vertex const volatile*>(0)->*member)));
            location++;

            return vertex_input_attribute_description;
        }

        inline static constexpr auto get_attribute_descriptions() noexcept -> ulx::vec<VkVertexInputAttributeDescription> {
            ulx::vec<VkVertexInputAttributeDescription> attribute_descriptions = {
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

            return attribute_descriptions;
        }
    };

    struct pushconstant final {
        vm::mat4 projection;
    };
}
