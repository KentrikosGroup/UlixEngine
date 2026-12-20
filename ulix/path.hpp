#pragma once
#include <ulix/iterator.hpp>
#include <ulix/requires.hpp>
#include <ulix/result.hpp>
#include <ulix/stackstr.hpp>
#include <ulix/dynarr.hpp>
#include <ulix/types.hpp>
#include <ulix/winfunc.hpp>
#include <fstream>

namespace ulx {
    class path final {
        pathstr m_path;

        public: enum failure {
            path_doesnt_exists,
            path_isnot_file,
            open_file_failed
        };

        public: inline constexpr path() noexcept = default;

        public: template<typename t_pathstr>
            requires ulx::expect<t_pathstr, pathstr>
        inline constexpr path(t_pathstr&& path) noexcept: m_path(std::forward<t_pathstr>(path)) { correct_path(); }
        public: inline constexpr auto operator==(const path& other) const noexcept -> bool = default;

        public: template<typename t_str_or_bytes>
            requires std::is_same_v<t_str_or_bytes, str> ||
                     std::is_same_v<t_str_or_bytes, bytes>
        inline constexpr auto read() const noexcept -> result<t_str_or_bytes, failure> {
            if (!exists()) return path_doesnt_exists;
            if (!is_file()) return path_isnot_file;

            auto file = std::ifstream(m_path.chars(), std::ios::in | std::ios::binary);
            if (!file.is_open()) return open_file_failed;

            auto iter = iterator<std::istreambuf_iterator<char>>(std::istreambuf_iterator<char>(file), std::istreambuf_iterator<char>());
            return t_str_or_bytes(iter);
        }

        public: inline constexpr auto exists() const noexcept -> bool {
            auto warr = wchars<pathstr::stacklen()>(m_path);
            return GetFileAttributesW(warr.data()) != INVALID_FILE_ATTRIBUTES;
        }
        public: inline constexpr auto suffix() const noexcept -> pathstr {
            const char* dot = nullptr;
            const char* last_sep = nullptr;
            for (const char* c = m_path.begin(); *c; ++c) {
                if (*c == '.') dot = c;
                else if (*c == '/' || *c == '\\') { last_sep = c; dot = nullptr; }
            }
            if (!dot || (last_sep && dot == last_sep + 1)) return nullptr;
            return dot;
        }
        public: inline constexpr auto rep_suffix(const pathstr& suf) const noexcept -> path {
            const char* cur = m_path.chars();
            if (!cur || *cur == '\0') return *this;

            const char* dot = nullptr;
            const char* last_sep = nullptr;
            for (const char* c = cur; *c; ++c) {
                if (*c == '.') dot = c;
                else if (*c == '/' || *c == '\\') { last_sep = c; dot = nullptr; }
            }
            bool has_sfx = dot && dot != cur && !(last_sep && dot == last_sep + 1);
            u64 base_len = has_sfx ? static_cast<u64>(dot - cur) : strlen(cur);

            char buf[pathstr::stacklen()];
            if (base_len >= sizeof(buf)) base_len = sizeof(buf) - 1;
            memcpy(buf, cur, base_len);
            buf[base_len] = '\0';

            const char* s = suf.chars();
            if (s && *s) {
                u64 sl = strlen(s);
                if (base_len + sl < sizeof(buf)) memcpy(buf + base_len, s, sl + 1);
            }

            return path(pathstr(buf));
        }
        public: inline constexpr auto stem() const noexcept -> pathstr {
            const char* cur = m_path.chars();
            if (!cur || *cur == '\0') return nullptr;

            const char* name = cur;
            for (const char* c = cur; *c; ++c)
                if (*c == '/' || *c == '\\') name = c + 1;

            const char* dot = nullptr;
            for (const char* c = name; *c; ++c)
                if (*c == '.') dot = c;

            size_t len = (dot && dot != name) ? static_cast<size_t>(dot - name) : strlen(name);

            char buf[pathstr::stacklen()];
            if (len >= sizeof(buf)) len = sizeof(buf) - 1;
            memcpy(buf, name, len);
            buf[len] = '\0';

            return pathstr(buf);
        }
        public: inline constexpr auto str() const noexcept -> const pathstr& { return m_path; }

        public: inline static constexpr auto cwd() noexcept -> path {
            wchar_t wbuf[pathstr::stacklen()]; GetCurrentDirectoryW(pathstr::stacklen(), wbuf);
            return wstacks<pathstr::stacklen()>(wbuf);
        }

        public: friend inline constexpr auto operator<<(std::ostream& os, const path& pat) noexcept -> std::ostream& {
            os << pat.str();
            return os;
        }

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

        public: inline constexpr auto create_dir() const noexcept -> bool {
            if (m_path.len() == 0) return false;

            auto warr = wchars<pathstr::stacklen()>(m_path);
            DWORD attr = GetFileAttributesW(warr.data());
            if (attr != INVALID_FILE_ATTRIBUTES)
                return (attr & FILE_ATTRIBUTE_DIRECTORY) != 0;

            path parent_path = parent();
            if (parent_path.str().len() > 0 && !parent_path.create_dir())
                return false;

            return CreateDirectoryW(warr.data(), nullptr) != 0;
        }

        public: template<typename... Args>
        inline constexpr auto with(Args&&... args) const noexcept -> path {
            path result = *this;
            ((result = result.withps(std::forward<Args>(args))), ...);
            return result;
        }

        public: inline constexpr auto write(const ulx::str& content) const noexcept -> result<none, failure> {
            if (!exists()) return path_doesnt_exists;
            if (!is_file()) return path_isnot_file;

            std::ofstream file(m_path.chars());
            if (!file.is_open()) return open_file_failed;
            file.write(content.c_str(), content.length());
            return none();
        }

        public: inline constexpr auto write(const bytes& content) const noexcept -> result<none, failure> {
            if (!exists()) return path_doesnt_exists;
            if (!is_file()) return path_isnot_file;

            std::ofstream file(m_path.chars(), std::ios::binary);
            if (!file.is_open()) return open_file_failed;
            file.write(reinterpret_cast<const char*>(content.data()), content.len());
            return none();
        }

        public: inline constexpr auto is_file() const noexcept -> bool {
            auto warr = wchars<pathstr::stacklen()>(m_path);
            DWORD attr = GetFileAttributesW(warr.data());
            if (attr == INVALID_FILE_ATTRIBUTES) return false;
            if (attr & FILE_ATTRIBUTE_DIRECTORY) return false;
            if (attr & FILE_ATTRIBUTE_REPARSE_POINT) return false;
            return true;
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
