#pragma once
#include <ulix/path.hpp>
#include <ulix/requires.hpp>
#include <ulix/stablestr.hpp>

namespace ulx {
    class appinfo final {
        stablestr<> m_appid;
        path        m_cachedir;
        path        m_iconfile;

        public: inline constexpr appinfo() noexcept = default;

        public: template<typename t_appid_stablestr, typename t_cache_path>
            requires expect<t_appid_stablestr, stablestr<>> && expect<t_cache_path, path>
        inline constexpr appinfo(t_appid_stablestr&& appid, t_cache_path&& cache) noexcept: 
            m_appid(appid), m_cachedir(cache) { }

        public: template<typename t_icon_path>
            requires expect<t_icon_path, path>
        inline constexpr auto icon(t_icon_path&& icon) -> appinfo& {
            this->m_iconfile = std::forward<t_icon_path>(icon);
            return *this;
        }

        public: inline constexpr auto operator=(const appinfo& other) noexcept -> appinfo& = default;
        public: inline constexpr auto get_appid() const noexcept -> const stablestr<>& { return m_appid; }
        public: inline constexpr auto get_cachedir() const noexcept -> const path& { return m_cachedir; }
        public: inline constexpr auto get_iconfile() const noexcept -> const path& { return m_iconfile; }
    };
}
