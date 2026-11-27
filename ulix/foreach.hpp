#pragma once
#include <ulix/callback.hpp>
#include <ulix/requires.hpp>

namespace ulx {
    template<typename t_fortype>
    class foreach_trait {
        public: virtual constexpr auto foreach_init() noexcept -> void = 0;
        public: virtual constexpr auto foreach_isend() noexcept -> bool = 0;
        public: virtual constexpr auto foreach_next() noexcept -> t_fortype = 0;
    };

    template<typename t_fortype, typename t_foreach, typename t_callback>
        requires expect<t_callback, callback<bool(t_fortype)>>
    inline static auto foreach(t_foreach& object, t_callback callback) {
        object.foreach_init();
        while (!object.foreach_isend()) {
            bool dobreak = callback(object.foreach_next());
            if (dobreak) break;
        }
    }
}