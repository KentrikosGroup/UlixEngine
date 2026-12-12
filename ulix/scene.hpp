#pragma once
#include <ulix/requires.hpp>
#include <ulix/types.hpp>
#include <ulix/color.hpp>
#include <ulix/element.hpp>
#include <ulix/align.hpp>

namespace ulx {
    class scene final {
        vec<element> m_elements;
        color        m_back_color;
        u8           m_align   = aligndef;
        u32          m_pad     = 0;
        box          m_box     = nonbox;

        public: scene() noexcept = default;

        public: template<typename t_element>
            requires ulx::expect<t_element, element>
        inline constexpr auto child(t_element&& element) noexcept -> scene& {
            m_elements.push_back(std::forward<t_element>(element));
            return *this;
        }

        public: template<typename t_back_color>
            requires ulx::expect<t_back_color, element>
        inline constexpr auto back(t_back_color&& color) -> scene& {
            m_back_color = std::forward<t_back_color>(color);
            return *this;
        }

        public: inline constexpr auto back(f32 r, f32 g, f32 b, f32 a = 255) -> scene& {
            m_back_color = {r, g, b, a};
            return *this;
        }

        public: inline constexpr auto align(u8 align) -> scene& {
            m_align = align;
            return *this;
        }

        public: inline constexpr auto pad(u32 pad) -> scene& {
            m_pad = pad;
            return *this;
        }

        public: inline constexpr auto box(box box) -> scene& {
            m_box = box;
            return *this;
        }

        public: inline constexpr auto get_elements() -> vec<element>& { return m_elements; }
        public: inline constexpr auto get_back_color() const -> const color& { return m_back_color; }
        public: inline constexpr auto get_align() const -> u8 { return m_align; }
        public: inline constexpr auto get_pad() const -> u32 { return m_pad; }
        public: inline constexpr auto get_layout() const -> ulx::box { return m_box; }
    };
}
