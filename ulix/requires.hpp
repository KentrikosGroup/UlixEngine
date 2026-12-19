#pragma once
#include <concepts>

namespace ulx {
    template<typename t_restricted, typename... t_expecteds> concept expect =
        (std::constructible_from<t_expecteds, t_restricted> && ...);

    template<typename t_restricted, typename t_self>
        concept exclude = (!std::same_as<std::remove_cvref_t<t_restricted>, t_self>);

    template<typename t_target, typename t_convertible>
    inline static constexpr auto conv(const t_convertible& x) -> t_target {
        if constexpr (std::same_as<std::remove_cvref_t<t_convertible>, t_target>) return x;
        return t_target(x);
    }
}
