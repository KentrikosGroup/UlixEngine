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
        color m_current_color;
        color m_start_color;
        color m_target_color;
        u64   m_start_time = 0;
        u64   m_duration = 1000;
        bool  m_animating = false;

        public: using easing_callback = callback<f32(f32)>;

        public: inline constexpr gradcolor() noexcept = default;
        public: inline constexpr gradcolor(const color& start) noexcept: 
            m_current_color(start), m_start_color(start) {}
                
        public: template<typename t_target_color>
            requires ulx::expect<t_target_color, color>
        inline constexpr auto to(t_target_color&& target, u64 duration, const easing_callback& easing = inout2) noexcept -> color {
            if (!m_animating || target != m_target_color) {
                m_start_color = m_current_color;
                m_target_color = target;
                duration = duration;
                m_start_time = get_time();
                m_animating = true;
            }

            u64 elapsed = get_time() - m_start_time;
            if (elapsed >= duration) {
                m_current_color = m_target_color;
                m_animating = false;
                return m_current_color;
            }

            float delta = static_cast<float>(elapsed) / static_cast<float>(duration);
            delta = easing(delta);
            m_current_color = {
                m_start_color.r() + (m_target_color.r() - m_start_color.r()) * delta,
                m_start_color.g() + (m_target_color.g() - m_start_color.g()) * delta,
                m_start_color.b() + (m_target_color.b() - m_start_color.b()) * delta,
                m_start_color.a() + (m_target_color.a() - m_start_color.a()) * delta
            };

            return m_current_color;
        }

        public: template<typename t_empty_color>
            requires ulx::expect<t_empty_color, color>
        inline constexpr auto pressed(element& object, t_empty_color&& empty) noexcept -> void {
            if (m_current_color == color::empty())
                object.back(std::forward<t_empty_color>(empty));
        }

        public: inline constexpr auto released(element& object, const color& empty) noexcept -> void {
            if (m_current_color == empty)
                object.back(color::empty());
        }

        public: template<typename t_empty_color>
            requires ulx::expect<t_empty_color, color>
        inline constexpr auto hovered(element& object, t_empty_color&& empty) noexcept -> void {
            if (m_current_color == color::empty())
                object.back(std::forward<t_empty_color>(empty));
        }

        public: inline constexpr auto color() noexcept -> color& {
            return m_current_color;
        }

        private: inline constexpr auto get_time() noexcept -> u64 {
            return ms_cast(steady::now().time_since_epoch()).count();
        }
    };

    class clicked final {
        bool m_is_pressed = false;
        element::event::pressed  m_pressed_event;
        element::event::released m_released_event;
        element::event::hovered  m_hovered_event;
        element::event::mouse    m_clicked_event;

        public: template<typename t_clicked_event, 
                         typename t_pressed_event, 
                         typename t_released_event, 
                         typename t_hovered_event
            > requires ulx::expect<t_clicked_event, element::event::mouse>     &&
                       ulx::expect<t_pressed_event, element::event::pressed>   &&
                       ulx::expect<t_released_event, element::event::released> &&
                       ulx::expect<t_hovered_event, element::event::hovered>
        inline constexpr auto usefor(element& object, 
            t_clicked_event&& clicked_event, 
            t_pressed_event&& pressed_event = element::event::pressed(), 
            t_released_event&& released_event = element::event::released(), 
            t_hovered_event&& hovered_event = element::event::hovered()
        ) noexcept -> void {
            m_clicked_event = std::forward<t_clicked_event>(clicked_event);
            m_pressed_event = std::forward<t_pressed_event>(pressed_event);
            m_released_event = std::forward<t_released_event>(released_event);
            m_hovered_event = std::forward<t_hovered_event>(hovered_event);
            
            object.pressed([this](context& ctx, element& slf) {
                pressed();
                m_pressed_event(ctx, slf);
            }).released([this](context& ctx, element& slf) {
                released();
                m_released_event(ctx, slf);
            }).hovered([this](context& ctx, element& slf) {
                m_hovered_event(ctx, slf);
                if (hovered()) m_clicked_event(ctx, slf);
            });
        }

        public: inline constexpr auto pressed() noexcept -> void {
            m_is_pressed = true;
        }

        public: inline constexpr auto released() noexcept -> void {
            m_is_pressed = false;
        }

        public: inline constexpr auto hovered() noexcept -> bool {
            if (m_is_pressed == true) {
                m_is_pressed = false;
                return true;
            }
            return false;
        }
    };
}
