#pragma once
#include <ulix/types.hpp>
#include <ulix/winfunc.hpp>

namespace ulx {
    namespace chrd {
        inline double qpc_tick() noexcept {
            static const f64 k = 1000000000.0 / [] constexpr noexcept {
                LARGE_INTEGER f; QueryPerformanceFrequency(&f); return f.QuadPart;
            }();
            return k;
        }
    }
    
    class duration {
        u64 m_ticks;

        public: inline constexpr duration(u64 ticks): m_ticks(ticks) {}
        public: inline constexpr auto tick() const noexcept -> u64 { return m_ticks; }
        public: inline constexpr auto ns()   const noexcept -> f64 { return f64(m_ticks) * chrd::qpc_tick(); }
        public: inline constexpr auto us()   const noexcept -> f64 { return ns() / 1e3; }
        public: inline constexpr auto ms()   const noexcept -> f64 { return ns() / 1e6; }
        public: inline constexpr auto sec()  const noexcept -> f64 { return ns() / 1e9; }

        public: inline static constexpr auto now() noexcept -> duration { 
            LARGE_INTEGER c; QueryPerformanceCounter(&c);
            return c.QuadPart; 
        }
    };
}