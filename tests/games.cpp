#include "fake_bank.hpp"
#include "screens/casino.hpp"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <random>

using namespace casino;
using Outcome = Blackjack::Outcome;

namespace {

Settings no_file{std::filesystem::path()};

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
    expect(deal({1, 9, 13, 7}).yours()[0].outcome == Outcome::natural && deal({1, 9, 13, 7}).payout() == 1250, "a natural pays 3 to 2");
    expect(deal({1, 1, 13, 13}).payout() == 500, "two naturals push");
    expect(deal({10, 1, 9, 12}).yours()[0].outcome == Outcome::lose, "the dealer checks for blackjack");

    auto hand = deal({10, 6, 10, 10, 9});
    hand.stand();
    expect(hand.payout() == 1000 && total(hand.dealers()) == 25, "the dealer busts");

    hand = deal({10, 1, 8, 6});
    hand.stand();
    expect(hand.dealers().size() == 2 && hand.payout() == 1000, "the dealer stands on soft 17");

    hand = deal({10, 10, 6, 8, 10});
    hand.hit();
    expect(hand.yours()[0].outcome == Outcome::bust && hand.dealers().size() == 2 && !hand.payout(), "a bust loses at once");

    hand = deal({5, 10, 6, 8, 10});
    hand.double_down();
    expect(hand.stake() == 1000 && hand.payout() == 2000, "a double pays double");

    hand = deal({10, 10, 8, 8});
    hand.stand();
    expect(hand.yours()[0].outcome == Outcome::push && hand.payout() == 500, "a push returns the bet");

    hand = deal({5, 10, 6, 7, 2, 1});
    hand.hit();
    expect(!hand.can_double(), "no double after a hit");
    expect(total(std::vector<Card>{{1, Suit::heart}, {1, Suit::club}, {9, Suit::spade}}) == 21, "aces count once as 11");
    expect(shuffled_cards(6).size() == 312, "six decks");
}

void splitting()
{
    auto hand = deal({8, 10, 8, 7, 3, 10, 10, 5, 6});
    expect(hand.can_split(), "a pair can be split");
    hand.split();
    expect(hand.yours().size() == 2 && !hand.can_split() && hand.stake() == 1000, "a split makes two hands with two bets");
    hand.double_down();
    expect(hand.active() == 1 && hand.yours()[0].bet == 1000 && hand.extra_bet() == 500, "a double after a split counts for one hand");
    hand.hit();
    expect(hand.over() && hand.stake() == 1500 && hand.yours()[1].outcome == Outcome::bust, "both hands are played in turn");
    expect(hand.yours()[0].outcome == Outcome::win && hand.payout() == 2000, "the hands are paid apart");

    hand = deal({1, 10, 1, 8, 13, 5});
    hand.split();
    expect(hand.over() && hand.yours()[0].outcome == Outcome::win && hand.payout() == 1000, "split aces get one card and 21 pays 1 to 1");

    hand = deal({10, 10, 13, 7, 6, 6, 10, 10});
    expect(hand.can_split(), "a ten and a king can be split");
    hand.split();
    hand.hit();
    hand.hit();
    expect(hand.over() && hand.dealers().size() == 2 && !hand.payout(), "the dealer doesn't play after two busts");
    expect(!deal({9, 10, 8, 7}).can_split(), "different cards can't be split");
}

