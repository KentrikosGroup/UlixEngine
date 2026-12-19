#pragma once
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
        public: inline constexpr dynarr(base vec) noexcept: m_vec(std::move(vec)) {}
        public: template<typename t_iter>
            requires requires(t_iter it) { { *it } -> std::convertible_to<t_any>; }
        inline constexpr dynarr(t_iter first, t_iter last) noexcept: m_vec(first, last) {}

        public: inline constexpr       t_any& operator[](u64 i)       noexcept { return m_vec[i]; }
        public: inline constexpr const t_any& operator[](u64 i) const noexcept { return m_vec[i]; }

        public: inline constexpr       t_any& front()       noexcept { return m_vec.front(); }
        public: inline constexpr const t_any& front() const noexcept { return m_vec.front(); }
        public: inline constexpr       t_any& back()        noexcept { return m_vec.back(); }
        public: inline constexpr const t_any& back()  const noexcept { return m_vec.back(); }
        public: inline constexpr       t_any* data()        noexcept { return m_vec.data(); }
        public: inline constexpr const t_any* data()  const noexcept { return m_vec.data(); }

        public: inline constexpr auto begin()       noexcept -> iter  { return m_vec.begin(); }
        public: inline constexpr auto begin() const noexcept -> citer { return m_vec.begin(); }
        public: inline constexpr auto end()         noexcept -> iter  { return m_vec.end();   }
        public: inline constexpr auto end()   const noexcept -> citer { return m_vec.end();   }

        public: inline constexpr auto len()      const noexcept -> u64  { return m_vec.size(); }
        public: inline constexpr auto capacity() const noexcept -> u64  { return m_vec.capacity(); }
        public: inline constexpr auto empty()    const noexcept -> bool { return m_vec.empty(); }

        public: inline constexpr auto reserve(u64 n) noexcept -> void { m_vec.reserve(n); }
        public: inline constexpr auto resize(u64 n)  noexcept -> void { m_vec.resize(n); }
        public: inline constexpr auto clear()        noexcept -> void { m_vec.clear(); }
        public: inline constexpr auto resize(u64 n, const t_any& value) noexcept -> void { m_vec.resize(n, value); }

        public: inline constexpr auto add(const t_any& x) noexcept -> void { m_vec.push_back(x); }
        public: inline constexpr auto add(t_any&& x)      noexcept -> void { m_vec.push_back(std::move(x)); }

        public: template<typename... t_args>
        inline constexpr auto emp(t_args&&... args) noexcept -> t_any& {
            return m_vec.emplace_back(std::forward<t_args>(args)...);
        }

        public: inline constexpr auto remove(u64 i) noexcept -> result<t_any> {
            if (i >= m_vec.size()) return none();
            t_any val = std::move(m_vec[i]);
            m_vec.erase(m_vec.begin() + i);
            return val;
        }

        public: inline constexpr auto rmlast() noexcept -> result<t_any> {
            if (m_vec.empty()) return none();
            t_any last = std::move(m_vec.back());
            m_vec.pop_back();
            return last;
        }

        public: inline constexpr auto insert(u64 i, const t_any& x) noexcept -> bool {
            if (i > m_vec.size()) return false;
            m_vec.insert(m_vec.begin() + static_cast<std::ptrdiff_t>(i), x);
            return true;
        }
        
        public: inline constexpr auto insert(u64 i, t_any&& x) noexcept -> bool {
            if (i > m_vec.size()) return false;
            m_vec.insert(m_vec.begin() + static_cast<std::ptrdiff_t>(i), std::move(x));
            return true;
        }
        
        public: template<typename t_iter>
            requires requires(t_iter it) { { *it } -> std::convertible_to<t_any>; }
        inline constexpr auto insert(u64 i, t_iter first, t_iter last) noexcept -> bool {
            if (i > m_vec.size()) return false;
            m_vec.insert(m_vec.begin() + static_cast<std::ptrdiff_t>(i), first, last);
            return true;
        }
        
        public: inline constexpr auto insert(u64 i, std::initializer_list<t_any> init) noexcept -> bool {
            if (i > m_vec.size()) return false;
            m_vec.insert(m_vec.begin() + static_cast<std::ptrdiff_t>(i), init);
            return true;
        }

        public: inline constexpr auto insert(iter pos, std::initializer_list<t_any> init) noexcept -> iter {
            return m_vec.insert(pos, init);
        }

        public: inline constexpr auto find(const t_any& x) const noexcept -> result<u64> {
            for (u64 i = 0; i < m_vec.size(); ++i) if (m_vec[i] == x) return i;
            return none();
        }
    };

    using bytes = dynarr<u8>;
}