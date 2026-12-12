#pragma once
#include <ulix/usable.hpp>
#include <ulix/requires.hpp>
#include <ulix/element.hpp>
#include <ulix/align.hpp>
#include <ulix/cursor.hpp>
#include <ulix/color.hpp>
#include <ulix/effents.hpp>

namespace ulx {
    class gradbtn final: public usable {
        clicked               m_clicked;
        element::event::mouse m_event;

        gradcolor             m_grad_back = ulx::color::blue();
        color                 m_rcolor    = ulx::color::blue();
        color                 m_pcolor    = ulx::color::magenta();
        color                 m_hcolor    = ulx::color::cyan();
        u64                   m_pduration = 75;
        u64                   m_hduration = 150;
        u64                   m_rduration = 150;

        public: inline constexpr gradbtn() noexcept = default;
        public: template<typename t_color>
            requires expect<t_color, color>
        inline constexpr auto released(t_color&& color, u64 duration = 150) noexcept -> gradbtn& {
            m_rcolor = std::forward<t_color>(color);
            m_rduration = duration;
            return *this;
        }
        
        public: template<typename t_color>
            requires expect<t_color, color>
        inline constexpr auto hovered(t_color&& color, u64 duration = 150) noexcept -> gradbtn& {
            m_hcolor = std::forward<t_color>(color);
            m_hduration = duration;
            return *this;
        }
        
        public: template<typename t_color>
            requires expect<t_color, color>
        inline constexpr auto pressed(t_color&& color, u64 duration = 75) noexcept -> gradbtn& {
            m_pcolor = std::forward<t_color>(color);
            m_pduration = duration;
            return *this;
        }

        public: template<typename t_event>
            requires expect<t_event, element::event::mouse>
        inline constexpr auto clicked(t_event&& event) noexcept -> gradbtn& {
            m_event = std::forward<t_event>(event);
            return *this;
        }
            
        public: inline constexpr auto usefor(element& elem) noexcept -> void {
            elem.pressed([this] ulx_lambda_pressed {
                    slf.back(m_grad_back.to(m_pcolor, m_pduration));
                    slf.cur(ulx::handcur);
                    m_clicked.pressed();
                })
                .hovered([this] ulx_lambda_hovered {
                    slf.back(m_grad_back.to(m_hcolor, m_hduration));
                    slf.cur(ulx::handcur);
                    if (m_clicked.hovered()) m_event(ctx, slf);
                })
                .released([this] ulx_lambda_released {
                    slf.back(m_grad_back.to(m_rcolor, m_rduration));
                    slf.cur(ulx::resetcur);
                    m_clicked.released();
                });
        }
    };
}
