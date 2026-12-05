#pragma once
#include <ulix/requires.hpp>
#include <ulix/element.hpp>
#include <ulix/align.hpp>
#include <ulix/cursor.hpp>
#include <ulix/color.hpp>
#include <ulix/effents.hpp>

namespace ulx {
    class gradbutton {
        strvw                 m_id;
        clicked               m_clicked;
        element::event::mouse m_event;
        
        gradcolor             m_grad_back;
        color                 m_empty;
        color                 m_pcolor;
        color                 m_hcolor;
        u64                   m_pduration;
        u64                   m_hduration;
        u64                   m_rduration;

        public: template<typename t_hovered_color, 
                         typename t_pressed_color, 
                         typename t_released_color,
                         typename t_clicked_event>
            requires expect<t_released_color, color> &&
                     expect<t_pressed_color, color> &&
                     expect<t_hovered_color, color> &&
                     expect<t_clicked_event, element::event::mouse>
        inline constexpr gradbutton(
            strvw id, t_released_color&& rcolor, t_pressed_color&& pcolor, t_hovered_color&& hcolor, t_clicked_event&& event,
            u64 pduration = 75, u64 hduration = 150, u64 rduration = 150
        ) noexcept:
            m_id(id), m_empty(std::forward<t_released_color>(rcolor)), m_grad_back(m_empty), m_event(std::forward<t_clicked_event>(event)),
            m_pcolor(std::forward<t_pressed_color>(pcolor)), m_hcolor(std::forward<t_hovered_color>(hcolor)),
            m_pduration(pduration), m_hduration(hduration), m_rduration(rduration) {}

        public: inline constexpr auto create() noexcept -> ulx::element {
            return ulx::element(m_id)
                .pressed([this] ulx_lambda_pressed {
                    m_grad_back.pressed(slf, m_empty);
                    slf.back(m_grad_back.to(m_pcolor, m_pduration));
                    slf.cur(ulx::handcur);
                    m_clicked.pressed();
                })
                .hovered([this] ulx_lambda_hovered {
                    m_grad_back.hovered(slf, m_empty);
                    slf.back(m_grad_back.to(m_hcolor, m_hduration));
                    slf.cur(ulx::handcur);
                    if (m_clicked.hovered()) m_event(ctx, slf);
                })
                .released([this] ulx_lambda_released {
                    slf.back(m_grad_back.to(m_empty, m_rduration));
                    slf.cur(ulx::resetcur);
                    m_grad_back.released(slf, m_empty);
                    m_clicked.released();
                });
        }
    };
}
