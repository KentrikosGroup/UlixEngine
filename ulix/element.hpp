#pragma once
#include <utility>
#include <variant>
#include <ulix/callback.hpp>
#include <ulix/cursor.hpp>
#include <ulix/font.hpp>
#include <ulix/box.hpp>
#include <ulix/point.hpp>
#include <ulix/requires.hpp>
#include <ulix/size.hpp>
#include <ulix/color.hpp>
#include <ulix/align.hpp>
#include <ulix/pack.hpp>
#include <ulix/path.hpp>

#define ulx_lambda_when (ulx::element& slf)
#define ulx_lambda_else (ulx::element& slf)

namespace ulx {
    class context;
    class element {
        public: struct texture final {
            using none = std::monostate;
            using bitmap = path;
            using vector = pack<path, size>;
            using text = pack<u8char, font>;
            using variant = std::variant<none, bitmap, vector, text>;
        };

        public: struct event final {
            using callback = ulx::callback<void(element&)>;
            using mouse = ulx::callback<void(context&, element&)>;
            using released = mouse;
            using pressed = mouse;
            using hovered = mouse;
        };

        private:
        strvw        m_id;
        vec<element> m_elements;
        vec<element> m_shadows;

        point m_pos = {0, 0};
        size  m_size = {0, 0};
        u8    m_align = aligndef;
        f32   m_padding = 0;
        box   m_box = nonbox;

        color m_back_color = color::empty();
        color m_border_color = color::empty();
        f32   m_corner_radius = 0;
        f32   m_border_width = 0;

        event::released m_released;
        event::pressed  m_pressed;
        event::hovered  m_hovered;

        texture::variant m_texture;
        cursor    m_curs      = arrowcur;
        vm::vec4 m_data      = {1.0f, 0, 1, 0};
        bool      m_is_shadow = false;
        bool      m_staging = false;

        public: inline constexpr element() noexcept = default;
        public: inline constexpr element(strvw id) noexcept: m_id(id) {}

        public: inline constexpr auto id(strvw id) noexcept -> element& {
            this->m_id = id;
            return *this;
        }

        public: template<typename t_back_color>
            requires expect<t_back_color, color>
        inline constexpr auto back(t_back_color&& color) noexcept -> element& {
            m_back_color = std::forward<t_back_color>(color);
            return *this;
        }

        public: inline constexpr auto back(f32 r, f32 g, f32 b, f32 a = 255) noexcept -> element& {
            m_back_color = {r, g, b, a};
            return *this;
        }

        public: template<typename t_border_color>
            requires expect<t_border_color, color>
        inline constexpr auto border(t_border_color&& color) noexcept -> element& {
            m_border_color = std::forward<t_border_color>(color);
            return *this;
        }

        public: inline constexpr auto border(f32 r, f32 g, f32 b, f32 a = 255) noexcept -> element& {
            m_border_color = {r, g, b, a};
            return *this;
        }

        public: inline constexpr auto corner(f32 radius) noexcept -> element& {
            m_corner_radius = radius;
            return *this;
        }

        public: inline constexpr auto border(f32 width) noexcept -> element& {
            m_border_width = width;
            return *this;
        }

        public: template<typename t_size>
            requires expect<t_size, size>
        inline constexpr auto size(t_size&& siz) noexcept -> element& {
            m_size = std::forward<t_size>(siz);
            return *this;
        }

        public: inline constexpr auto size(f32 w, f32 h) noexcept -> element& {
            m_size = {w, h};
            return *this;
        }

        public: template<typename t_pos>
            requires expect<t_pos, point>
        inline constexpr auto pos(t_pos&& pos) noexcept -> element& {
            m_pos = std::forward<t_pos>(pos);
            return *this;
        }

        public: inline constexpr auto pos(f32 x, f32 y) noexcept -> element& {
            this->m_pos = {x, y};
            return *this;
        }

        public: template<typename t_child_element>
            requires expect<t_child_element, element>
        inline constexpr auto child(t_child_element&& obj) noexcept -> element& {
            m_elements.push_back(std::forward<t_child_element>(obj));
            return *this;
        }

        public: inline constexpr auto staging() noexcept -> element& {
            m_staging = true;
            return *this;
        }

        public: template<typename t_bitmap_path>
            requires expect<t_bitmap_path, path>
        inline constexpr auto tex(t_bitmap_path&& bitmap, bool staging = false, f32 sigma = 1.0f, u32 radius = 0, u32 taps = 1) noexcept -> element& {
            m_texture.emplace<texture::bitmap>(std::forward<t_bitmap_path>(bitmap));
            m_data = {sigma, f32(radius), f32(taps), 0};
            m_staging = staging;
            return *this;
        }

        public: template<typename t_svg_path, typename t_size>
            requires expect<t_svg_path, path> && expect<t_size, ulx::size>
        inline constexpr auto tex(t_svg_path&& svg, t_size&& size, bool staging = false) noexcept -> element& {
            m_size = std::forward<t_size>(size);
            m_texture.emplace<texture::vector>(std::forward<t_svg_path>(svg), m_size);
            m_staging = staging;
            return *this;
        }

