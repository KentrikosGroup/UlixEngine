#pragma once

namespace ulx {
    inline static constexpr auto onceflag() -> bool {
        return false;
    }
    
    template<typename t_anycb>
    inline static constexpr auto callonce(bool& flag, const t_anycb& fn) -> decltype(auto) {
        if (!flag) {
            flag = true;
            return fn();
        }
    }
}