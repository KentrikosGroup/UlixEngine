#pragma once
#include <ulix/types.hpp>

namespace ulx {
    enum anchor {
        tlanc = enumn(0),
        tranc = enumn(1),
        blanc = enumn(2),
        branc = enumn(3),
        tanc = tlanc | tranc,
        banc = blanc | branc,
        allanc = tanc | banc
    };
}