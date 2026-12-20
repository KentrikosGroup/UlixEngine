#pragma once
#include <cstddef>
#include <cstdint>
#include <expected>
#include <optional>
#include <set>
#include <string>
#include <unordered_set>
#include <utility>
#include <ulix/__required_libraries/skarupke/flat_hash_map.hpp>

namespace ulx {
    template<typename t_int>
    inline static consteval auto enumn(t_int v) {
        return t_int(1) << v;
    }

    // keyword type alias 
    using i8 = std::int8_t;
    using i16 = std::int16_t;
    using i32 = std::int32_t;
    using i64 = std::int64_t;
    using u8 = std::uint8_t;
    using u16 = std::uint16_t;
    using u32 = std::uint32_t;
    using u64 = std::uint64_t;
    using f32 = float;
    using f64 = double;
    using wchar = wchar_t;

    // standard type alias
    using str = std::string;
    template<typename t_any> using set = std::set<t_any>;
    template<typename t_any1, typename t_any2> using pair = std::pair<t_any1, t_any2>;
    template<typename t_any> using opt = std::optional<t_any>;
    template<typename t_any, typename t_errany> using exped = std::expected<t_any, t_errany>;
    template<typename t_errany> using unexped = std::unexpected<t_errany>;
    template<typename t_any> using uset = std::unordered_set<t_any>;
    using null = std::nullptr_t;

    // extension type alias
    template<typename t_keyany, typename t_valany> using hashmap = ska::flat_hash_map<t_keyany, t_valany>;
}
