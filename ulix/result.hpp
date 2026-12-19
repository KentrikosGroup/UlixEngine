#pragma once
#include <ulix/requires.hpp>
#include <variant>

namespace ulx {
    class none {};
    template<typename t_sucany, typename t_falany = none> class result {
        std::variant<t_sucany, t_falany> storage;

        public: template<typename t_sucany_or_falany>
            requires expect<t_sucany_or_falany, t_sucany> ||
                     expect<t_sucany_or_falany, t_falany>
        inline constexpr result(t_sucany_or_falany&& x) noexcept: 
            storage(std::forward<t_sucany_or_falany>(x)) {}

        public: inline constexpr operator bool() const noexcept { 
            bool is_suc = false;
            std::visit([&](auto&& arg) constexpr noexcept {
                using t_current = std::decay_t<decltype(arg)>;
                if constexpr (std::same_as<t_current, t_sucany>)
                    is_suc = true;
            }, storage);

            return is_suc;
        }

        public: template<typename t_sucany_or_falany>
            requires expect<t_sucany_or_falany, t_sucany> ||
                     expect<t_sucany_or_falany, t_falany>
        inline constexpr auto get() noexcept { return std::get<t_sucany_or_falany>(storage); }
    };
}