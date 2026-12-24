#pragma once

#include "game/natives.hpp"

#include <array>
#include <cstdint>
#include <optional>

namespace casino {

enum class Button : std::uint8_t { left, right, up, down, select, back };

using Held = std::array<bool, 6>;

class Buttons {
public:
    std::optional<Button> poll(const Held& down, std::uint64_t now);
    void reset() { *this = {}; }

private:
    Held held{};
    std::array<std::uint64_t, 6> quiet_until{};
    bool listening = false;
};

void block_phone_buttons(const Game& game);

}
