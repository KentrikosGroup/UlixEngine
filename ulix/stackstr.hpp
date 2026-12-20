#pragma once
#define UNICODE
#define NOMINMAX
#define WIN32_LEAN_AND_MEAN

#include <ulix/stackarr.hpp>
#include <ulix/strvw.hpp>
#include <ulix/types.hpp>
#include <ulix/autohasher.hpp>
#include <ulix/requires.hpp>
#include <cstring>
#include <windows.h>

namespace ulx {
    template<u64 c_len = 64> class stackstr final {
        static_assert(c_len > 0, "stablestr size must be at least 1");
        stackarr<char, c_len> m_array;


        public: using base = stackarr<char, c_len>;
        public: inline constexpr stackstr() noexcept = default;
        public: inline constexpr stackstr(const stackstr&) noexcept = default;
        public: inline constexpr stackstr(stackstr&&) noexcept = default;
        public: inline constexpr stackstr(const char* chars) noexcept { assraw(chars, std::strlen(chars)); }
        public: inline constexpr stackstr(strvw vw) noexcept { assraw(vw.chars(), vw.len()); }
        public: inline constexpr stackstr(char c) noexcept { assraw(&c, 1); }

        public: friend inline constexpr auto operator==(const stackstr& s, std::nullptr_t)        noexcept -> bool { return !s; }
        public: friend inline constexpr auto operator==(const stackstr& s, const stackstr& other) noexcept -> bool { return std::strcmp(s.chars(), other.chars()) == 0; }
        public: friend inline constexpr auto operator==(const stackstr& s, const char* chars)     noexcept -> bool { return std::strcmp(s.chars(), chars) == 0; }
        public: friend inline constexpr auto operator==(const stackstr& s, strvw vw)              noexcept -> bool { return s.len() == vw.len() && std::memcmp(s.chars(), vw.chars(), s.len()) == 0; }
        public: friend inline constexpr auto operator==(const stackstr& s, char c)                noexcept -> bool { return s.len() == 1 && s.chars()[0] == c; }
        public: friend inline constexpr auto operator!=(const stackstr& s, const stackstr& other) noexcept -> bool { return !(s == other); }
        public: friend inline constexpr auto operator!=(const stackstr& s, const char* chars)     noexcept -> bool { return !(s == chars); }
        public: friend inline constexpr auto operator!=(const stackstr& s, strvw vw)              noexcept -> bool { return !(s == vw); }
        public: friend inline constexpr auto operator!=(const stackstr& s, char c)                noexcept -> bool { return !(s == c); }
        public: friend inline constexpr auto operator! (const stackstr& s)                        noexcept -> bool { return s.len() == 0; }

        public: template<typename t_other> requires expect<t_other, stackstr>
        friend inline constexpr auto operator+(const stackstr& s, const t_other& other) noexcept -> stackstr { auto conved = conv(other); return s + conved.chars(); }
        public: friend inline constexpr auto operator+(const stackstr& s, const char* chars) noexcept -> stackstr { return s.addraw(chars, std::strlen(chars)); }
        public: friend inline constexpr auto operator+(const stackstr& s, strvw vw)          noexcept -> stackstr { return s.addraw(vw.chars(), vw.len()); }
        public: friend inline constexpr auto operator+(const stackstr& s, char c)            noexcept -> stackstr { return s.addraw(&c, 1); }

        public: template<typename t_other> requires expect<t_other, stackstr>
                inline constexpr auto operator+=(const t_other& other)        noexcept -> stackstr& { return *this = *this + other; }
        public: inline constexpr auto operator+=(const char* chars)           noexcept -> stackstr& { return *this = *this + chars; }
        public: inline constexpr auto operator+=(strvw vw)                    noexcept -> stackstr& { return *this = *this + vw; }
        public: inline constexpr auto operator+=(char c)                      noexcept -> stackstr& { return *this = *this + c; }

        public: inline constexpr auto operator=(stackstr&& other)             noexcept -> stackstr& = default;
        public: inline constexpr auto operator=(const stackstr& other)        noexcept -> stackstr& = default;
        public: inline constexpr auto operator=(const char* chars)            noexcept -> stackstr& { *this = stackstr(chars); return *this; }
        public: inline constexpr auto operator=(strvw vw)                     noexcept -> stackstr& { *this = stackstr(vw); return *this; }
        public: inline constexpr auto operator=(char c)                       noexcept -> stackstr& { *this = stackstr(c); return *this; }

        public: inline constexpr auto operator[](u64 index) const noexcept -> char  { return m_array[index]; }
        public: inline constexpr auto operator[](u64 index)       noexcept -> char& { return m_array[index]; }


        public: inline constexpr auto array()       noexcept ->       base& { return m_array; }
        public: inline constexpr auto array() const noexcept -> const base& { return m_array; }
        public: inline constexpr auto chars()       noexcept ->       char* { return m_array.data(); }
        public: inline constexpr auto chars() const noexcept -> const char* { return m_array.data(); }
        public: inline constexpr auto begin()       noexcept ->       char* { return m_array.data(); }
        public: inline constexpr auto begin() const noexcept -> const char* { return m_array.data(); }
        public: inline constexpr auto end()         noexcept ->       char* { return m_array.data() + len(); }
        public: inline constexpr auto end()   const noexcept -> const char* { return m_array.data() + len(); }
        public: inline constexpr auto len()   const noexcept -> u64 { return std::strlen(chars()); }

        public: inline constexpr auto fill(const char c)    noexcept -> void { m_array.fill(c); }
        public: inline constexpr auto swap(stackstr& other) noexcept -> void { m_array.swap(other.m_array); }
        public: inline constexpr auto copy()                const noexcept -> stackstr { return stackstr(*this); }

        public: inline constexpr auto startswith(const stackstr& prefix) const noexcept -> bool { return strvw(chars()).startswith(prefix.chars()); }
        public: inline constexpr auto startswith(const char* prefix)     const noexcept -> bool { return strvw(chars()).startswith(prefix); }
        public: inline constexpr auto startswith(strvw prefix)           const noexcept -> bool { return strvw(chars()).startswith(prefix.chars()); }
        public: inline constexpr auto startswith(char prefix)            const noexcept -> bool { return strvw(chars()).startswith(prefix); }
        public: inline constexpr auto endswith(const stackstr& suffix)   const noexcept -> bool { return strvw(chars()).endswith(suffix.chars()); }
        public: inline constexpr auto endswith(const char* suffix)       const noexcept -> bool { return strvw(chars()).endswith(suffix); }
        public: inline constexpr auto endswith(strvw suffix)             const noexcept -> bool { return strvw(chars()).endswith(suffix.chars()); }
        public: inline constexpr auto endswith(char suffix)              const noexcept -> bool { return strvw(chars()).endswith(suffix); }
        public: inline constexpr auto find(const stackstr& s)            const noexcept -> result<u64> { return strvw(chars()).find(s.chars()); }
        public: inline constexpr auto find(const char* chars)            const noexcept -> result<u64> { return strvw(this->chars()).find(chars); }
        public: inline constexpr auto find(strvw vw)                     const noexcept -> result<u64> { return strvw(chars()).find(vw.chars()); }
        public: inline constexpr auto find(char c)                       const noexcept -> result<u64> { return strvw(chars()).find(c); }
        public: inline constexpr auto rfind(const stackstr& s)           const noexcept -> result<u64> { return strvw(chars()).rfind(s.chars()); }
        public: inline constexpr auto rfind(const char* chars)           const noexcept -> result<u64> { return strvw(this->chars()).rfind(chars); }
        public: inline constexpr auto rfind(strvw vw)                    const noexcept -> result<u64> { return strvw(chars()).rfind(vw.chars()); }
        public: inline constexpr auto rfind(char c)                      const noexcept -> result<u64> { return strvw(chars()).rfind(c); }
        public: inline constexpr auto substr(u64 start, u64 end = base::npos) const noexcept -> stackstr { return strvw(chars()).substr(start, end); }
        public: inline constexpr auto substrvw(u64 start, u64 end = base::npos) const noexcept -> strvw { return strvw(chars()).substr(start, end); }
        public: inline constexpr auto rsubstr(u64 start, u64 end) const noexcept -> stackstr { return strvw(chars()).rsubstr(start, end); }
        public: inline constexpr auto rsubstrvw(u64 start, u64 end) const noexcept -> strvw { return strvw(chars()).rsubstr(start, end); }


        public: template<typename t_any>
        inline static constexpr auto from(t_any value) noexcept -> stackstr {
            stackstr result;
            auto [ptr, ec] = std::to_chars(result.m_array.data(), result.m_array.data() + c_len - 1, value);
            *ptr = '\0';
            return result;
        }
        public: inline static constexpr auto stacklen() noexcept -> u64 { return c_len; }
        public: friend inline constexpr auto operator<<(std::ostream& os, const stackstr& s) noexcept -> std::ostream& { return os << strvw(s.chars(), s.len()); }


        private: inline constexpr void assraw(const char* data, std::size_t n) noexcept {
            auto len = std::min(n, c_len - 1);
            std::memcpy(m_array.data(), data, len);
            m_array[len] = '\0';
        }
        private: inline constexpr auto addraw(const char* data, std::size_t n) const noexcept -> stackstr {
            auto result = *this;
            auto clen = result.len();
            auto nlen = std::min(n, c_len - 1 - clen);
            std::memcpy(result.m_array.data() + clen, data, nlen);
            result.m_array[clen + nlen] = '\0';
            return result;
        }
    };

    template<u64 size = 64>
    class stacksbuf : public std::streambuf {
        stackstr<size> m_str;

        public: inline constexpr stacksbuf() noexcept { setp(m_str.begin(), m_str.end()); }
        public: inline constexpr auto len() const noexcept -> u64 { return pptr() - pbase(); }
        public: inline constexpr auto str() noexcept -> stackstr<size>& { return m_str; }
    };

    template<u64 size = 64>
    class stackstream : public std::ostream {
        stacksbuf<size> m_str;

        public: inline stackstream() noexcept: std::ostream(&m_str) {}
        public: inline auto len() const noexcept -> u64 { return m_str.len(); }
        public: inline auto str() noexcept -> stackstr<size>& { return m_str.str(); }
    };

    using u8char = stackstr<4>;
    using pathstr = stackstr<260>;
}

namespace std {
    template<ulx::u64 size> struct hash<ulx::stackstr<size>> {
        size_t operator()(const ulx::stackstr<size>& s) const noexcept {
            return ulx::make_hash(ulx::strvw(s.chars(), s.len()));
        }
    };
}
