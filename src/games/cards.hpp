#pragma once

#include <cstdint>
#include <vector>

namespace casino {

enum class Suit : std::uint8_t { spade, heart, club, diamond };

struct Card {
    int rank;
    Suit suit;
};

std::vector<Card> shuffled_cards(int decks);

}
