#pragma once

#include "draw/canvas.hpp"
#include "game/natives.hpp"

#include <cstdint>
#include <optional>
#include <span>

namespace casino {

class Handset {
public:
    bool draw(const Game& game, std::span<const Sprite> sprites, std::uint64_t now);
    bool close(const Game& game, std::uint64_t now);
    bool visible() const { return screen && screen->attached; }

private:
    struct Screen {
        std::int32_t id = 0;
        vise::NativeHandle phone;
        std::int32_t original = 0;
        int draws = 0;
        bool attached = false;
        bool confirmed = false;
        bool returned = false;
        std::optional<std::uint32_t> frame;
        std::optional<std::uint64_t> free_since;
    };

    bool attach(const Game& game);
    bool paint(const Game& game, std::span<const Sprite> sprites);
    bool leave_screen(const Game& game);
    bool give_back(const Game& game, std::uint64_t now);

    std::optional<Screen> screen;
    std::optional<std::int32_t> game_screen;
    std::optional<std::uint64_t> opened_at;
    bool closing = false;
};

}
