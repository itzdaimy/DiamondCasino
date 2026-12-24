#pragma once

#include "game/ui.hpp"
#include "phone/controller.hpp"
#include "phone/handset.hpp"
#include "screens/casino.hpp"

#include <cstdint>
#include <optional>
#include <string>
#include <string_view>

namespace casino {

class App {
public:
    App(vise::Host host, const char* version, const char* game_build);
    void tick(std::uint64_t now);

private:
    enum class State : std::uint8_t { closed, open, closing };

    void prepare(const Ui& ui, std::uint64_t now);
    void watch_phone(const Ui& ui);
    void watch_save(const Ui& ui);
    void keep_stats(const Ui& ui, std::uint64_t now);
    void run(const Ui& ui, std::uint64_t now);
    void close(const Ui* ui, std::string_view why, std::uint64_t now);
    bool finish_closing(std::uint64_t now);
    void log(std::string_view message, vise_log_level_t level = VISE_LOG_INFO) const;

    vise::Host host;
    Game game;
    Handset handset;
    Controller controller;
    Buttons buttons;
    Bank bank;
    Settings settings{Settings::place()};
    Updates updates;
    Casino casino{updates, settings};
    State state = State::closed;
    std::optional<Texture> icon;
    std::optional<Texture> sheet;
    const vise_gameui_atlas* font = nullptr;
    std::string font_problem;
    std::uint32_t app = 0;
    std::uint64_t next_try = 0;
    std::uint64_t next_font_try = 0;
    std::uint64_t closed_at = 0;
    std::optional<std::uint64_t> save;
    Stats kept;
    std::uint64_t next_keep = 0;
    bool stats_refused = false;
    std::optional<bool> dotted;
    bool phone_was_open = false;
    bool was_focused = false;
    bool shown = false;
    bool used = false;
    bool holding = false;
};

}
