#include "game/stats.hpp"

#include <charconv>

namespace casino {

Stats Stats::from(std::string_view text)
{
    Stats stats;
    int version = 0;
    const char* at = text.data();
    const char* end = at + text.size();
    const auto read = [&](auto& value) {
        const auto [next, error] = std::from_chars(at, end, value);
        at = next == end ? end : next + 1;
        return error == std::errc{};
    };
    if (!read(version) || version != 1 || !read(stats.bet) || !read(stats.net) || !read(stats.best_win) || !read(stats.best_crash))
        return {};
    read(stats.jackpot);
    return stats;
}

std::string Stats::text() const
{
    return "1 " + std::to_string(bet) + " " + std::to_string(net) + " " + std::to_string(best_win) + " " + std::to_string(best_crash) +
           " " + std::to_string(jackpot);
}

}
