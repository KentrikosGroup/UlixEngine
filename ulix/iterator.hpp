#pragma once
#include <ulix/rtprints.hpp>
#include <ulix/callback.hpp>
#include <ulix/requires.hpp>

namespace ulx {
    template<typename t_messenger>
    class iterator final {
        t_messenger m_messenger;
        std::atomic<bool> inited = false;

        public: using itertype = decltype(t_messenger::iterable);
        public: template<typename t_msger = t_messenger>
        inline constexpr iterator(t_msger&& messenger = {}) noexcept: 
            m_messenger(std::forward<t_msger>(messenger)) {}
        public: inline constexpr operator bool() noexcept { 
            if (!inited) { inited = true; return m_messenger.check(); }
            m_messenger.next();
            return m_messenger.check();
        }
        public: inline constexpr auto get() noexcept -> itertype { return m_messenger.iterable; }
    };

    class ranger final {
        private: u64 m_start, m_end, m_step;
        
        public: struct iter_msger {
            private: u64 m_end, m_step;

            public: u64 iterable;
            public: inline constexpr iter_msger(u64 start, u64 end, u64 step) noexcept: 
                iterable(start), m_end(end), m_step(step) { }
                
            public: inline constexpr auto check() noexcept -> bool { return iterable < m_end; }
            public: inline constexpr auto next() noexcept -> void { iterable += m_step; }
        };

        public: inline constexpr ranger(u64 start, u64 end, u64 step) noexcept: m_start(start), m_end(end), m_step(step) { }
        public: inline constexpr ranger(u64 end, u64 step = 1) noexcept: m_start(0), m_end(end), m_step(step) { }
        
        public: inline constexpr auto iter() noexcept -> iterator<iter_msger> {
            return {{ m_start, m_end, m_step }};
        }
    };

    inline constexpr void test_iterator() noexcept {
        ranger rg(10);
        auto it = rg.iter();
        while (it) {
            rtprintln("current: {}", it.get());
        }

        for (auto it = rg.iter(); it;) {
            rtprintln("current: {}", it.get());
        }
    }
}