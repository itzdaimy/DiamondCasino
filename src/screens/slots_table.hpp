#pragma once

#include "games/slots.hpp"
#include "screens/bet_panel.hpp"
#include "screens/table.hpp"

#include <array>

namespace casino {

class SlotsTable : public Table {
public:
    bool press(Button button, const Bank& bank, std::uint64_t now) override;
    void update(Bank& bank, std::uint64_t now) override;
    void leave(Bank& bank) override;
    void drop() override;
    bool playing() const override { return spinning; }
    void draw(Canvas& canvas, const Bank& bank, std::uint64_t now) const override;

    void start(std::int64_t bet, const slots::Stops& result, std::uint64_t now);
    std::int64_t stake() const { return bet; }
    std::int64_t payout() const { return bet * slots::multiplier(stops); }

private:
    void settle(Bank& bank);
    float position(std::size_t reel, std::uint64_t now) const;
    void draw_result(Canvas& canvas) const;

    BetPanel panel;
    std::random_device random;
    slots::Stops stops{2, 0, 6};
    std::array<int, 3> travel{};
    std::int64_t bet = 0;
    std::uint64_t started = 0;
    std::uint64_t ready_at = 0;
    bool spinning = false;
};

}
