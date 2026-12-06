#pragma once
#include <ulix/types.hpp>
#include <ulix/autohasher.hpp>
#include <ulix/__inside_impl/vulkan_maths.hpp>

namespace ulx {
    class color final {
        f32 m_r, 
            m_g, 
            m_b, 
            m_a;
    
        public: inline constexpr color() noexcept = default;
        public: inline constexpr color(f32 r, f32 g, f32 b, f32 a = 255) noexcept: m_r(r), m_g(g), m_b(b), m_a(a) {}
            
        public: inline constexpr auto r() const noexcept -> f32 { return m_r; }
        public: inline constexpr auto g() const noexcept -> f32 { return m_g; }
        public: inline constexpr auto b() const noexcept -> f32 { return m_b; }
        public: inline constexpr auto a() const noexcept -> f32 { return m_a; }

        public: inline constexpr auto r255() const noexcept -> f32 { return m_r; }
        public: inline constexpr auto g255() const noexcept -> f32 { return m_g; }
        public: inline constexpr auto b255() const noexcept -> f32 { return m_b; }
        public: inline constexpr auto a255() const noexcept -> f32 { return m_a; }
            
        public: inline constexpr auto r1() const noexcept -> f32 { return m_r / 255.0f; }
        public: inline constexpr auto g1() const noexcept -> f32 { return m_g / 255.0f; }
        public: inline constexpr auto b1() const noexcept -> f32 { return m_b / 255.0f; }
        public: inline constexpr auto a1() const noexcept -> f32 { return m_a / 255.0f; }
    
        public: inline static constexpr auto empty()     noexcept -> color { return color(0, 0, 0, 0); }
        public: inline static constexpr auto black()     noexcept -> color { return color(0, 0, 0, 255); }
        public: inline static constexpr auto white()     noexcept -> color { return color(255, 255, 255, 255); }
        public: inline static constexpr auto red()       noexcept -> color { return color(255, 0, 0, 255); }
        public: inline static constexpr auto green()     noexcept -> color { return color(0, 128, 0, 255); }
        public: inline static constexpr auto lime()      noexcept -> color { return color(0, 255, 0, 255); }
        public: inline static constexpr auto blue()      noexcept -> color { return color(0, 102, 204, 255); }
        public: inline static constexpr auto cyan()      noexcept -> color { return color(0, 200, 220, 240); }
        public: inline static constexpr auto yellow()    noexcept -> color { return color(230, 210, 50, 250); }
        public: inline static constexpr auto orange()    noexcept -> color { return color(245, 150, 35, 235); }
        public: inline static constexpr auto magenta()   noexcept -> color { return color(180, 40, 120, 205); }
        public: inline static constexpr auto purple()    noexcept -> color { return color(110, 20, 140, 195); }
        public: inline static constexpr auto gray()      noexcept -> color { return color(130, 135, 145, 225); }
        public: inline static constexpr auto darkgray()  noexcept -> color { return color(55, 58, 63, 215); }
        public: inline static constexpr auto lightgray() noexcept -> color { return color(190, 193, 198, 238); }
        public: inline constexpr auto to_vec4() const noexcept -> vm::vec4 { return { r1(), g1(), b1(), a1() }; }
            
        public: inline constexpr auto operator==(const color& other) const noexcept -> bool = default;
    };
}

namespace std {
    template<> struct hash<ulx::color> final {
        size_t operator()(const ulx::color& c) const noexcept {
            return ulx::make_hash(c.r(), c.g(), c.b(), c.a());
        }
    };
}
