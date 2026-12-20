#pragma once
#include <algorithm>
#include <ulix/requires.hpp>
#include <ulix/types.hpp>
#include <ulix/result.hpp>
#include <vector>

namespace ulx {
    template<typename t_any> class dynarr final {
        std::vector<t_any> m_vec;

        public: using base = std::vector<t_any>;
        public: using iter = base::iterator;
        public: using citer = base::const_iterator;

        public: inline constexpr dynarr() noexcept = default;
        public: inline constexpr dynarr(u64 count) noexcept: m_vec(count) {}
        public: inline constexpr dynarr(u64 count, const t_any& value) noexcept: m_vec(count, value) {}
        public: inline constexpr dynarr(std::initializer_list<t_any> init) noexcept: m_vec(init) {}
        public: template<typename t_iterable> requires isiterable<t_iterable>
        inline constexpr dynarr(const t_iterable& iter) noexcept: m_vec(iter.begin(), iter.end()) {}

        public: inline constexpr operator bool() const { return !m_vec.empty(); }
        public: inline constexpr auto operator[](u64 i)       noexcept -> t_any&       { return m_vec[i]; }
        public: inline constexpr auto operator[](u64 i) const noexcept -> const t_any& { return m_vec[i]; }

        public: inline constexpr auto front()       noexcept -> t_any&       { return m_vec.front(); }
        public: inline constexpr auto front() const noexcept -> const t_any& { return m_vec.front(); }
        public: inline constexpr auto back()        noexcept -> t_any&       { return m_vec.back(); }
        public: inline constexpr auto back()  const noexcept -> const t_any& { return m_vec.back(); }
        public: inline constexpr auto data()        noexcept -> t_any*       { return m_vec.data(); }
        public: inline constexpr auto data()  const noexcept -> const t_any* { return m_vec.data(); }
        public: inline constexpr auto begin()       noexcept -> iter  { return m_vec.begin(); }
        public: inline constexpr auto begin() const noexcept -> citer { return m_vec.begin(); }
        public: inline constexpr auto end()         noexcept -> iter  { return m_vec.end();   }
        public: inline constexpr auto end()   const noexcept -> citer { return m_vec.end();   }
        public: inline constexpr auto len()      const noexcept -> u64  { return m_vec.size(); }
        public: inline constexpr auto cap() const noexcept -> u64  { return m_vec.capacity(); }
            
        public: inline constexpr auto fill(const t_any& x) noexcept -> void { std::fill(m_vec.begin(), m_vec.end(), x); }
        public: inline constexpr auto swap(dynarr& other) noexcept -> void { m_vec.swap(other.m_vec); }
        public: inline constexpr auto copy() const noexcept -> dynarr { return dynarr(*this); }

        public: template<typename... t_args>
        inline constexpr auto add(t_args&&... args) noexcept -> void { reserve(len() + sizeof...(args)); (m_vec.emplace_back(std::forward<t_args>(args)), ...); }
            
        public: template<typename t_value> requires expect<t_value, t_any>
        inline constexpr auto emplace(t_value&& x) noexcept -> t_any& { return m_vec.emplace_back(std::forward<t_value>(x)); }

        public: inline constexpr auto remove(u64 i)  noexcept -> void { m_vec.erase(m_vec.begin() + i); }
        public: inline constexpr auto reserve(u64 n) noexcept -> void { m_vec.reserve(n); }
        public: inline constexpr auto resize(u64 n)  noexcept -> void { m_vec.resize(n); }
        public: inline constexpr auto clear()        noexcept -> void { m_vec.clear(); }
        public: inline constexpr auto resize(u64 n, const t_any& value) noexcept -> void { m_vec.resize(n, value); }

        public: template<typename t_value>
            requires expect<t_value, t_any>
        inline constexpr auto insert(u64 i, t_value&& x) noexcept -> void {
            m_vec.insert(m_vec.begin() + i, std::forward<t_value>(x));
        }

        public: inline constexpr auto find(const t_any& x) const noexcept -> result<u64> {
            for (u64 i = 0; i < m_vec.size(); i++) if (m_vec[i] == x) return i;
            return none();
        }

        public: inline constexpr auto rfind(const t_any& x) const noexcept -> result<u64> { 
            for (u64 i = m_vec.size(); i-- > 0; ) if (m_vec[i] == x) return i;
            return none();
        }
    };

    using bytes = dynarr<u8>;
}
