#pragma once
#include <ulix/types.hpp>
#include <ulix/autohasher.hpp>
#include <ulix/requires.hpp>
#include <cstring>

namespace ulx {
    template<u64 size = 64>
    class stablestr final {
        arr<char, size> m_arr;

        public: template<typename t_strvw = strvw>
            requires expect<t_strvw, strvw>
        inline constexpr stablestr(t_strvw view = "") noexcept {
            strvw sview = strvw(view);
            static_assert(size > 0, "stablestr size must be at least 1");

            auto len = std::min(sview.size(), size - 1);
            std::memcpy(m_arr.data(), sview.data(), len);
            m_arr[len] = '\0';
        }

        public: inline constexpr stablestr(const stablestr& other) noexcept {
            static_assert(size > 0, "stablestr size must be at least 1");
            auto len = std::min(other.len(), size - 1);
            std::memcpy(m_arr.data(), other.chars(), len);
            m_arr[len] = '\0';
        }

        public: inline constexpr stablestr(stablestr&& other) noexcept {
            static_assert(size > 0, "stablestr size must be at least 1");
            auto len = std::min(other.len(), size - 1);
            std::memcpy(m_arr.data(), other.chars(), len);
            m_arr[len] = '\0';
            other.m_arr[0] = '\0';
        }

        public: inline constexpr auto array() const noexcept -> const arr<char, size>& { return m_arr; }
        public: inline constexpr auto array() noexcept -> arr<char, size>& { return m_arr; }
        public: inline constexpr auto chars() const noexcept -> const char* { return m_arr.data(); }
        public: inline constexpr auto chars() noexcept -> char* { return m_arr.data(); }

        public: inline constexpr auto operator==(const stablestr& other) const noexcept -> bool {
            return std::strcmp(chars(), other.chars()) == 0;
        }

        public: inline constexpr auto operator=(const stablestr& other) noexcept -> stablestr& {
            if (this != &other) std::memcpy(m_arr.data(), other.m_arr.data(), size);
            return *this;
        }

        public: template<typename t_strvw = strvw>
            requires expect<t_strvw, strvw>
        inline constexpr auto operator=(t_strvw view) noexcept -> stablestr& {
            strvw sview = strvw(view);

            auto len = std::min(sview.size(), size - 1);
            std::memcpy(m_arr.data(), sview.data(), len);
            m_arr[len] = '\0';
            return *this;
        }

        public: inline constexpr auto operator!() noexcept -> bool {
            return strvw(m_arr) == "";
        }

        public: template<typename t_strvw>
            requires expect<t_strvw, strvw>
        inline constexpr auto operator+=(t_strvw view) noexcept -> stablestr& {
            strvw sview = strvw(view);

            auto cur_len = std::strlen(chars());
            auto remaining = size - cur_len - 1;
            auto copy_len = std::min(sview.size(), remaining);

            std::memcpy(m_arr.data() + cur_len, sview.data(), copy_len);
            m_arr[cur_len + copy_len] = '\0';
            return *this;
        }

        public: inline constexpr auto operator+=(const stablestr& str) noexcept -> stablestr& {
            auto cur_len = std::strlen(chars());
            auto remaining = size - cur_len - 1;
            auto copy_len = std::min(str.len(), remaining);

            std::memcpy(m_arr.data() + cur_len, str.chars(), copy_len);
            m_arr[cur_len + copy_len] = '\0';
            return *this;
        }

        public: inline constexpr auto operator+=(char ch) noexcept -> stablestr& {
            auto cur_len = std::strlen(chars());
            if (cur_len < size - 1) {
                m_arr[cur_len] = ch;
                m_arr[cur_len + 1] = '\0';
            }
            return *this;
        }

        public: template<typename t_strvw>
            requires expect<t_strvw, strvw>
        inline constexpr auto operator+(t_strvw view) const noexcept -> stablestr {
            strvw sview = strvw(view);

            stablestr result(*this);
            result += sview;
            return result;
        }

        public: inline constexpr auto operator+(char ch) const noexcept -> stablestr {
            stablestr result(*this);
            result += ch;
            return result;
        }

        public: inline constexpr auto operator+(const stablestr& other) const noexcept -> stablestr {
            return *this + other.chars();
        }

        public: friend inline constexpr auto operator+(char lhs, const stablestr& rhs) noexcept -> stablestr {
            stablestr result(strvw(&lhs, 1));
            result += rhs.chars();
            return result;
        }

        public: friend inline constexpr auto operator+(const char* lhs, const stablestr& rhs) noexcept -> stablestr {
            auto result = stablestr(lhs);
            result += rhs.chars();
            return result;
        }

        public: template<typename T>
        static inline constexpr auto from(T value) noexcept -> stablestr {
            stablestr result;
            auto [ptr, ec] = std::to_chars(result.m_arr.data(), result.m_arr.data() + size - 1, value);
            *ptr = '\0';
            return result;
        }

        public: inline constexpr auto operator[](u64 index) const noexcept -> char {
            return m_arr[index];
        }

        public: inline constexpr auto operator[](u64 index) noexcept -> char& {
            return m_arr[index];
        }

        public: inline constexpr operator strvw() const noexcept {
            return strvw(m_arr.data(), std::strlen(m_arr.data()));
        }

        public: friend inline constexpr auto operator<<(std::ostream& os, const stablestr& s) noexcept -> std::ostream& {
            os << strvw(s.m_arr.data(), std::strlen(s.m_arr.data()));
            return os;
        }

        public: inline constexpr auto begin() const noexcept -> const char* { return m_arr.data(); }
        public: inline constexpr auto end() const noexcept -> const char* { return m_arr.data() + size; }
        public: inline constexpr auto begin() noexcept -> char* { return m_arr.data(); }
        public: inline constexpr auto end() noexcept -> char* { return m_arr.data() + size; }
        public: inline constexpr auto len() const noexcept -> u64 { return std::strlen(chars()); }
        public: inline constexpr auto copy() const noexcept -> stablestr { return stablestr(*this); }
    };

    template<u64 size = 64>
    class stablebuf : public std::streambuf {
        stablestr<size> m_str;

        public: inline constexpr stablebuf() noexcept { setp(m_str.begin(), m_str.end()); }
        public: inline constexpr auto len() const noexcept -> u64 { return pptr() - pbase(); }
        public: inline constexpr auto str() noexcept -> stablestr<size>& { return m_str; }
    };

    template<u64 size = 64>
    class stablestream : public std::ostream {
        stablebuf<size> m_str;

        public: inline stablestream() noexcept: std::ostream(&m_str) {}
        public: inline auto len() const noexcept -> u64 { return m_str.len(); }
        public: inline auto str() noexcept -> stablestr<size>& { return m_str.str(); }
    };

    using u8char = stablestr<4>;
    using pathstr = stablestr<260>;
}

namespace std {
    template<ulx::u64 size> struct hash<ulx::stablestr<size>> {
        size_t operator()(const ulx::stablestr<size>& s) const noexcept {
            return ulx::make_hash(ulx::strvw(s.chars(), s.len()));
        }
    };
}
