#pragma once

#include <cstdint>
#include <string>
#include <string_view>

namespace casino {

struct Stats {
    std::int64_t bet = 0;
    std::int64_t net = 0;
    std::int64_t best_win = 0;
    std::int64_t best_crash = 0;
    std::int64_t jackpot = 0;

    static Stats from(std::string_view text);
    std::string text() const;
    bool operator==(const Stats&) const = default;
};

}
