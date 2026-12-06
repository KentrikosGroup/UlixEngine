#pragma once
#include <ulix/types.hpp>
#include <ulix/size.hpp>

namespace ulx {
    class point final {
        f32 m_x, m_y;

        public: inline constexpr point() noexcept = default;
        public: inline constexpr point(f32 x, f32 y) noexcept: m_x(x), m_y(y) {}

        public: inline constexpr auto x() const noexcept -> f32 { return m_x; }
        public: inline constexpr auto y() const noexcept -> f32 { return m_y; }

        public: inline static constexpr auto center_to(const size& slf, const size& size) noexcept -> point { return { (size.w() - slf.w()) / 2.0f, (size.h() - slf.h()) / 2.0f }; }
        public: inline constexpr auto operator*(const point& pos) const noexcept -> point { return { m_x * pos.x(), m_y * pos.y() }; }
        public: inline constexpr auto operator*(f32 x)            const noexcept -> point { return { m_x * x, m_y * x }; }
        public: inline constexpr auto operator+(const point& pos) const noexcept -> point { return { m_x + pos.x(), m_y + pos.y() }; }
        public: inline constexpr auto operator+(f32 x)            const noexcept -> point { return { m_x + x, m_y + x }; }
        public: inline constexpr auto operator-(const point& pos) const noexcept -> point { return { m_x - pos.x(), m_y - pos.y() }; }
        public: inline constexpr auto operator-(f32 x)            const noexcept -> point { return { m_x - x, m_y - x }; }
    };
}
