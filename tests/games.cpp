#include "fake_bank.hpp"
#include "screens/casino.hpp"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <random>

using namespace casino;
using Outcome = Blackjack::Outcome;

namespace {

void expect(bool good, const char* what)
{
    if (good)
        return;
    std::printf("failed: %s\n", what);
    std::exit(1);
}

Blackjack deal(std::vector<int> ranks)
{
    std::vector<Card> cards;
    std::ranges::transform(ranks, std::back_inserter(cards), [](int rank) { return Card{rank, Suit::spade}; });
    std::ranges::reverse(cards);
    return Blackjack(500, cards);
}

void rules()
{
    expect(deal({1, 9, 13, 7}).outcome() == Outcome::natural && deal({1, 9, 13, 7}).payout() == 1250, "a natural pays 3 to 2");
    expect(deal({1, 1, 13, 13}).payout() == 500, "two naturals push");
    expect(deal({10, 1, 9, 12}).outcome() == Outcome::lose, "the dealer checks for blackjack");

    auto hand = deal({10, 6, 10, 10, 9});
    hand.stand();
    expect(hand.payout() == 1000 && total(hand.dealers()) == 25, "the dealer busts");

    hand = deal({10, 1, 8, 6});
    hand.stand();
    expect(hand.dealers().size() == 2 && hand.payout() == 1000, "the dealer stands on soft 17");

    hand = deal({10, 10, 6, 8, 10});
    hand.hit();
    expect(hand.outcome() == Outcome::bust && hand.dealers().size() == 2 && !hand.payout(), "a bust loses at once");

    hand = deal({5, 10, 6, 8, 10});
    hand.double_down();
    expect(hand.stake() == 1000 && hand.payout() == 2000, "a double pays double");

    hand = deal({10, 10, 8, 8});
    hand.stand();
    expect(hand.outcome() == Outcome::push && hand.payout() == 500, "a push returns the bet");

    hand = deal({5, 10, 6, 7, 2, 1});
    hand.hit();
    expect(!hand.can_double(), "no double after a hit");
    expect(total(std::vector<Card>{{1, Suit::heart}, {1, Suit::club}, {9, Suit::spade}}) == 21, "aces count once as 11");
    expect(shuffled_cards(6).size() == 312, "six decks");
}

void slot_odds()
{
    int returned = 0, paying = 0, winning = 0;
    for (int a = 0; a < 20; ++a)
        for (int b = 0; b < 20; ++b)
            for (int c = 0; c < 20; ++c) {
                const int times = slots::multiplier({a, b, c});
                returned += times;
                paying += times > 0;
                winning += times > 1;
            }
    std::printf("slots: returns %.2f%%, pays %.1f%%, profit %.1f%%\n", returned / 80.0, paying / 80.0, winning / 80.0);
    expect(returned == 7710 && paying == 2144 && winning == 632, "slot odds match the design");
}

void crash_odds()
{
    expect(Crash::point_for(1) == 100 && Crash::point_for(0.485) == 200 && Crash::point_for(1e-9) == Crash::limit, "crash points");
    for (std::int64_t out : {110, 200, 1000, 5000}) {
        std::int64_t returned = 0;
        for (int i = 1; i <= 1'000'000; ++i) {
            Crash round(100, Crash::point_for(i / 1e6));
            const auto seconds = std::log(static_cast<double>(out) / 100 + 0.001) / 0.2;
            round.advance(static_cast<std::uint64_t>(seconds * 1000) + 1);
            round.cash_out();
            returned += round.payout();
        }
        expect(std::abs(returned / 1e8 - 0.97) < 0.002, "crash returns 97% wherever you cash out");
    }
    Crash lucky(100, Crash::limit);
    lucky.advance(60'000);
    expect(lucky.over() && lucky.payout() == 100'000, "it cashes out by itself at 1,000x");
    Crash slow(100, 150);
    slow.advance(5000);
    slow.cash_out();
    expect(slow.over() && !slow.payout() && slow.multiplier() == 150, "too late pays nothing");
}

template <typename Game, typename Net>
void money(const char* name, Net net)
{
    FakeBank fake;
    fake.balance = fake.visible = 5'000'000;
    fake.fail_every = 7;
    Bank bank{vise::Host(&fake.api)};
    Game table;
    std::mt19937 random(7);
    std::int64_t expected = fake.balance;
    int rounds = 0, interrupted = 0;
    bool was = false;

    const auto count = [&] {
        if (was && !table.playing()) {
            expected += net(table);
            ++rounds;
        }
        was = table.playing();
    };
    const auto tick = [&] {
        fake.now += 16;
        bank.update(fake.now);
        table.update(bank, fake.now);
        count();
    };
    const auto quiet = [&] {
        for (int i = 0; i < 300; ++i)
            tick();
    };

    for (int i = 0; i < 600'000; ++i) {
        tick();
        if (random() % 40 == 0) {
            const auto button = static_cast<Button>(random() % 6);
            if (button != Button::up && (button != Button::right || table.playing()))
                table.press(button, bank, fake.now);
            count();
        }
        if (random() % 700 == 0) {
            interrupted += table.playing();
            table.leave(bank);
            count();
        }
    }
    table.leave(bank);
    count();
    quiet();
    expect(fake.balance == expected && bank.balance() == expected, "every bet and payout is booked exactly once");
    expect(rounds > 500 && interrupted > 50, "enough rounds were played");
    std::printf("%s: %d rounds, %d interrupted, net %lld\n", name, rounds, interrupted, static_cast<long long>(expected - 5'000'000));

    fake.fail_every = 0;
    fake.balance = 300;
    quiet();
    for (int i = 0; i < 400 && !table.playing(); ++i) {
        table.press(Button::select, bank, fake.now);
        tick();
        tick();
    }
    expect(table.playing() && fake.balance == 200, "the bet drops to what the bank covers");
    table.drop();
    bank.forget();
    quiet();
    expect(!table.playing() && fake.balance == 200, "a loaded save drops the round without paying");
}

}

int main()
{
    rules();
    slot_odds();
    crash_odds();
    money<BlackjackTable>("blackjack", [](const auto& table) { return table.current()->payout() - table.current()->stake(); });
    money<SlotsTable>("slots", [](const auto& table) { return table.payout() - table.stake(); });
    money<CrashTable>("crash", [](const auto& table) { return table.current()->payout() - table.current()->stake(); });
    std::puts("games: ok");
}