void split_bet()
{
    FakeBank fake;
    Bank bank{vise::Host(&fake.api)};
    bank.update(0);
    BlackjackTable table(no_file);
    table.start(deal({8, 10, 8, 7, 3, 10}), 1000);
    fake.now = 5000;
    for (auto button : {Button::right, Button::right, Button::right, Button::select})
        table.press(button, bank, fake.now);
    table.update(bank, fake.now);
    expect(table.current()->yours().size() == 2 && fake.balance == 47'750, "a split takes the second bet");
    table.leave(bank);
    bank.update(fake.now += 1000);
    expect(!table.playing() && fake.balance == 47'750 + table.current()->payout(), "both hands stand when the phone is put away");

    fake.balance = fake.visible = 300;
    bank.update(fake.now += 2000);
    table.start(deal({8, 10, 8, 7}), fake.now);
    fake.now += 5000;
    for (auto button : {Button::right, Button::right, Button::right, Button::select})
        table.press(button, bank, fake.now);
    expect(table.current()->over() && fake.balance == 300, "no split without the money for it");
}

void mine_odds()
{
    for (int mines : {1, 3, 5, 10}) {
        double chance = 1;
        for (int opened = 1; opened <= Mines::tiles - mines; ++opened) {
            chance *= static_cast<double>(Mines::tiles - mines - opened + 1) / (Mines::tiles - opened + 1);
            const double returned = chance * static_cast<double>(Mines::multiplier_for(mines, opened)) / 100;
            expect(returned < 0.9701 && returned > 0.96, "mines returns 97% wherever you stop");
        }
    }
    std::random_device random;
    std::array<int, Mines::tiles> seen{};
    for (int i = 0; i < 100'000; ++i) {
        const auto field = Mines::scatter(5, random);
        expect(field.count() == 5, "every mine gets its own tile");
        for (int tile = 0; tile < Mines::tiles; ++tile)
            seen[tile] += field[tile];
    }
    expect(std::ranges::all_of(seen, [](int count) { return std::abs(count - 20'000) < 800; }), "every tile is as likely");

    const Mines::Field corner(0b111);
    Mines round(500, corner);
    expect(!round.can_cash_out() && round.multiplier() == 100, "nothing to cash out yet");
    round.open(10);
    round.open(10);
    round.open(11);
    expect(round.multiplier() == 125 && round.next_multiplier() == 144 && round.worth() == 625, "the multiplier climbs per tile");
    round.open(2);
    round.cash_out();
    expect(round.lost() && round.over() && !round.payout(), "a mine loses the bet");
    Mines sweep(100, corner);
    for (int tile = 24; tile > 2; --tile)
        sweep.open(tile);
    expect(sweep.over() && !sweep.lost() && sweep.payout() == 223'100, "the last safe tile cashes out by itself");
}

void stats()
{
    const Stats some{125'000, -4'500, 50'000, 1234, 90};
    expect(Stats::from(some.text()) == some, "stats survive a save");
    expect(Stats::from("") == Stats{} && Stats::from("2 1 1 1 1") == Stats{} && Stats::from("1 5 oops") == Stats{},
           "unknown stats start at zero");
    expect(Stats::from("1 5 4 3 2") == Stats{5, 4, 3, 2, 0}, "stats without a jackpot still load");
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

void jackpot()
{
    FakeBank fake;
    Bank bank{vise::Host(&fake.api)};
    SlotsTable table(no_file);
    bank.stats().jackpot = 7'300;
    table.start(500, {1, 1, 1}, 0);
    table.leave(bank);
    expect(table.payout() == 3000 && bank.stats().jackpot == 7'300, "other wins leave the jackpot alone");
    table.start(500, {0, 0, 0}, 0);
    table.leave(bank);
    expect(table.payout() == 57'300 && !bank.stats().jackpot, "three diamonds win the jackpot once");
    table.start(500, {0, 0, 0}, 0);
    table.leave(bank);
    expect(table.payout() == 50'000, "the next one starts empty");
    expect(bank.stats().net == 110'300 && slots::jackpot_share(100) == 1, "the jackpot counts as a win");

    bank.update(0);
    bank.stats().jackpot = 0;
    std::int64_t bets = 0;
    for (std::uint64_t now = 10'000; now < 100'000; now += 16) {
        fake.now = now;
        bank.update(now);
        const bool was = table.playing();
        table.press(Button::select, bank, now);
        table.update(bank, now);
        bets += table.playing() && !was ? table.stake() : 0;
        if (was && !table.playing() && !bank.stats().jackpot)
            bets = 0;
    }
    expect(bets > 0 && bank.stats().jackpot == bets / 100, "every spin adds 1% to the jackpot");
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
    Game table(no_file);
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
            if ((button != Button::up && button != Button::right) || table.playing())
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
    expect(bank.stats().net == expected - 5'000'000 && bank.stats().bet >= rounds * 500, "the stats match the bank");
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
    splitting();
    split_bet();
    mine_odds();
    stats();
    slot_odds();
    jackpot();
    crash_odds();
    money<BlackjackTable>("blackjack", [](const auto& table) { return table.current()->payout() - table.current()->stake(); });
    money<SlotsTable>("slots", [](const auto& table) { return table.payout() - table.stake(); });
    money<CrashTable>("crash", [](const auto& table) { return table.current()->payout() - table.current()->stake(); });
    money<MinesTable>("mines", [](const auto& table) { return table.current()->payout() - table.current()->stake(); });
    std::puts("games: ok");
}
