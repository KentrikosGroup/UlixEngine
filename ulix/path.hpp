#pragma once
#include <ulix/requires.hpp>
#include <ulix/stablestr.hpp>
#include <ulix/types.hpp>
#include <filesystem>
#include <fstream>

namespace ulx {
    class path final {
        pathstr m_path;

        public: inline constexpr path() noexcept = default;

        public: template<typename t_pathstr>
                requires ulx::expect<t_pathstr, pathstr>
        inline constexpr path(t_pathstr&& path) noexcept: m_path(std::forward<t_pathstr>(path)) { correct_path(); }
        public: inline constexpr path(std::filesystem::path&& path) noexcept: m_path(std::move(path.string())) { correct_path(); }
        public: inline constexpr path(const std::filesystem::path& path) noexcept: m_path(path.string()) { correct_path(); }
        public: inline constexpr auto operator==(const path& other) const noexcept -> bool = default;

        public: inline constexpr auto read_str() const noexcept -> str {
            std::ifstream file_handle = std::ifstream(m_path.chars());
            if (!file_handle.is_open()) return {};

            return ulx::str(std::istreambuf_iterator<char>(file_handle), std::istreambuf_iterator<char>());
        }

        public: inline constexpr auto read_bytes() const noexcept -> bytes {
            std::ifstream file_handle = std::ifstream(m_path.chars(), std::ios::binary);
            if (!file_handle.is_open()) return {};

            return bytes(std::istreambuf_iterator<char>(file_handle), std::istreambuf_iterator<char>());
        }

        public: inline constexpr auto exists() const noexcept -> bool { return std::filesystem::exists(m_path.chars()); }
        public: inline constexpr auto suffix() const noexcept -> str { return std::filesystem::path(m_path.chars()).extension().string(); }
        public: inline constexpr auto str() const noexcept -> const pathstr& { return m_path; }

        private: inline constexpr auto withps(const pathstr& subpath) const noexcept -> path {
            const char* cur = m_path.chars();
            const char* sub = subpath.chars();

            if (!cur || !sub || *sub == '\0') return *this;
            while (*sub == '/' || *sub == '\\') ++sub;

            size_t cur_len = strlen(cur);
            bool need_sep = (cur_len > 0 && cur[cur_len - 1] != '\\');
            pathstr result_str = m_path;
            if (need_sep) result_str += '\\';
            result_str += sub;

            return path(result_str);
        }

        public: template<typename... Args>
        inline constexpr auto with(Args&&... args) const noexcept -> path {
            path result = *this;
            ((result = result.withps(std::forward<Args>(args))), ...);
            return result;
        }

        public: inline constexpr auto write(const ulx::str& content) const noexcept -> void {
            std::ofstream file_handle(m_path.chars(), std::ios::binary);
            file_handle.write(content.c_str(), content.length());
        }

        public: inline constexpr auto write(const bytes& content) const noexcept -> void {
            std::ofstream file_handle(m_path.chars(), std::ios::binary);
            file_handle.write(reinterpret_cast<const char*>(content.data()), content.size());
        }

        private: inline constexpr auto correct_path() noexcept -> void {
            char* start = m_path.chars();
            char* s = start;
            if (!s) return;

            while (*s && isspace(*s)) ++s;
            if (*s == '\0') { start[0] = '\0'; return; }

            char* end = s + strlen(s) - 1;
            while (end > s && isspace(*end)) --end;

            size_t o = 0;
            bool net = (s[0] == '/' || s[0] == '\\') && (s[1] == '/' || s[1] == '\\');
            if (net) {
                start[o++] = '\\'; start[o++] = '\\';
                s += 2;
                while (s <= end && (*s == '/' || *s == '\\')) ++s;
            }

            while (s <= end) {
                if (*s == '/' || *s == '\\') {
                    start[o++] = '\\';
                    ++s;
                    while (s <= end && (*s == '/' || *s == '\\')) ++s;
                } else {
                    start[o++] = *s++;
                }
            }

            if (o > 0 && start[o-1] == '\\') {
                bool keep = (o == 3 && start[1] == ':') || (net && o == 2);
                if (!keep) o--;
            }

            start[o] = '\0';
        }

        public: inline constexpr auto parent() const noexcept -> path {
            const char* cur = m_path.chars();
            if (!cur || *cur == '\0') return *this;

            size_t len = m_path.len();
            size_t pos = len;
            while (pos > 0) {
                --pos;
                if (cur[pos] == '\\') break;
            }

            if (pos == 0 && cur[pos] != '\\') return path();
            if (pos == 1 && cur[0] == '\\' && cur[1] == '\\') {
                size_t pos2 = len;
                while (pos2 > 2) {
                    --pos2;
                    if (cur[pos2] == '\\') break;
                }
                if (pos2 > 2) pos = pos2;
            }

            pathstr result_str = m_path;
            char* s = result_str.chars();
            s[pos] = '\0';

            return path(result_str);
        }
    };
}

namespace std {
    template<> struct hash<ulx::path> {
        inline constexpr auto operator()(const ulx::path& p) const noexcept -> ulx::u64 {
            return ulx::make_hash(p.str());
        }
    };
}
