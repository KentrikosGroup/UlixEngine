#pragma once
#include <ulix/requires.hpp>
#include <ulix/path.hpp>
#include <ulix/size.hpp>

namespace ulx {
    class svg final {
        path m_path;
        size m_size;

        public: template<typename t_path, typename t_size>
            requires expect<t_path, path> &&
                     expect<t_size, size>
        inline explicit constexpr svg(t_path&& path, t_size&& size) noexcept:
                m_path(std::forward<t_path>(path)), m_size(std::forward<t_size>(size)) {}

        public: template<typename t_path>
            requires expect<t_path, path>
        inline explicit constexpr svg(t_path&& path, f32 w, f32 h) noexcept:
                m_path(std::forward<t_path>(path)), m_size(w, h) {}

        public: inline constexpr auto get_path() const noexcept -> const path& { return m_path; }
        public: inline constexpr auto get_size() const noexcept -> const size& { return m_size; }
        public: inline constexpr auto operator==(const svg& other) const noexcept -> bool { 
            return m_path == other.m_path &&
                   m_size == other.m_size;
        }
    };
}
