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

        public: inline constexpr stackstr(const stackstr&) noexcept = default;
        public: inline constexpr stackstr(stackstr&&) noexcept = default;
        public: inline constexpr auto operator==(std::nullptr_t)        const noexcept -> bool { return operator!(); }
        public: inline constexpr auto operator==(const stackstr& other) const noexcept -> bool { return std::strcmp(chars(), other.chars()) == 0; }
        public: inline constexpr auto operator==(const char* chars)     const noexcept -> bool { return std::strcmp(this->chars(), chars) == 0; }
        public: inline constexpr auto operator==(const wchar_t* wchars) const noexcept -> bool { if (wchars == nullptr) return len() == 0; int n = WideCharToMultiByte(CP_UTF8, 0, wchars, -1, nullptr, 0, nullptr, nullptr); if (n <= 0) return false; --n; if (n != len()) return false; char buf[c_len]; int wrt = WideCharToMultiByte(CP_UTF8, 0, wchars, -1, buf, c_len, nullptr, nullptr); if (wrt <= 0) return false; return std::memcmp(chars(), buf, n) == 0; }
        public: inline constexpr auto operator==(char c)                const noexcept -> bool { return len() == 1 && chars()[0] == c; }
        public: inline constexpr auto operator==(wchar_t wc)            const noexcept -> bool { char buf[8]; int n = WideCharToMultiByte(CP_UTF8, 0, &wc, 1, buf, sizeof(buf), nullptr, nullptr); if (n <= 0) return false; return len() == n && std::memcmp(chars(), buf, n) == 0; }
        public: inline constexpr auto operator!=(const stackstr& other) const noexcept -> bool { return !operator==(other); }
        public: inline constexpr auto operator!=(const char* chars)     const noexcept -> bool { return !operator==(chars); }
        public: inline constexpr auto operator!=(const wchar_t* wchars) const noexcept -> bool { return !operator==(wchars); }
        public: inline constexpr auto operator!=(char c)                const noexcept -> bool { return !operator==(c); }
        public: inline constexpr auto operator!=(wchar_t wc)            const noexcept -> bool { return !operator==(wc); }
        public: inline constexpr auto operator!() noexcept -> bool { return std::strcmp(chars(), "") == 0; }

        public: inline constexpr stackstr(strvw vw) noexcept {
            auto len = std::min(vw.len(), c_len - 1);
            std::memcpy(m_array.data(), vw.chars(), len);
            m_array[len] = '\0';
        }
            
        public: inline constexpr stackstr(std::nullptr_t) noexcept { m_array[0] = '\0'; }
        public: inline constexpr stackstr(const char* chars) noexcept {
            auto len = std::min(std::strlen(chars), c_len - 1);
            std::memcpy(m_array.data(), chars, len);
            m_array[len] = '\0';
        }

        public: inline constexpr stackstr(char c = '\0') noexcept {
            auto len = std::min(1ull, c_len - 1);
            std::memcpy(m_array.data(), &c, len);
            m_array[len] = '\0';
        }

        public: inline constexpr stackstr(const wchar_t* wchars) noexcept {
            u64 n = WideCharToMultiByte(CP_UTF8, 0, wchars, std::wcslen(wchars), m_array.data(), c_len - 1, nullptr, nullptr);
            m_array[std::min(n, c_len - 1)] = '\0';
        }

        public: inline constexpr stackstr(wchar_t wc) noexcept {
            int n = WideCharToMultiByte(CP_UTF8, 0, &wc, 1, m_array.data(), c_len - 1, nullptr, nullptr);
            m_array[std::min(n, c_len - 1)] = '\0';
        }

        public: inline constexpr auto operator+(const char* chars) const noexcept -> stackstr {
            auto result = *this;
            auto clen = result.len();
            auto nlen = std::min(std::strlen(chars), c_len - 1 - clen);
            std::memcpy(result.m_array.data() + clen, chars, nlen);
            result.m_array[clen + nlen] = '\0';
            return result;
        }

        public: template<typename t_other> requires expect<t_other, stackstr>
        inline constexpr auto operator+(const t_other& other) const noexcept -> stackstr {
            auto conved = conv(other);
            return operator+(conved.chars());
        }

        public: inline constexpr auto operator+(const wchar_t* wchars) const noexcept -> stackstr {
            auto conved = stackstr(wchars);
            return operator+(conved.chars());
        }

        public: inline constexpr auto operator+(char c) const noexcept -> stackstr {
            auto result = *this;
            auto clen = result.len();
            auto nlen = std::min(1ull, c_len - 1 - clen);
            std::memcpy(result.m_array.data() + clen, &c, nlen);
            result.m_array[clen + nlen] = '\0';
            return result;
        }
        
        public: inline constexpr auto operator+(wchar_t wc) const noexcept -> stackstr {
            auto result = *this;
            auto clen = result.len();
            int n = WideCharToMultiByte(CP_UTF8, 0, &wc, 1, result.m_array.data() + clen, c_len - 1 - clen, nullptr, nullptr);
            result.m_array[clen + (n > 0 ? n : 0)] = '\0';
            return result;
        }

        public: inline constexpr auto operator+=(const char* chars) noexcept -> stackstr& {
            return *this = operator+(chars);
        }
        
        public: template<typename t_other> requires expect<t_other, stackstr>
        inline constexpr auto operator+=(const t_other& other) noexcept -> stackstr& {
            return *this = operator+(other);
        }
        
        public: inline constexpr auto operator+=(const wchar_t* wchars) noexcept -> stackstr& {
            return *this = operator+(wchars);
        }
        
        public: inline constexpr auto operator+=(char c) noexcept -> stackstr& {
            return *this = operator+(c);
        }
        
        public: inline constexpr auto operator+=(wchar_t wc) noexcept -> stackstr& {
            return *this = operator+(wc);
        }

        public: inline constexpr auto operator=(stackstr&& other) noexcept -> stackstr& = default;
        public: inline constexpr auto operator=(const stackstr& other) noexcept -> stackstr& = default;

        public: inline constexpr auto operator=(const char* chars) noexcept -> stackstr& {
            *this = stackstr(chars);
            return *this;
        }

        public: inline constexpr auto operator=(const wchar_t* wchars) noexcept -> stackstr& {
            *this = stackstr(wchars);
            return *this;
        }

        public: inline constexpr auto array()       noexcept ->       base& { return m_array; }
        public: inline constexpr auto array() const noexcept -> const base& { return m_array; }
        public: inline constexpr auto chars()       noexcept ->       char* { return m_array.data(); }
        public: inline constexpr auto chars() const noexcept -> const char* { return m_array.data(); }
        public: inline constexpr auto wchars(wchar_t* buf, u32 cap) const noexcept -> void { MultiByteToWideChar(CP_UTF8, 0, m_array.data(), -1, buf, cap); }

        public: inline constexpr auto operator[](u64 index) const noexcept -> char  { return m_array[index]; }
        public: inline constexpr auto operator[](u64 index)       noexcept -> char& { return m_array[index]; }
            
        public: template<typename t_any>
        static inline constexpr auto from(t_any value) noexcept -> stackstr {
            stackstr result;
            auto [ptr, ec] = std::to_chars(result.m_array.data(), result.m_array.data() + c_len - 1, value);
            *ptr = '\0';
            return result;
        }

        public: friend inline constexpr auto operator<<(std::ostream& os, const stackstr& s) noexcept -> std::ostream& {
            os << strvw(s.m_array.data(), std::strlen(s.m_array.data()));
            return os;
        }

        public: inline constexpr auto begin()       noexcept ->       char* { return m_array.data(); }
        public: inline constexpr auto begin() const noexcept -> const char* { return m_array.data(); }
        public: inline constexpr auto end()         noexcept ->       char* { return m_array.data() + len(); }
        public: inline constexpr auto end()   const noexcept -> const char* { return m_array.data() + len(); }
        public: inline constexpr auto len()   const noexcept -> u64 { return std::strlen(chars()); }
        public: inline constexpr auto copy()  const noexcept -> stackstr { return stackstr(*this); }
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
