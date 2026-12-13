#pragma once
#include <ulix/pixmap.hpp>
#include <ulix/__inside_impl/texture_image_manager.hpp>

namespace ulx {
    class image final {
        u64 m_id;
        const pixmap* m_pm;

        public: inline constexpr image(const pixmap& pixmap) noexcept: m_pm(&pixmap), m_id(tim::id_idx++) {}
        public: inline constexpr auto update() const noexcept -> void { tim::pending_ids.push_back(m_id); }
        public: inline constexpr auto pm() const noexcept -> const pixmap& { return *m_pm; }
        public: inline constexpr auto id() const noexcept -> u64 { return m_id; }
        public: inline constexpr auto operator==(const image& other) const noexcept -> bool { return other.m_id == m_id; }
        public: inline constexpr ~image() noexcept { tim::pending_ids.push_back(m_id); }
    };
}

namespace std {
    template<> struct hash<ulx::image> {
        inline constexpr auto operator()(const ulx::image& img) const noexcept -> ulx::u64 {
            return ulx::make_hash(img.id());
        }
    };
}