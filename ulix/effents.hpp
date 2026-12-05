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
    class gradcolor final {
        color m_current;
        color m_start;
        color m_target;
        u64   m_stime = 0;
        u64   m_duration = 1000;
        bool  m_animating = false;

        public: using easing_cb = callback<f32(f32)>;
        public: inline constexpr gradcolor(const color& start) noexcept:
            m_current(start), m_start(start) {}

        public: template<typename t_target_color>
            requires ulx::expect<t_target_color, color>
        inline constexpr auto to(t_target_color&& target, u64 duration, const easing_cb& easing = inout2) noexcept -> color {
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
            m_current = {
                m_start.r() + (m_target.r() - m_start.r()) * delta,
                m_start.g() + (m_target.g() - m_start.g()) * delta,
                m_start.b() + (m_target.b() - m_start.b()) * delta,
                m_start.a() + (m_target.a() - m_start.a()) * delta
            };

            return m_current;
        }

        public: template<typename t_empty_color>
            requires ulx::expect<t_empty_color, color>
        inline constexpr auto pressed(element& object, t_empty_color&& empty) noexcept -> void {
            if (m_current == color::empty())
                object.back(std::forward<t_empty_color>(empty));
        }

        public: inline constexpr auto released(element& object, const color& empty) noexcept -> void {
            if (m_current == empty)
                object.back(color::empty());
        }

        public: template<typename t_empty_color>
            requires ulx::expect<t_empty_color, color>
        inline constexpr auto hovered(element& object, t_empty_color&& empty) noexcept -> void {
            if (m_current == color::empty())
                object.back(std::forward<t_empty_color>(empty));
        }

        public: inline constexpr auto color() noexcept -> color& {
            return m_current;
        }

        private: inline constexpr auto get_time() noexcept -> u64 {
            return ms_cast(steady::now().time_since_epoch()).count();
        }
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
