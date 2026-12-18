#pragma once
#include <iostream>
#include <sstream>
#include <ulix/stackstr.hpp>
#include <ulix/types.hpp>

namespace ulx {
    template<typename... t_args>
    inline static constexpr auto printarg(u64 idx, const t_args&... args) noexcept -> void {
        u64 i = 0;
        ([&](const auto& arg) {
            if (i == idx) {
                std::cout << arg;
            } i++;
        }(args), ...);
    }
    
    template<typename... t_args>
    inline static constexpr auto print(strvw fmt, const t_args&... args) noexcept -> void {
        u64 argi = 0;
        
        for (u64 i = 0; i < fmt.length(); i++) {
            if (fmt[i] == '{' && fmt[i+1] == '}') {
                printarg(argi++, args...);
                i += 2;
                continue;
            }
            std::cout << fmt[i];
        }
    }

    template<typename... t_args, u64 c_size = 64>
    inline static constexpr auto formatarg(stackstream<c_size>& ss, u64 idx, const t_args&... args) noexcept -> void {
        u64 i = 0;
        ([&](const auto& arg) {
            if (i == idx) {
                ss << arg;
            } i++;
        }(args), ...);
    }

    template<typename... t_args, u64 c_size = 64>
    inline static constexpr auto format(strvw fmt, const t_args&... args) noexcept -> stackstr<c_size> {
        u64 argi = 0;

        stackstream<c_size> ss;
        for (u64 i = 0; i < fmt.length(); i++) {
            if (fmt[i] == '{' && fmt[i+1] == '}') {
                formatarg(ss, argi++, args...);
                i += 2;
                continue;
            }
            ss << fmt[i];
        }

        return ss.str().copy();
    }

    template<typename... t_args>
    inline static constexpr auto formatargs(std::ostringstream& ss, u64 idx, const t_args&... args) noexcept -> void {
        u64 i = 0;
        ([&](const auto& arg) {
            if (i == idx) {
                ss << arg;
            } i++;
        }(args), ...);
    }

    template<typename... t_args>
    inline static constexpr auto formats(strvw fmt, const t_args&... args) noexcept -> str {
        u64 argi = 0;

        std::ostringstream ss;
        for (u64 i = 0; i < fmt.length(); i++) {
            if (fmt[i] == '{' && fmt[i+1] == '}') {
                formatargs(ss, argi++, args...);
                i += 2;
                continue;
            }
            ss << fmt[i];
        }

        return ss.str();
    }

    template<typename... t_args>
    inline static constexpr auto println(strvw fmt, const t_args&... args) noexcept -> void {
        print(fmt, args...);
        std::cout << std::endl;
    }
}