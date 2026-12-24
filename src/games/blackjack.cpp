#include "games/blackjack.hpp"

#include <algorithm>
#include <utility>

namespace casino {

int total(std::span<const Card> cards)
{
    int sum = 0;
    bool ace = false;
    for (const auto& card : cards) {
        sum += std::min(card.rank, 10);
        ace |= card.rank == 1;
    }
    return ace && sum <= 11 ? sum + 10 : sum;
}

Blackjack::Blackjack(std::int64_t bet, std::vector<Card> cards) : bet(bet), shoe(std::move(cards))
{
    for (int i = 0; i < 2; ++i) {
        deal_to(player);
        deal_to(dealer);
    }
    const bool you = total(player) == 21;
    const bool house = total(dealer) == 21;
    if (you && house)
        result = Outcome::push;
    else if (you)
        result = Outcome::natural;
    else if (house)
        result = Outcome::lose;
}

void Blackjack::deal_to(std::vector<Card>& hand)
{
    hand.push_back(shoe.back());
    shoe.pop_back();
}

void Blackjack::hit()
{
    if (over())
        return;
    deal_to(player);
    if (total(player) > 21)
        result = Outcome::bust;
    else if (total(player) == 21)
        stand();
}

void Blackjack::stand()
{
    if (over())
        return;
    while (total(dealer) < 17)
        deal_to(dealer);
    const int you = total(player);
    const int house = total(dealer);
    if (house > 21 || you > house)
        result = Outcome::win;
    else
        result = you == house ? Outcome::push : Outcome::lose;
}

void Blackjack::double_down()
{
    if (!can_double())
        return;
    bet *= 2;
    hit();
    stand();
}

std::int64_t Blackjack::payout() const
{
    switch (result) {
    case Outcome::natural: return bet * 5 / 2;
    case Outcome::win: return bet * 2;
    case Outcome::push: return bet;
    default: return 0;
    }
}

}
