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

    struct Hand {
        std::vector<Card> cards;
        std::int64_t bet;
        Outcome outcome = Outcome::playing;
        bool done = false;

        std::int64_t payout() const;
    };

    Blackjack(std::int64_t bet, std::vector<Card> cards);

    void hit();
    void stand();
    void double_down();
    void split();

    bool over() const { return turn == hands.size(); }
    bool can_double() const { return !over() && hands[turn].cards.size() == 2; }
    bool can_split() const;
    std::size_t active() const { return turn; }
    std::int64_t extra_bet() const { return hands[turn].bet; }
    std::int64_t stake() const;
    std::int64_t payout() const;
    const std::vector<Hand>& yours() const { return hands; }
    const std::vector<Card>& dealers() const { return dealer; }

private:
    void deal_to(std::vector<Card>& cards);
    void check(Hand& hand);
    void next();
    void finish();

    std::vector<Card> shoe;
    std::vector<Hand> hands;
    std::vector<Card> dealer;
    std::size_t turn = 0;
};

}
