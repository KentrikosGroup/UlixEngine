#pragma once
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
#include <ulix/anchor.hpp>
#include <ulix/shadow.hpp>
#include <ulix/usable.hpp>
#include <ulix/image.hpp>

#define ulx_lambda_when (ulx::element& slf)
#define ulx_lambda_else (ulx::element& slf)
#define ulx_lambda_call (ulx::element& slf)

namespace ulx {
    class context;
    class element {
        public: struct texture final {
            using none = std::monostate;
            using bitmap = const image*;
            using vector = svg;
            using text = pack<u32, font>;
            using variant = std::variant<none, bitmap, vector, text>;
        };

        public: struct event final {
            using callback = ulx::callback<void(element&)>;
            using mouse = ulx::callback<void(context&, element&)>;
            using released = mouse;
            using pressed = mouse;
            using hovered = mouse;
        };

        public: enum elemtype {
            normala,
            titlebar,
            closebtn,
            shadowa
        };

        private:
        strvw        m_id;
        dynarr<element> m_elements;
        dynarr<element> m_shadows;

        point m_pos = {0, 0};
        size  m_size = {0, 0};
        u8    m_align = aligndef;
        f32   m_padding = 0;
        box   m_box = nonbox;

        color m_back_color = color::empty();
        color m_border_color = color::empty();
        f32   m_tlcorner_radius = 0;
        f32   m_trcorner_radius = 0;
        f32   m_blcorner_radius = 0;
        f32   m_brcorner_radius = 0;
        f32   m_border_width = 0;

        event::released m_released;
        event::pressed  m_pressed;
        event::hovered  m_hovered;

        texture::variant m_texture;
        cursor    m_curs      = arrowcur;
        vm::vec4  m_data      = {1.0f, 0, 1, 0};
        elemtype  m_type      = normala;

        public: inline constexpr element() noexcept = default;
        public: inline constexpr element(strvw id) noexcept: m_id(id) {}
        public: inline constexpr element(strvw id, usable& usable) noexcept: m_id(id) {
            usable.usefor(*this);
        }

        public: inline constexpr auto id(strvw id) noexcept -> element& {
            this->m_id = id;
            return *this;
        }

        public: template<typename t_color>
            requires expect<t_color, color>
        inline constexpr auto back(t_color&& color) noexcept -> element& {
            m_back_color = std::forward<t_color>(color);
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

        public: inline constexpr auto corner(f32 radius, u8 anc = allanc) noexcept -> element& {
            if (anc & tlanc) m_tlcorner_radius = radius;
            if (anc & tranc) m_trcorner_radius = radius;
            if (anc & blanc) m_blcorner_radius = radius;
            if (anc & branc) m_brcorner_radius = radius;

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
            m_elements.add(std::forward<t_child_element>(obj));
            return *this;
        }

        public: inline constexpr auto tex(const image& img, f32 sigma = 1.0f, u32 radius = 0, u32 taps = 1) noexcept -> element& {
            m_texture.emplace<texture::bitmap>(&img);
            m_data = {sigma, f32(radius), f32(taps), 0};
            return *this;
        }

        public: template<typename t_svg>
            requires expect<t_svg, svg>
        inline constexpr auto tex(t_svg&& svg) noexcept -> element& {
            m_texture.emplace<texture::vector>(std::forward<t_svg>(svg));
            return *this;
        }

        public: template<typename t_path>
            requires expect<t_path, path>
        inline constexpr auto icon(t_path&& svg, const ulx::size& sz) noexcept -> element& {
            return icon(std::forward<t_path>(svg), sz.w(), sz.h());
        }

        public: template<typename t_path>
            requires expect<t_path, path>
        inline constexpr auto icon(t_path&& svg, f32 w, f32 h) noexcept -> element& {
            return child(element("icon")
                    .back(color::empty())
                    .size(w, h)
                    .pos(point::center_to({ w, h }, m_size))
                    .tex(ulx::svg(std::forward<t_path>(svg), w, h))
            );
        }

        public: template<typename t_font = font>
            requires expect<t_font, font>
        inline constexpr auto tex(u32 id, t_font&& font = {}) noexcept -> element& {
            m_texture.emplace<texture::text>(id, std::forward<t_font>(font));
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

        public: inline constexpr auto titleset() noexcept -> element& {
            m_type = titlebar;
            return *this;
        }

        public: inline constexpr auto closeset() noexcept -> element& {
            m_type = closebtn;
            return *this;
        }

        public: inline constexpr auto shadow(const shadow& shadow) noexcept -> element& {
            pos(shadow.get_w(), shadow.get_w());
            auto c = ulx::element("shadow")
                .pos(shadow.get_offs() - shadow.get_w())
                .corner(m_tlcorner_radius + shadow.get_w(), tlanc)
                .corner(m_trcorner_radius + shadow.get_w(), tranc)
                .corner(m_blcorner_radius + shadow.get_w(), blanc)
                .corner(m_brcorner_radius + shadow.get_w(), branc)
                .border(shadow.get_w())
                .back(shadow.get_color());
            c.m_type = shadowa;
            c.m_data = {f32(shadow.get_inset()), shadow.get_exp(), 0, 0};
            m_shadows.add(c);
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
        public: inline constexpr auto get_tlcorner_radius() const noexcept -> f32 { return m_tlcorner_radius; }
        public: inline constexpr auto get_trcorner_radius() const noexcept -> f32 { return m_trcorner_radius; }
        public: inline constexpr auto get_blcorner_radius() const noexcept -> f32 { return m_blcorner_radius; }
        public: inline constexpr auto get_brcorner_radius() const noexcept -> f32 { return m_brcorner_radius; }
        public: inline constexpr auto get_border_width() const noexcept -> f32 { return m_border_width; }
        public: inline constexpr auto get_size() const noexcept -> const ulx::size& { return m_size; }
        public: inline constexpr auto get_pos() const noexcept -> const point& { return m_pos; }
        public: inline constexpr auto get_w() const noexcept -> f32 { return m_size.w(); }
        public: inline constexpr auto get_h() const noexcept -> f32 { return m_size.h(); }
        public: inline constexpr auto get_x() const noexcept -> f32 { return m_pos.x(); }
        public: inline constexpr auto get_y() const noexcept -> f32 { return m_pos.y(); }
        public: inline constexpr auto get_children() const noexcept -> const dynarr<element>& { return m_elements; }
        public: inline constexpr auto get_curchild() const noexcept -> const element& { return m_elements.back(); }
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
        public: inline constexpr auto get_type() const noexcept -> elemtype { return m_type; }
        public: inline constexpr auto get_shadows() noexcept -> dynarr<element>& { return m_shadows; }
    };
}

namespace std {
    template<> struct hash<ulx::element::texture::vector> {
        size_t operator()(const ulx::element::texture::vector& v) const noexcept {
            return make_hash(v.get_path(), v.get_size());
        }
    };

    template<> struct hash<ulx::element::texture::text> {
        size_t operator()(const ulx::element::texture::text& t) const noexcept {
            return make_hash(t.get<0>(), t.get<1>());
        }
    };
}
