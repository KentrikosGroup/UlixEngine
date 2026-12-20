#pragma once
#include <ulix/result.hpp>
#include <ulix/autohasher.hpp>
#include <ulix/types.hpp>
#include <string_view>
#include <ostream>

namespace ulx {
    class strvw final {
        std::string_view m_vw;

        public: using base = std::string_view;

        public: inline constexpr strvw() noexcept = default;
        public: inline constexpr strvw(std::nullptr_t) noexcept {}
        public: inline constexpr strvw(const char* chars) noexcept: m_vw(chars ? chars : "", chars ? std::strlen(chars) : 0) {}
        public: inline constexpr strvw(const char* chars, u64 size) noexcept: m_vw(chars, size) {}
        public: inline constexpr strvw(base vw) noexcept: m_vw(vw) {}

        public: inline constexpr auto chars()  const noexcept -> const char* { return m_vw.data(); }
        public: inline constexpr auto len()   const noexcept -> u64 { return m_vw.size(); }
        public: inline constexpr auto empty() const noexcept -> bool { return m_vw.empty(); }

        public: inline constexpr auto begin() const noexcept -> const char* { return m_vw.data(); }
        public: inline constexpr auto end()   const noexcept -> const char* { return m_vw.data() + m_vw.size(); }

        public: inline constexpr auto operator[](u64 i) const noexcept -> char { return m_vw[i]; }

        public: inline constexpr auto substr(u64 start, u64 end = base::npos) const noexcept -> strvw {
            u64 s = clamp_idx(start);
            u64 e = (end == base::npos) ? len() : clamp_idx(end);
            if (e < s) e = s;
            return m_vw.substr(s, e - s);
        }

        public: inline constexpr auto rsubstr(u64 start, i64 end) const noexcept -> strvw {
            u64 s = clamp_idx(start);
            u64 e = [&] -> u64 {
                if (end < 0) {
                    u64 back = u64(-(end + 1)) + 1;           // avoid overflow
                    return (back > len()) ? 0 : len() - back;
                } return clamp_idx(end);
            }();
            if (e < s) e = s;
            return m_vw.substr(s, e - s);
        }

        public: inline constexpr auto startswith(strvw prefix) const noexcept -> bool { return m_vw.starts_with(prefix.m_vw); }
        public: inline constexpr auto startswith(char prefix)  const noexcept -> bool { return m_vw.starts_with(prefix); }
        public: inline constexpr auto endswith(strvw suffix)   const noexcept -> bool { return m_vw.ends_with(suffix.m_vw); }
        public: inline constexpr auto endswith(char suffix)    const noexcept -> bool { return m_vw.ends_with(suffix); }
        public: inline constexpr auto find(strvw vw)           const noexcept -> result<u64> { return pfind(vw.m_vw); }
        public: inline constexpr auto find(char c)             const noexcept -> result<u64> { return pfind(c); }
        public: inline constexpr auto rfind(strvw vw)          const noexcept -> result<u64> { return prfind(vw.m_vw); }
        public: inline constexpr auto rfind(char c)            const noexcept -> result<u64> { return prfind(c); }

        public: inline constexpr auto swap(strvw& vw) noexcept -> void { m_vw.swap(vw.m_vw); }
        public: inline constexpr auto copy()  const noexcept -> strvw { return strvw(*this); }

        public: friend inline constexpr auto operator==(strvw a, strvw b) noexcept -> bool { return a.m_vw == b.m_vw; }
        public: friend inline constexpr auto operator==(strvw a, const char* chars) noexcept -> bool { return a == strvw(chars); }
        public: friend inline constexpr auto operator!=(strvw a, strvw b) noexcept -> bool { return !(a == b); }
        public: friend inline constexpr auto operator!=(strvw a, const char* chars) noexcept -> bool { return !(a == chars); }
        public: friend inline constexpr auto operator<<(std::ostream& os, strvw s) noexcept -> std::ostream& { return os << s.m_vw; }

        private: template<typename t_char_s> inline constexpr auto pfind(t_char_s x) const noexcept -> result<u64> {
            auto pos = m_vw.find(x);
            if (pos == base::npos) return none();
            return pos;
        }

        private: template<typename t_char_s> inline constexpr auto prfind(t_char_s x) const noexcept -> result<u64> {
            auto pos = m_vw.rfind(x);
            if (pos == base::npos) return none();
            return pos;
        }

        private: inline constexpr auto clamp_idx(u64 idx) const noexcept -> u64 {
            return idx > len() ? len() : idx;
        }
    };
}

namespace std {
    template<> struct hash<ulx::strvw> {
        ulx::u64 operator()(const ulx::strvw& s) const noexcept {
            return ulx::make_hash(std::string_view(s.chars(), s.len()));
        }
    };
}
