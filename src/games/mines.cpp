#include "games/mines.hpp"

#include <algorithm>
#include <array>
#include <numeric>

namespace casino {

namespace {

std::int64_t ways(int from, int picked)
{
    std::int64_t result = 1;
    for (int i = 1; i <= picked; ++i)
        result = result * (from - picked + i) / i;
    return result;
}

}

Mines::Field Mines::scatter(int mines, std::random_device& random)
{
    std::array<int, tiles> places;
    std::iota(places.begin(), places.end(), 0);
    std::ranges::shuffle(places, random);
    Field field;
    for (int i = 0; i < mines; ++i)
        field.set(places[i]);
    return field;
}

std::int64_t Mines::multiplier_for(int mines, int opened)
{
    if (opened == 0)
        return 100;
    return 97 * ways(tiles, opened) / ways(tiles - mines, opened);
}

void Mines::open(int tile)
{
    if (over() || opened[tile])
        return;
    if (mines[tile]) {
        hit = tile;
        return;
    }
    opened.set(tile);
    if (found() == tiles - count() || multiplier() >= limit)
        cash_out();
}

void Mines::cash_out()
{
    if (!over())
        cashed = true;
}

}
