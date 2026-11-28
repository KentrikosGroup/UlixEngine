#pragma once
#include <tuple>

namespace ulx {
    template<typename... Ts>
    struct pack final {
        std::tuple<Ts...> data;
    
        inline constexpr pack() noexcept = default;
        inline constexpr pack(Ts... args) noexcept: data(std::move(args)...) {}

        template<std::size_t I> inline constexpr auto get() noexcept -> decltype(auto) { return std::get<I>(data); }
        template<std::size_t I> inline constexpr auto get() const noexcept -> decltype(auto) { return std::get<I>(data); }
        inline constexpr auto operator==(const pack& other) const noexcept -> bool { return data == other.data; }
    };
}