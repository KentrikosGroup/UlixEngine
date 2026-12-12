#pragma once

namespace ulx {
    class element;
    class usable {
        public: virtual inline constexpr auto usefor(element&) -> void = 0;
    };
}