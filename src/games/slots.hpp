#pragma once

#include <array>
#include <cstdint>
#include <random>

namespace casino {

enum class Symbol : std::uint8_t { diamond, seven, bell, cherry, spade };

namespace slots {

using enum Symbol;

inline constexpr std::array<Symbol, 20> reel = {diamond, spade, cherry, bell, spade, cherry, seven, spade, bell, cherry,
                                                spade, cherry, bell, spade, seven, cherry, spade, bell, cherry, spade};

using Stops = std::array<int, 3>;

Stops spin(std::random_device& random);
int cherries(const Stops& stops);
int multiplier(const Stops& stops);
bool jackpot(const Stops& stops);

constexpr std::int64_t jackpot_share(std::int64_t bet)
{
    return bet / 100;
}

}

}
