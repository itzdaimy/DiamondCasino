#include "games/blackjack.hpp"

#include <algorithm>
#include <utility>

namespace casino {

namespace {

int value(const Card& card)
{
    return std::min(card.rank, 10);
}

}

int total(std::span<const Card> cards)
{
    int sum = 0;
    bool ace = false;
    for (const auto& card : cards) {
        sum += value(card);
        ace |= card.rank == 1;
    }
    return ace && sum <= 11 ? sum + 10 : sum;
}

std::int64_t Blackjack::Hand::payout() const
{
    switch (outcome) {
    case Outcome::natural: return bet * 5 / 2;
    case Outcome::win: return bet * 2;
    case Outcome::push: return bet;
    default: return 0;
    }
}

Blackjack::Blackjack(std::int64_t bet, std::vector<Card> cards) : shoe(std::move(cards)), hands{{{}, bet}}
{
    auto& hand = hands.front();
    for (int i = 0; i < 2; ++i) {
        deal_to(hand.cards);
        deal_to(dealer);
    }
    const bool you = total(hand.cards) == 21;
    const bool house = total(dealer) == 21;
    if (!you && !house)
        return;
    hand.outcome = you && house ? Outcome::push : you ? Outcome::natural : Outcome::lose;
    hand.done = true;
    turn = 1;
}

void Blackjack::deal_to(std::vector<Card>& cards)
{
    cards.push_back(shoe.back());
    shoe.pop_back();
}

void Blackjack::check(Hand& hand)
{
    const int points = total(hand.cards);
    if (points > 21)
        hand.outcome = Outcome::bust;
    hand.done = hand.done || points >= 21;
}

void Blackjack::next()
{
    while (!over() && hands[turn].done)
        ++turn;
    if (over())
        finish();
}

void Blackjack::finish()
{
    if (std::ranges::all_of(hands, [](const Hand& hand) { return hand.outcome == Outcome::bust; }))
        return;
    while (total(dealer) < 17)
        deal_to(dealer);
    const int house = total(dealer);
    for (auto& hand : hands) {
        if (hand.outcome == Outcome::bust)
            continue;
        const int you = total(hand.cards);
        hand.outcome = house > 21 || you > house ? Outcome::win : you == house ? Outcome::push : Outcome::lose;
    }
}

void Blackjack::hit()
{
    if (over())
        return;
    deal_to(hands[turn].cards);
    check(hands[turn]);
    next();
}

void Blackjack::stand()
{
    if (over())
        return;
    hands[turn].done = true;
    next();
}

void Blackjack::double_down()
{
    if (!can_double())
        return;
    auto& hand = hands[turn];
    hand.bet *= 2;
    hand.done = true;
    hit();
}

bool Blackjack::can_split() const
{
    if (over() || hands.size() > 1)
        return false;
    const auto& cards = hands.front().cards;
    return cards.size() == 2 && value(cards[0]) == value(cards[1]);
}

void Blackjack::split()
{
    if (!can_split())
        return;
    const auto moved = hands.front().cards.back();
    hands.front().cards.pop_back();
    hands.push_back({{moved}, hands.front().bet});
    for (auto& hand : hands) {
        deal_to(hand.cards);
        hand.done = moved.rank == 1;
        check(hand);
    }
    next();
}

std::int64_t Blackjack::stake() const
{
    std::int64_t sum = 0;
    for (const auto& hand : hands)
        sum += hand.bet;
    return sum;
}

std::int64_t Blackjack::payout() const
{
    std::int64_t sum = 0;
    for (const auto& hand : hands)
        sum += hand.payout();
    return sum;
}

}
