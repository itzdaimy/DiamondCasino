#pragma once

#include "games/blackjack.hpp"
#include "screens/bet_panel.hpp"
#include "screens/table.hpp"

#include <optional>
#include <vector>

namespace casino {

class BlackjackTable : public Table {
public:
    bool press(Button button, const Bank& bank, std::uint64_t now) override;
    void update(Bank& bank, std::uint64_t now) override;
    void leave(Bank& bank) override;
    void drop() override;
    bool playing() const override { return hand && !settled; }
    void draw(Canvas& canvas, const Bank& bank, std::uint64_t now) const override;

    void start(Blackjack dealt, std::uint64_t now);
    const std::optional<Blackjack>& current() const { return hand; }

private:
    enum class Action : std::uint8_t { hit, stand, double_down };

    void choose(const Bank& bank, std::uint64_t now);
    void follow(std::uint64_t now);
    void settle(Bank& bank);
    bool can_double(const Bank& bank) const;
    void draw_hand(Canvas& canvas, const std::vector<Card>& cards, const std::vector<std::uint64_t>& times, float y,
                   bool dealer, std::uint64_t now) const;
    void draw_result(Canvas& canvas) const;

    BetPanel panel;
    std::optional<Blackjack> hand;
    Action action = Action::hit;
    std::vector<std::uint64_t> your_times;
    std::vector<std::uint64_t> dealer_times;
    std::uint64_t reveal_at = 0;
    std::uint64_t result_at = 0;
    std::uint64_t ready_at = 0;
    bool settled = false;
};

}
