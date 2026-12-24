#pragma once

#include <cstdint>

namespace casino {

struct Color {
    std::uint8_t r = 255, g = 255, b = 255, a = 255;
};

constexpr Color rgb(std::uint32_t value)
{
    return {static_cast<std::uint8_t>(value >> 16), static_cast<std::uint8_t>(value >> 8), static_cast<std::uint8_t>(value)};
}

namespace colors {

inline constexpr Color background = rgb(0x1b151c);
inline constexpr Color card = rgb(0x2d2731);
inline constexpr Color line = rgb(0x453d49);
inline constexpr Color text = rgb(0xece4e2);
inline constexpr Color muted = rgb(0xa0959c);
inline constexpr Color ice = rgb(0x8cc9d8);
inline constexpr Color win = rgb(0x6bb696);
inline constexpr Color loss = rgb(0xd5566f);
inline constexpr Color gold = rgb(0xd3b67f);
inline constexpr Color paper = rgb(0xeee6db);
inline constexpr Color card_back = rgb(0x3e6f7d);
inline constexpr Color black_suit = rgb(0x2a2327);
inline constexpr Color red_suit = rgb(0xc23f58);

}

}
