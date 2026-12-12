#pragma once
#include <ulix/callback.hpp>
#include <ulix/color.hpp>
#include <ulix/easing.hpp>
#include <ulix/element.hpp>
#include <ulix/types.hpp>

#define ulx_lambda_hovered (ulx::context& ctx, ulx::element& slf)
#define ulx_lambda_released (ulx::context& ctx, ulx::element& slf)
#define ulx_lambda_pressed (ulx::context& ctx, ulx::element& slf)

namespace ulx {
    template<typename t_float>
    class gradv final {
        t_float m_current;
        t_float m_start;
        t_float m_target;
        u64   m_stime = 0;
        bool  m_animating = false;

        public: using easing = callback<f32(f32)>;
        public: inline constexpr gradv(const t_float& start) noexcept:
            m_current(start), m_start(start) {}

        public: inline constexpr auto to(const t_float& target, u64 duration, const easing& easing = inout2) noexcept -> t_float {
            if (!m_animating || target != m_target) {
                m_start = m_current;
                m_target = target;
                duration = duration;
                m_stime = get_time();
                m_animating = true;
            }

            u64 elapsed = get_time() - m_stime;
            if (elapsed >= duration) {
                m_current = m_target;
                m_animating = false;
                return m_current;
            }

            auto delta = f32(elapsed) / f32(duration);
            delta = easing(delta);
            m_current = m_start + (m_target - m_start) * delta;

            return m_current;
        }

        public: inline constexpr operator t_float() { return m_current; }
            
        private: inline constexpr auto get_time() noexcept -> u64 {
            return ms_cast(steady::now().time_since_epoch()).count();
        }
    };
    
    class gradcolor final {
        gradv<f32> r, g, b, a;

        public: using easing_cb = callback<f32(f32)>;
        public: inline constexpr gradcolor(const color& start) noexcept:
            r(start.r()), g(start.g()), b(start.b()), a(start.a()) {}

        public: inline constexpr auto to(const color& target, u64 duration, const easing_cb& easing = inout2) noexcept -> color {
            r.to(target.r(), duration, easing);
            g.to(target.g(), duration, easing);
            b.to(target.b(), duration, easing);
            a.to(target.a(), duration, easing);

            return ulx::color(r, g, b, a);
        }

        public: inline constexpr operator color() { return ulx::color(r, g, b, a); }
    };

    class clicked final {
        bool m_pressed = false;

        public: inline constexpr auto pressed() noexcept -> void { m_pressed = true; }
        public: inline constexpr auto released() noexcept -> void { m_pressed = false; }
        public: inline constexpr auto hovered() noexcept -> bool {
            if (m_pressed == true) {
                m_pressed = false;
                return true;
            }
            return false;
        }
    };
}
