#pragma once
#include <ulix/requires.hpp>
#include <ulix/types.hpp>
#include <array>

namespace ulx {
    template<typename t_any, u64 c_len>
    class stackarr {
        std::array<t_any, c_len> m_array{};

        public: using base = std::array<t_any, c_len>;
        public: using iter = base::iterator;
        public: using citer = base::const_iterator;

        public: inline constexpr stackarr() = default;
        public: template<typename t_iterable> requires isiterable<t_iterable>
            inline constexpr stackarr(const t_iterable& iter): m_array(iter.begin(), iter.end()) {}
            
        public: inline constexpr       t_any& operator[](u64 i)       noexcept { return m_array[i]; }
        public: inline constexpr const t_any& operator[](u64 i) const noexcept { return m_array[i]; }

        constexpr       t_any& front()       noexcept { return m_array.front(); }
        constexpr const t_any& front() const noexcept { return m_array.front(); }
        constexpr       t_any& back()        noexcept { return m_array.back(); }
        constexpr const t_any& back()  const noexcept { return m_array.back(); }
        constexpr       t_any* data()        noexcept { return m_array.data(); }
        constexpr const t_any* data()  const noexcept { return m_array.data(); }

        public: inline constexpr auto begin()       noexcept -> iter  { return m_array.begin(); }
        public: inline constexpr auto begin() const noexcept -> citer { return m_array.begin(); }
        public: inline constexpr auto end()         noexcept -> iter  { return m_array.end();   }
        public: inline constexpr auto end()   const noexcept -> citer { return m_array.end();   }

        public: inline constexpr auto fill(const t_any& x) noexcept -> void { m_array.fill(x); }
        public: inline constexpr auto swap(stackarr& other) noexcept -> void { m_array.swap(other.m_array); }
        public: inline constexpr auto copy() noexcept -> stackarr { return stackarr(*this); }

        public: friend inline constexpr bool operator==(const stackarr& a, const stackarr& b) noexcept { return a.m_array == b.m_array; }
        public: friend inline constexpr auto operator<=>(const stackarr& a, const stackarr& b) noexcept { return a.m_array <=> b.m_array; }

        public: inline static constexpr auto stacklen() noexcept -> u64 { return c_len; }
    };
}
