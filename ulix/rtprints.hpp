#pragma once
#include <iostream>
#include <sstream>
#include <ulix/stablestr.hpp>
#include <ulix/types.hpp>

namespace ulx {
    template<typename... t_args>
    inline static constexpr auto rtprintarg(u64 idx, const t_args&... args) noexcept -> void {
        u64 i = 0;
        ([&](const auto& arg) {
            if (i == idx) {
                std::cout << arg;
            } i++;
        }(args), ...);
    }
    
    template<typename... t_args>
    inline static constexpr auto rtprint(strvw fmt, const t_args&... args) noexcept -> void {
        u64 argi = 0;
        
        for (u64 i = 0; i < fmt.length(); i++) {
            if (fmt[i] == '{' && fmt[i+1] == '}') {
                rtprintarg(argi++, args...);
                i += 2;
                continue;
            }
            std::cout << fmt[i];
        }
    }

    template<typename... t_args, u64 c_size = 64>
    inline static constexpr auto rtfmtarg(stablestream<c_size>& ss, u64 idx, const t_args&... args) noexcept -> void {
        u64 i = 0;
        ([&](const auto& arg) {
            if (i == idx) {
                ss << arg;
            } i++;
        }(args), ...);
    }

    template<typename... t_args, u64 c_size = 64>
    inline static constexpr auto rtformat(strvw fmt, const t_args&... args) noexcept -> stablestr<c_size> {
        u64 argi = 0;

        stablestream<c_size> ss;
        for (u64 i = 0; i < fmt.length(); i++) {
            if (fmt[i] == '{' && fmt[i+1] == '}') {
                rtfmtarg(ss, argi++, args...);
                i += 2;
                continue;
            }
            ss << fmt[i];
        }

        return ss.str().copy();
    }

    template<typename... t_args>
    inline static constexpr auto rtfmtargs(std::ostringstream& ss, u64 idx, const t_args&... args) noexcept -> void {
        u64 i = 0;
        ([&](const auto& arg) {
            if (i == idx) {
                ss << arg;
            } i++;
        }(args), ...);
    }

    template<typename... t_args>
    inline static constexpr auto rtformats(strvw fmt, const t_args&... args) noexcept -> str {
        u64 argi = 0;

        std::ostringstream ss;
        for (u64 i = 0; i < fmt.length(); i++) {
            if (fmt[i] == '{' && fmt[i+1] == '}') {
                rtfmtargs(ss, argi++, args...);
                i += 2;
                continue;
            }
            ss << fmt[i];
        }

        return ss.str();
    }

    template<typename... t_args>
    inline static constexpr auto rtprintln(strvw fmt, const t_args&... args) noexcept -> void {
        rtprint(fmt, args...);
        std::cout << std::endl;
    }
}