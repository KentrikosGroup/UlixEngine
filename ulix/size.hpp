#pragma once
#include <ulix/types.hpp>
#include <ulix/autohasher.hpp>

namespace ulx {
    class size final {
        f32 m_w, m_h;
            
        public: inline constexpr size() noexcept = default;
        public: inline constexpr size(f32 width, f32 height) noexcept: m_w(width), m_h(height) {}

        public: inline constexpr auto w() const noexcept -> f32 { return m_w; }
        public: inline constexpr auto h() const noexcept -> f32 { return m_h; }
           
        public: inline static constexpr auto ratio(f32 width, f32 ratio) noexcept -> size { return size(width, width * ratio);}
        public: inline static constexpr auto autow(f32 height) noexcept -> size { return {-1.0f, height}; }
        public: inline static constexpr auto autoh(f32 width) noexcept -> size { return {width, -1.0f}; }
        public: inline static constexpr auto autos() noexcept -> size { return {-1.0f, -1.0f}; }
        public: inline static constexpr auto fullw(f32 height) noexcept -> size { return {-2.0f, height}; }
        public: inline static constexpr auto fullh(f32 width) noexcept -> size { return {width, -2.0f}; }
        public: inline static constexpr auto fulls() noexcept -> size { return {-2.0f, -2.0f}; }
            
        public: inline constexpr auto operator==(const size& other) const noexcept -> bool { return m_w == other.m_w && m_h == other.m_h; }
        public: inline constexpr auto operator*(const size& sz)     const noexcept -> size { return { m_w * sz.w(), m_h * sz.h() }; }
        public: inline constexpr auto operator*(f32 x)              const noexcept -> size { return { m_w * x, m_h * x }; }
        public: inline constexpr auto operator+(const size& sz)     const noexcept -> size { return { m_w + sz.w(), m_h + sz.h() }; }
        public: inline constexpr auto operator+(f32 x)              const noexcept -> size { return { m_w + x, m_h + x }; }
        public: inline constexpr auto operator-(const size& sz)     const noexcept -> size { return { m_w - sz.w(), m_h - sz.h() }; }
        public: inline constexpr auto operator-(f32 x)              const noexcept -> size { return { m_w - x, m_h - x }; }
    };
}

namespace std {
    template<> struct hash<ulx::size> {
        ulx::u64 operator()(const ulx::size& s) const noexcept {
            return ulx::make_hash(s.w(), s.h());
        }
    };
}
