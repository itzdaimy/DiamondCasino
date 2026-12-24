#pragma once

#include "games/cards.hpp"

#include <cstdint>
#include <span>
#include <vector>

namespace casino {

int total(std::span<const Card> cards);

class Blackjack {
public:
    enum class Outcome : std::uint8_t { playing, natural, win, push, lose, bust };

    Blackjack(std::int64_t bet, std::vector<Card> cards);

    void hit();
    void stand();
    void double_down();

    bool over() const { return result != Outcome::playing; }
    bool can_double() const { return !over() && player.size() == 2; }
    Outcome outcome() const { return result; }
    std::int64_t stake() const { return bet; }
    std::int64_t payout() const;
    const std::vector<Card>& yours() const { return player; }
    const std::vector<Card>& dealers() const { return dealer; }

private:
    void deal_to(std::vector<Card>& hand);

    std::int64_t bet;
    std::vector<Card> shoe;
    std::vector<Card> player;
    std::vector<Card> dealer;
    Outcome result = Outcome::playing;
};

}
