#pragma once
#include <ulix/path.hpp>
#include <ulix/types.hpp>
#include <ulix/stablestr.hpp>
#include <ulix/requires.hpp>
#include <ulix/autohasher.hpp>

namespace ulx {
    class font final {
        path m_path;
        f32 m_size;

        public: template<typename t_path = path>
            requires ulx::expect<t_path, path>
        inline constexpr font(t_path&& path = "arial.ttf", f32 size = 16) noexcept: 
            m_path(std::forward<t_path>(path)), m_size(size) {}

        public: inline constexpr auto operator==(const font& other) const noexcept -> bool {
            return m_path == other.m_path &&
                   m_size == other.m_size;
        }

        public: template<typename _pathstr>
            requires ulx::expect<_pathstr, pathstr>
        inline constexpr auto path(_pathstr&& name) noexcept -> font& {
            m_path = std::forward<_pathstr>(name);
            return *this;
        }

        public: inline constexpr auto size(f32 size) noexcept -> font& {
            m_size = size;
            return *this;
        }

        public: inline constexpr auto get_path() const noexcept -> const ulx::path& { return m_path; }
        public: inline constexpr auto get_size() const noexcept -> f32 { return m_size; }

        public: inline constexpr auto make(f32 size = 16) const noexcept -> font {
            return { m_path, size };
        }
    };
}

namespace std {
    template<> struct hash<ulx::font> {
        size_t operator()(const ulx::font& f) const noexcept {
            return ulx::make_hash(f.get_path(), f.get_size());
        }
    };
}
