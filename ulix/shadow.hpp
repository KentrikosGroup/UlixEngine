#pragma once
#include <ulix/anchor.hpp>
#include <ulix/color.hpp>
#include <ulix/point.hpp>
#include <ulix/requires.hpp>

namespace ulx {
    class shadow final {
        color m_color;
        point m_offs;
        bool  m_inset;
        f32   m_w, m_exp;

        public: template<typename t_color, 
                         typename t_point = point>
            requires expect<t_color, color> &&
                     expect<t_point, point>
        inline constexpr shadow(t_color&& color, f32 w, t_point&& offs = {0, 0}, f32 exp = 2, bool inset = false) noexcept:
            m_color(std::forward<t_color>(color)), m_w(w), m_offs(std::forward<t_point>(offs)),
            m_exp(exp), m_inset(inset) {}

        public: inline constexpr auto exp(f32 exp) noexcept -> shadow& { m_exp = exp; return *this; }
        public: inline constexpr auto inset() noexcept -> shadow& { m_inset = true; return *this; }
        
        public: template<typename t_point>
            requires expect<t_point, point>
        inline constexpr auto offs(t_point&& offs) noexcept -> shadow& { 
            offs = std::forward<t_point>(offs); 
        }

        public: inline constexpr auto get_color() const noexcept -> const color& { return m_color; }
        public: inline constexpr auto get_offs()  const noexcept -> const point& { return m_offs; }
        public: inline constexpr auto get_inset() const noexcept -> bool         { return m_inset; }
        public: inline constexpr auto get_w()     const noexcept -> f32          { return m_w; }
        public: inline constexpr auto get_exp()   const noexcept -> f32          { return m_exp; }
    };
}