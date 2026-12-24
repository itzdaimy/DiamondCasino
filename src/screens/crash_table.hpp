#pragma once

#include "games/crash.hpp"
#include "screens/bet_panel.hpp"
#include "screens/table.hpp"

#include <deque>
#include <random>

namespace casino {

class CrashTable : public Table {
public:
    explicit CrashTable(Settings& settings) : panel(settings, L"bet_crash") {}

    bool press(Button button, const Bank& bank, std::uint64_t now) override;
    void update(Bank& bank, std::uint64_t now) override;
    void leave(Bank& bank) override;
    void drop() override;
    bool playing() const override { return round && !round->settled(); }
    void draw(Canvas& canvas, const Bank& bank, std::uint64_t now) const override;

    void start(const Crash& next, std::uint64_t now);
    const std::optional<Crash>& current() const { return round; }

private:
    bool climbing() const { return round && !round->over(); }
    void pay(Bank& bank);
    void draw_line(Canvas& canvas) const;
    void draw_result(Canvas& canvas) const;

    BetPanel panel;
    std::random_device random;
    std::optional<Crash> round;
    std::deque<std::int64_t> past;
    std::uint64_t last = 0;
    std::uint64_t ready_at = 0;
    bool paid = false;
};

}
