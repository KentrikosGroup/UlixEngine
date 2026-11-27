#pragma once
#include <ulix/requires.hpp>
#include <ulix/types.hpp>
#include <ulix/color.hpp>
#include <ulix/element.hpp>
#include <ulix/align.hpp>

namespace ulx {
    class scene {
        vec<element> m_elements;
        color        m_back_color;
        u8           m_align   = aligndef;
        u32          m_padding = 5;
        box          m_box     = nonbox;

        public: scene() = default;

        public: template<typename _element>
                requires ulx::expect<_element, element>
        inline constexpr auto child(_element&& element) -> scene& {
            m_elements.push_back(std::forward<_element>(element));

            return *this;
        }

        public: inline constexpr auto back(const color& color) -> scene& {
            m_back_color = color;
            return *this;
        }

        public: inline constexpr auto back(f32 r, f32 g, f32 b, f32 a = 255) -> scene& {
            m_back_color = {r, g, b, a};
            return *this;
        }

        public: inline constexpr auto align(u8 align) -> scene& {
            this->m_align = align;
            return *this;
        }

        public: inline constexpr auto pad(u32 padding) -> scene& {
            m_padding = padding;
            return *this;
        }

        public: inline constexpr auto box(box box) -> scene& {
            this->m_box = box;
            return *this;
        }

        public: inline constexpr auto get_elements() -> vec<element>& { return m_elements; }
        public: inline constexpr auto get_back_color() const -> const color& { return m_back_color; }
        public: inline constexpr auto get_alignment() const -> u8 { return m_align; }
        public: inline constexpr auto get_padding() const -> u32 { return m_padding; }
        public: inline constexpr auto get_layout() const -> ulx::box { return m_box; }
    };
}
