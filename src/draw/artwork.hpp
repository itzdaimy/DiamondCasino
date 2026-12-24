#pragma once

#include <cstdint>
#include <vector>

namespace casino {

enum class Shape : std::uint8_t {
    block, disc, gem, spade, heart, club, diamond, left, right, reels, rise, bell, cherry, dot, card, tile, mine, bars
};

struct Region {
    int x, y, width, height;
};

struct Picture {
    int width = 0;
    int height = 0;
    std::vector<std::uint8_t> pixels;
};

inline constexpr int sheet_size = 512;

constexpr Region region(Shape shape)
{
    switch (shape) {
    case Shape::block: return {4, 4, 16, 16};
    case Shape::disc: return {28, 4, 40, 40};
    case Shape::left: return {76, 4, 40, 40};
    case Shape::right: return {124, 4, 40, 40};
    case Shape::gem: return {4, 56, 96, 96};
    case Shape::spade: return {108, 56, 96, 96};
    case Shape::heart: return {212, 56, 96, 96};
    case Shape::club: return {316, 56, 96, 96};
    case Shape::reels: return {108, 160, 96, 96};
    case Shape::rise: return {212, 160, 96, 96};
    case Shape::bell: return {316, 160, 96, 96};
    case Shape::cherry: return {4, 264, 96, 96};
    case Shape::dot: return {172, 4, 12, 12};
    case Shape::card: return {108, 264, 156, 220};
    case Shape::tile: return {272, 264, 100, 100};
    case Shape::mine: return {384, 264, 96, 96};
    case Shape::bars: return {272, 376, 96, 96};
    default: return {4, 160, 96, 96};
    }
}

Picture draw_sheet();
Picture draw_icon();

}
