#pragma once

#include "games/blackjack.hpp"
#include "screens/bet_panel.hpp"
#include "screens/table.hpp"

#include <optional>
#include <vector>

namespace casino {

class BlackjackTable : public Table {
public:
    explicit BlackjackTable(Settings& settings) : panel(settings, L"bet_blackjack") {}

    bool press(Button button, const Bank& bank, std::uint64_t now) override;
    void update(Bank& bank, std::uint64_t now) override;
    void leave(Bank& bank) override;
    void drop() override;
    bool playing() const override { return hand && !settled; }
    void draw(Canvas& canvas, const Bank& bank, std::uint64_t now) const override;

    void start(Blackjack dealt, std::uint64_t now);
    void split(std::uint64_t now);
    const std::optional<Blackjack>& current() const { return hand; }

private:
    enum class Action : std::uint8_t { hit, stand, double_down, split };
    using Times = std::vector<std::uint64_t>;

    struct Row {
        float x, width, size;
    };

    void choose(const Bank& bank, std::uint64_t now);
    void follow(std::uint64_t now);
    void settle(Bank& bank);
    bool allowed(Action choice, const Bank& bank) const;
    Row row_of(std::size_t place, std::uint64_t now) const;
    std::vector<Card> draw_cards(Canvas& canvas, const std::vector<Card>& cards, const Times& times, const Row& row,
                                 float y, bool dealer, std::uint64_t now) const;
    void draw_yours(Canvas& canvas, std::uint64_t now) const;
    void draw_actions(Canvas& canvas, const Bank& bank, std::uint64_t now) const;
    void draw_result(Canvas& canvas) const;

    BetPanel panel;
    std::optional<Blackjack> hand;
    Action action = Action::hit;
    std::vector<Times> your_times;
    Times dealer_times;
    std::uint64_t split_at = 0;
    std::uint64_t reveal_at = 0;
    std::uint64_t result_at = 0;
    std::uint64_t ready_at = 0;
    bool settled = false;
};

}
