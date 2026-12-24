#pragma once

#include "games/mines.hpp"
#include "screens/bet_panel.hpp"
#include "screens/table.hpp"

#include <optional>
#include <random>

namespace casino {

class MinesTable : public Table {
public:
    explicit MinesTable(Settings& settings);

    bool press(Button button, const Bank& bank, std::uint64_t now) override;
    void update(Bank& bank, std::uint64_t now) override;
    void leave(Bank& bank) override;
    void drop() override;
    bool playing() const override { return round && !settled; }
    void draw(Canvas& canvas, const Bank& bank, std::uint64_t now) const override;

    void start(const Mines& next);
    const std::optional<Mines>& current() const { return round; }

private:
    void play(Button button, std::uint64_t now);
    void settle(Bank& bank);
    void draw_tile(Canvas& canvas, int tile, std::uint64_t now) const;
    void draw_result(Canvas& canvas) const;

    Settings& settings;
    BetPanel panel;
    std::random_device random;
    std::optional<Mines> round;
    std::size_t pick = 1;
    int cursor = 12;
    int turned = -1;
    std::uint64_t turned_at = 0;
    std::uint64_t shown_at = 0;
    std::uint64_t ready_at = 0;
    bool on_button = false;
    bool settled = false;
};

}
