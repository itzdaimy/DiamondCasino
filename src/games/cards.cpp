#include "games/cards.hpp"

#include <algorithm>
#include <random>

namespace casino {

std::vector<Card> shuffled_cards(int decks)
{
    std::vector<Card> cards;
    for (int deck = 0; deck < decks; ++deck)
        for (auto suit : {Suit::spade, Suit::heart, Suit::club, Suit::diamond})
            for (int rank = 1; rank <= 13; ++rank)
                cards.push_back({rank, suit});
    std::random_device random;
    std::ranges::shuffle(cards, random);
    return cards;
}

}
