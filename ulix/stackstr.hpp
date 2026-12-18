#pragma once
#define UNICODE
#define NOMINMAX
#define WIN32_LEAN_AND_MEAN

#include <ulix/types.hpp>
#include <ulix/autohasher.hpp>
#include <ulix/requires.hpp>
#include <cstring>
#include <windows.h>

namespace ulx {
    template<u64 c_size = 64> class stackstr final {
        arr<char, c_size> m_array;

        public: template<typename t_strvw = strvw>
            requires expect<t_strvw, strvw>
        inline constexpr stackstr(t_strvw view = "") noexcept {
            strvw sview = strvw(view);
            static_assert(c_size > 0, "stablestr size must be at least 1");

            auto len = std::min(sview.size(), c_size - 1);
            std::memcpy(m_array.data(), sview.data(), len);
            m_array[len] = '\0';
        }

        public: inline constexpr stackstr(const stackstr& other) noexcept {
            static_assert(c_size > 0, "stablestr size must be at least 1");
            auto len = std::min(other.len(), c_size - 1);
            std::memcpy(m_array.data(), other.chars(), len);
            m_array[len] = '\0';
        }

        public: inline constexpr stackstr(const wchar_t* wchars) noexcept {
            static_assert(c_size > 0, "stablestr size must be at least 1");
            u64 n = WideCharToMultiByte(CP_UTF8, 0, wchars, std::wcslen(wchars), m_array.data(), c_size - 1, nullptr, nullptr);
            auto len = (n > 0) ? std::min(n, c_size - 1) : 0;
            m_array[len] = '\0';
        }

        public: inline constexpr stackstr(stackstr&& other) noexcept {
            static_assert(c_size > 0, "stablestr size must be at least 1");
            auto len = std::min(other.len(), c_size - 1);
            std::memcpy(m_array.data(), other.chars(), len);
            m_array[len] = '\0';
            other.m_array[0] = '\0';
        }

        public: inline constexpr auto array() const noexcept -> const arr<char, c_size>& { return m_array; }
        public: inline constexpr auto array() noexcept -> arr<char, c_size>& { return m_array; }
        public: inline constexpr auto chars() const noexcept -> const char* { return m_array.data(); }
        public: inline constexpr auto chars() noexcept -> char* { return m_array.data(); }
        public: inline constexpr auto wchars(wchar_t* buf, u32 cap) const noexcept -> void { MultiByteToWideChar(CP_UTF8, 0, m_array.data(), -1, buf, cap); }

        public: inline constexpr auto operator==(const stackstr& other) const noexcept -> bool {
            return std::strcmp(chars(), other.chars()) == 0;
        }

        public: inline constexpr auto operator=(const stackstr& other) noexcept -> stackstr& {
            if (this != &other) std::memcpy(m_array.data(), other.m_array.data(), c_size);
            return *this;
        }

        public: template<typename t_strvw = strvw>
            requires expect<t_strvw, strvw>
        inline constexpr auto operator=(t_strvw view) noexcept -> stackstr& {
            strvw sview = strvw(view);

            auto len = std::min(sview.size(), c_size - 1);
            std::memcpy(m_array.data(), sview.data(), len);
            m_array[len] = '\0';
            return *this;
        }

        public: inline constexpr auto operator!() noexcept -> bool {
            return strvw(m_array) == "";
        }

        public: template<typename t_strvw>
            requires expect<t_strvw, strvw>
        inline constexpr auto operator+=(t_strvw view) noexcept -> stackstr& {
            strvw sview = strvw(view);

            auto cur_len = std::strlen(chars());
            auto remaining = c_size - cur_len - 1;
            auto copy_len = std::min(sview.size(), remaining);

            std::memcpy(m_array.data() + cur_len, sview.data(), copy_len);
            m_array[cur_len + copy_len] = '\0';
            return *this;
        }

        public: inline constexpr auto operator+=(const stackstr& str) noexcept -> stackstr& {
            auto cur_len = std::strlen(chars());
            auto remaining = c_size - cur_len - 1;
            auto copy_len = std::min(str.len(), remaining);

            std::memcpy(m_array.data() + cur_len, str.chars(), copy_len);
            m_array[cur_len + copy_len] = '\0';
            return *this;
        }

        public: inline constexpr auto operator+=(char ch) noexcept -> stackstr& {
            auto cur_len = std::strlen(chars());
            if (cur_len < c_size - 1) {
                m_array[cur_len] = ch;
                m_array[cur_len + 1] = '\0';
            }
            return *this;
        }

        public: template<typename t_strvw>
            requires expect<t_strvw, strvw>
        inline constexpr auto operator+(t_strvw view) const noexcept -> stackstr {
            strvw sview = strvw(view);

            stackstr result(*this);
            result += sview;
            return result;
        }

        public: inline constexpr auto operator+(char ch) const noexcept -> stackstr {
            stackstr result(*this);
            result += ch;
            return result;
        }

        public: inline constexpr auto operator+(const stackstr& other) const noexcept -> stackstr {
            return *this + other.chars();
        }

        public: friend inline constexpr auto operator+(char lhs, const stackstr& rhs) noexcept -> stackstr {
            stackstr result(strvw(&lhs, 1));
            result += rhs.chars();
            return result;
        }

        public: friend inline constexpr auto operator+(const char* lhs, const stackstr& rhs) noexcept -> stackstr {
            auto result = stackstr(lhs);
            result += rhs.chars();
            return result;
        }

        public: template<typename t_any>
        static inline constexpr auto from(t_any value) noexcept -> stackstr {
            stackstr result;
            auto [ptr, ec] = std::to_chars(result.m_array.data(), result.m_array.data() + c_size - 1, value);
            *ptr = '\0';
            return result;
        }

        public: inline constexpr auto operator[](u64 index) const noexcept -> char {
            return m_array[index];
        }

        public: inline constexpr auto operator[](u64 index) noexcept -> char& {
            return m_array[index];
        }

        public: inline constexpr operator strvw() const noexcept {
            return strvw(m_array.data(), std::strlen(m_array.data()));
        }

        public: friend inline constexpr auto operator<<(std::ostream& os, const stackstr& s) noexcept -> std::ostream& {
            os << strvw(s.m_array.data(), std::strlen(s.m_array.data()));
            return os;
        }

        public: inline constexpr auto begin() const noexcept -> const char* { return m_array.data(); }
        public: inline constexpr auto end() const noexcept -> const char* { return m_array.data() + c_size; }
        public: inline constexpr auto begin() noexcept -> char* { return m_array.data(); }
        public: inline constexpr auto end() noexcept -> char* { return m_array.data() + c_size; }
        public: inline constexpr auto len() const noexcept -> u64 { return std::strlen(chars()); }
        public: inline constexpr auto copy() const noexcept -> stackstr { return stackstr(*this); }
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