        public: template<typename t_svg_path>
            requires expect<t_svg_path, path>
        inline constexpr auto icon(strvw id, t_svg_path&& svg, const ulx::size& s, bool staging = false) noexcept -> element& {
            return child(element()
                    .back(color::empty())
                    .size(s)
                    .pos(point::center_to(s, m_size))
                    .tex(std::forward<t_svg_path>(svg), s)
                    .when(staging, [] ulx_lambda_when { slf.staging(); })
            );
        }

        public: template<typename t_font>
            requires expect<t_font, font>
        inline constexpr auto tex(u8char chr, t_font&& font = {}, bool staging = false) noexcept -> element& {
            m_texture.emplace<texture::text>(chr, std::forward<t_font>(font));
            m_staging = staging;
            return *this;
        }

        public: inline constexpr auto align(u8 alignment) noexcept -> element& {
            this->m_align = alignment;
            return *this;
        }

        public: inline constexpr auto pad(f32 padding) noexcept -> element& {
            m_padding = padding;
            return *this;
        }

        public: inline constexpr auto box(box box) noexcept -> element& {
            m_box = box;
            return *this;
        }

        public: template<typename t_released_event>
            requires expect<t_released_event, event::released>
        inline constexpr auto released(t_released_event&& event) noexcept -> element& {
            m_released = std::forward<t_released_event>(event);
            return *this;
        }

        public: template<typename t_pressed_event>
            requires expect<t_pressed_event, event::pressed>
        inline constexpr auto pressed(t_pressed_event&& event) noexcept -> element& {
            m_pressed = std::forward<t_pressed_event>(event);
            return *this;
        }

        public: template<typename t_hovered_event>
            requires expect<t_hovered_event, event::hovered>
        inline constexpr auto hovered(t_hovered_event&& event) noexcept -> element& {
            m_hovered = std::forward<t_hovered_event>(event);
            return *this;
        }

        public: inline constexpr auto call(const event::callback& cb) noexcept -> element& {
            cb(*this);
            return *this;
        }

        public: inline constexpr auto when(bool cond, const event::callback& cb) noexcept -> element& {
            if (cond)
                cb(*this);
            return *this;
        }

        public: inline constexpr auto when(bool cond, const event::callback& cb, const event::callback& else_cb) noexcept -> element& {
            if (cond) cb(*this);
            else else_cb(*this);
            return *this;
        }

        public: inline constexpr auto cur(cursor cursor) noexcept -> element& {
            m_curs = cursor;
            return *this;
        }

        public: inline constexpr auto shadow(const color& color, f32 radius, f32 width, const point& offset = {0, 0}, f32 exp = 2.0f, bool inset = false) noexcept -> element& {
            auto c = ulx::element("shadow")
                .pos(-width + offset.x(), -width + offset.y())
                .corner(radius)
                .border(width)
                .back(color);
            c.m_is_shadow = true;
            c.m_data = {f32(inset), exp, 0, 0};
            m_shadows.push_back(c);

            return *this;
        }

        public: template<typename t_vec4>
            requires expect<t_vec4, vm::vec4>
        inline constexpr auto data(t_vec4&& data) noexcept -> element& {
            m_data = std::forward<t_vec4>(data);
            return *this;
        }

        public: inline constexpr auto get_back_color() const noexcept -> const color& { return m_back_color; }
        public: inline constexpr auto get_border_color() const noexcept -> const color& { return m_border_color; }
        public: inline constexpr auto get_corner_radius() const noexcept -> f32 { return m_corner_radius; }
        public: inline constexpr auto get_border_width() const noexcept -> f32 { return m_border_width; }
        public: inline constexpr auto get_size() const noexcept -> const ulx::size& { return m_size; }
        public: inline constexpr auto get_pos() const noexcept -> const point& { return m_pos; }
        public: inline constexpr auto get_children() const noexcept -> const vec<ulx::element>& { return m_elements; }
        public: inline constexpr auto get_tex() const noexcept -> const texture::variant& { return m_texture; }
        public: inline constexpr auto get_align() const noexcept -> u8 { return m_align; }
        public: inline constexpr auto get_pad() const noexcept -> f32 { return m_padding; }
        public: inline constexpr auto get_layout() const noexcept -> ulx::box { return m_box; }
        public: inline constexpr auto get_id() const noexcept -> const strvw& { return m_id; }
        public: inline constexpr auto get_released_event() const noexcept -> const event::released& { return m_released; }
        public: inline constexpr auto get_pressed_event() const noexcept -> const event::pressed& { return m_pressed; }
        public: inline constexpr auto get_hovered_event() const noexcept -> const event::hovered& { return m_hovered; }
        public: inline constexpr auto get_cursor() const noexcept -> ulx::cursor { return m_curs; }
        public: inline constexpr auto get_data() const noexcept -> const vm::vec4& { return m_data; }
        public: inline constexpr auto is_shadow() const noexcept -> bool { return m_is_shadow; }
        public: inline constexpr auto get_shadows() noexcept -> vec<element>& { return m_shadows; }
        public: inline constexpr auto is_staging() const noexcept -> bool { return m_staging; }
    };
}

namespace std {
    template<> struct hash<ulx::element::texture::vector> {
        size_t operator()(const ulx::element::texture::vector& v) const noexcept {
            return make_hash(v.get<0>(), v.get<1>());
        }
    };

    template<> struct hash<ulx::element::texture::text> {
        size_t operator()(const ulx::element::texture::text& t) const noexcept {
            return make_hash(t.get<0>(), t.get<1>());
        }
    };
}
