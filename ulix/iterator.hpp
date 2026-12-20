#pragma once

namespace ulx {
    template<typename t_iter>
    class iterator {
        t_iter m_start, m_end;

        public: using iter = t_iter;
        public: inline constexpr iterator(t_iter start, t_iter end) noexcept: m_start(start), m_end(end) {}
            
        public: inline constexpr auto begin() const noexcept -> t_iter { return m_start; }
        public: inline constexpr auto end() const noexcept -> t_iter { return m_end; }
    };
}