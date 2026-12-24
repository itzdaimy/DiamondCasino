#include "games/slots.hpp"

#include <algorithm>

namespace casino::slots {

Stops spin(std::random_device& random)
{
    std::uniform_int_distribution<int> stop(0, static_cast<int>(reel.size()) - 1);
    return {stop(random), stop(random), stop(random)};
}

int cherries(const Stops& stops)
{
    return static_cast<int>(std::ranges::count(stops, cherry, [](int stop) { return reel[stop]; }));
}

int multiplier(const Stops& stops)
{
    const auto first = reel[stops[0]];
    if (reel[stops[1]] != first || reel[stops[2]] != first)
        return cherries(stops) == 2 ? 1 : 0;
    switch (first) {
    case diamond: return 100;
    case seven: return 75;
    case bell: return 20;
    case cherry: return 10;
    default: return 6;
    }
}

bool jackpot(const Stops& stops)
{
    return std::ranges::all_of(stops, [](int stop) { return reel[stop] == diamond; });
}

}
