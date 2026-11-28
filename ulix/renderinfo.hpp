#pragma once
#include <ulix/requires.hpp>
#include <ulix/scene.hpp>
#include <ulix/types.hpp>
#include <ulix/callback.hpp>

namespace ulx {
    class context;
    class renderinfo final {
        public: using render_callback = ulx::callback<ulx::scene(context&)>;
        private: render_callback m_render_cb;

        public: inline constexpr renderinfo() noexcept = default;
        public: template<typename t_render_callback>
            requires ulx::expect<t_render_callback, render_callback>
        inline constexpr renderinfo(t_render_callback&& render_cb) noexcept: 
            m_render_cb(std::forward<t_render_callback>(render_cb)) { }

        public: inline constexpr auto get_render_cb() const noexcept -> const render_callback& { return m_render_cb; }
    };
}
