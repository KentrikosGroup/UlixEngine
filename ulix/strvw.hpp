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

        public: inline constexpr auto substr(u64 pos, u64 count = -1) const noexcept -> strvw {
            if (pos >= m_vw.size()) return {};
            return strvw(m_vw.data() + pos, std::min(count, m_vw.size() - pos));
        }

        public: inline constexpr auto startswith(strvw prefix) const noexcept -> bool { return m_vw.starts_with(prefix.m_vw); }
        public: inline constexpr auto endswith(strvw suffix)   const noexcept -> bool { return m_vw.ends_with(suffix.m_vw); }

        public: inline constexpr auto find(char c) const noexcept -> result<u64> {
            auto pos = m_vw.find(c);
            if (pos == base::npos) return none();
            return pos;
        }

        public: friend inline constexpr auto operator==(strvw a, strvw b) noexcept -> bool { return a.m_vw == b.m_vw; }
        public: friend inline constexpr auto operator==(strvw a, const char* chars) noexcept -> bool { return a == strvw(chars); }
        public: friend inline constexpr auto operator!=(strvw a, strvw b) noexcept -> bool { return !(a == b); }
        public: friend inline constexpr auto operator!=(strvw a, const char* chars) noexcept -> bool { return !(a == chars); }

        public: friend inline constexpr auto operator<<(std::ostream& os, strvw s) noexcept -> std::ostream& {
            os.write(s.m_vw.data(), s.m_vw.size());
            return os;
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