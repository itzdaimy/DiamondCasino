#include "screens/blackjack_table.hpp"
#include "screens/parts.hpp"

#include <algorithm>
#include <array>
#include <cmath>
#include <string>

namespace casino {

using Outcome = Blackjack::Outcome;

namespace {

constexpr float card_width = 156;
constexpr float card_height = 220;
constexpr float dealer_top = 211;
constexpr float your_top = 548;
constexpr float half = 297;
constexpr std::uint64_t slide = 260;
constexpr std::uint64_t turn = 110;
constexpr std::array<std::string_view, 13> ranks = {"A", "2", "3", "4", "5", "6", "7", "8", "9", "10", "J", "Q", "K"};
constexpr std::array<std::string_view, 4> actions = {"Hit", "Stand", "Double", "Split"};

Shape symbol(Suit suit)
{
    switch (suit) {
    case Suit::spade: return Shape::spade;
    case Suit::heart: return Shape::heart;
    case Suit::club: return Shape::club;
    default: return Shape::diamond;
    }
}

void draw_face(Canvas& canvas, const Card& card, float x, float y, float size)
{
    const auto ink = card.suit == Suit::heart || card.suit == Suit::diamond ? colors::red_suit : colors::black_suit;
    canvas.shape(Shape::card, x, y, card_width * size, card_height * size, colors::paper);
    canvas.text(ranks[card.rank - 1], x + 18 * size, y + 42 * size, {.size = 52 * size, .bold = true, .color = ink});
    canvas.shape(symbol(card.suit), x + 78 * size, y + 144 * size, 60 * size, ink);
}

void draw_back(Canvas& canvas, float x, float y, float width)
{
    const float left = x + (card_width - width) / 2;
    canvas.shape(Shape::card, left, y, width, card_height, colors::paper);
    if (width > 40)
        canvas.shape(Shape::card, left + 10, y + 10, width - 20, card_height - 20, colors::card_back);
}

void draw_places(Canvas& canvas, float y)
{
    for (int i = 0; i < 2; ++i) {
        const float x = 36 + i * 176.f;
        canvas.shape(Shape::card, x, y, card_width, card_height, colors::line);
        canvas.shape(Shape::card, x + 4, y + 4, card_width - 8, card_height - 8, colors::background);
    }
}

void draw_total(Canvas& canvas, const std::vector<Card>& cards, float x, float y)
{
    if (!cards.empty())
        canvas.text(std::to_string(total(cards)), x, y, {.bold = true, .align = Align::right});
}

}

bool BlackjackTable::press(Button button, const Bank& bank, std::uint64_t now)
{
    if (button == Button::back && !playing() && !panel.waiting())
        return false;
    if (panel.waiting() || now < ready_at)
        return true;
    if (!playing()) {
        panel.press(button, bank, now);
        return true;
    }
    panel.clear_note();
    const auto spot = static_cast<int>(action);
    if (button == Button::left && spot > 0)
        action = static_cast<Action>(spot - 1);
    else if (button == Button::right && action != Action::split && allowed(static_cast<Action>(spot + 1), bank))
        action = static_cast<Action>(spot + 1);
    else if (button == Button::select)
        choose(bank, now);
    return true;
}

bool BlackjackTable::allowed(Action choice, const Bank& bank) const
{
    if (choice == Action::hit || choice == Action::stand)
        return true;
    return (choice == Action::split ? hand->can_split() : hand->can_double()) && bank.covers(hand->extra_bet());
}

void BlackjackTable::choose(const Bank& bank, std::uint64_t now)
{
    if (action == Action::double_down || action == Action::split) {
        if (allowed(action, bank))
            panel.ask(hand->extra_bet(), now);
        return;
    }
    const auto active = hand->active();
    if (action == Action::hit)
        hand->hit();
    else
        hand->stand();
    if (hand->active() != active)
        action = Action::hit;
    follow(now);
}

void BlackjackTable::update(Bank& bank, std::uint64_t now)
{
    const bool asked = panel.waiting();
    if (!panel.taken(bank, now)) {
        if (asked && !panel.waiting())
            action = Action::hit;
    } else if (!playing()) {
        start(Blackjack(panel.amount(), shuffled_cards(6)), now);
    } else if (action == Action::split) {
        split(now);
    } else {
        hand->double_down();
        action = Action::hit;
        follow(now);
    }
    if (playing() && hand->over() && now >= result_at)
        settle(bank);
    if (!playing())
        panel.fit(bank);
}

void BlackjackTable::start(Blackjack dealt, std::uint64_t now)
{
    hand = std::move(dealt);
    settled = false;
    action = Action::hit;
    your_times = {{now}};
    dealer_times = {now + 180, now + 540};
    follow(now + 360);
}

void BlackjackTable::split(std::uint64_t now)
{
    hand->split();
    action = Action::hit;
    split_at = now;
    your_times = {{0, now + slide}, {0, now + slide + 180}};
    follow(now + slide + 180);
}

void BlackjackTable::follow(std::uint64_t now)
{
    for (std::size_t i = 0; i < your_times.size(); ++i)
        your_times[i].resize(hand->yours()[i].cards.size(), now);
    ready_at = std::max(now, dealer_times.back()) + slide;
    if (!hand->over())
        return;
    reveal_at = ready_at + 150;
    auto last = reveal_at + turn * 2;
    while (dealer_times.size() < hand->dealers().size()) {
        dealer_times.push_back(last + 200);
        last = dealer_times.back() + slide;
    }
    result_at = last + 200;
    ready_at = result_at + 350;
}

void BlackjackTable::settle(Bank& bank)
{
    settled = true;
    bank.settle(hand->stake(), hand->payout());
}

void BlackjackTable::leave(Bank& bank)
{
    panel.cancel();
    if (!playing())
        return;
    while (!hand->over())
        hand->stand();
    settle(bank);
    for (std::size_t i = 0; i < your_times.size(); ++i)
        your_times[i].assign(hand->yours()[i].cards.size(), 0);
    dealer_times.assign(hand->dealers().size(), 0);
    split_at = reveal_at = result_at = ready_at = 0;
}

void BlackjackTable::drop()
{
    panel.cancel();
    hand.reset();
    ready_at = 0;
}

BlackjackTable::Row BlackjackTable::row_of(std::size_t place, std::uint64_t now) const
{
    if (hand->yours().size() == 1)
        return {36, 618, 1};
    const float left = 1 - std::min(static_cast<float>(now - split_at) / slide, 1.f);
    const float moved = 1 - left * left * left;
    const auto spot = static_cast<float>(place);
    return {36 + spot * std::lerp(176.f, half + 24, moved), std::lerp(618.f, half, moved), std::lerp(1.f, 0.72f, moved)};
}

std::vector<Card> BlackjackTable::draw_cards(Canvas& canvas, const std::vector<Card>& cards, const Times& times, const Row& row,
                                             float y, bool dealer, std::uint64_t now) const
{
    const auto count = cards.size();
    const float width = card_width * row.size, height = card_height * row.size;
    const float room = width + 20 * row.size;
    const float step = count > 1 ? std::min(room, (row.width - width) / static_cast<float>(count - 1)) : room;
    const bool revealed = !dealer || (hand->over() && now >= reveal_at + turn);
    std::vector<Card> visible;
    for (std::size_t i = 0; i < count; ++i) {
        if (now < times[i])
            continue;
        const float left = 1 - std::min(static_cast<float>(now - times[i]) / slide, 1.f);
        const float x = row.x + static_cast<float>(i) * step + left * left * left * Canvas::width;
        const bool hole = dealer && i == 1;
        if (!hole || revealed)
            if (now >= times[i] + slide / 2)
                visible.push_back(cards[i]);
        if (step < width && i > 0)
            canvas.shape(Shape::card, x - 4, y, width, height, colors::background);
        const float turned = hand->over() && now > reveal_at ? static_cast<float>(now - reveal_at) / turn : 0;
        if (!hole || turned >= 2)
            draw_face(canvas, cards[i], x, y, row.size);
        else if (turned < 1)
            draw_back(canvas, x, y, width * (1 - turned));
        else
            canvas.shape(Shape::card, x + width * (2 - turned) / 2, y, width * (turned - 1), height, colors::paper);
    }
    return visible;
}

void BlackjackTable::draw_yours(Canvas& canvas, std::uint64_t now) const
{
    const auto& hands = hand->yours();
    if (hands.size() == 1) {
        canvas.text("You", 36, 505, {.color = colors::muted});
        draw_total(canvas, draw_cards(canvas, hands[0].cards, your_times[0], row_of(0, now), your_top, false, now), 654, 505);
        return;
    }
    for (std::size_t i = 0; i < hands.size(); ++i) {
        const float x = 36 + static_cast<float>(i) * (half + 24);
        const bool active = hand->active() == i;
        canvas.text(i ? "Hand 2" : "Hand 1", x, 505, {.color = active ? colors::text : colors::muted});
        const auto& [cards, bet, outcome, done] = hands[i];
        draw_total(canvas, draw_cards(canvas, cards, your_times[i], row_of(i, now), your_top, false, now), x + half, 505);
        if (active)
            canvas.fill(x, 722, half, 4, colors::ice);
        if (!settled && (outcome != Outcome::bust || now < your_times[i].back() + slide))
            continue;
        const bool lost = outcome == Outcome::bust || outcome == Outcome::lose;
        canvas.text(outcome == Outcome::win ? "Win" : outcome == Outcome::push ? "Push" : outcome == Outcome::bust ? "Bust" : "Lose",
                    x, 756, {.bold = true, .color = lost ? colors::loss : outcome == Outcome::win ? colors::win : colors::text});
    }
}

void BlackjackTable::draw_result(Canvas& canvas) const
{
    const int house = total(hand->dealers());
    const auto words = [&]() -> std::string_view {
        if (hand->yours().size() > 1)
            return "Both hands";
        switch (hand->yours().front().outcome) {
        case Outcome::natural: return "Blackjack";
        case Outcome::win: return house > 21 ? "Dealer busts" : "You win";
        case Outcome::push: return "Push";
        case Outcome::bust: return "Bust";
        default: return house == 21 && hand->dealers().size() == 2 ? "Dealer has blackjack" : "Dealer wins";
        }
    };
    draw_outcome(canvas, words(), hand->payout() - hand->stake());
}

void BlackjackTable::draw_actions(Canvas& canvas, const Bank& bank, std::uint64_t now) const
{
    const bool ready = !panel.waiting() && now >= ready_at && !hand->over();
    const int count = hand->can_split() ? 4 : 3;
    const float width = (642 - 16.f * (count - 1)) / count;
    canvas.text("Bet", 36, 1015, {.color = colors::muted});
    canvas.text(dollars(hand->stake()), 654, 1015, {.bold = true, .align = Align::right});
    for (int i = 0; i < count; ++i) {
        const auto each = static_cast<Action>(i);
        draw_button(canvas, 24 + i * (width + 16), width, actions[i], action == each, ready && allowed(each, bank));
    }
}

void BlackjackTable::draw(Canvas& canvas, const Bank& bank, std::uint64_t now) const
{
    draw_header(canvas, "Blackjack", bank);
    canvas.text("Dealer", 36, 168, {.color = colors::muted});
    if (hand) {
        draw_total(canvas, draw_cards(canvas, hand->dealers(), dealer_times, {36, 618, 1}, dealer_top, true, now), 654, 168);
        draw_yours(canvas, now);
    } else {
        canvas.text("You", 36, 505, {.color = colors::muted});
        draw_places(canvas, dealer_top);
        draw_places(canvas, your_top);
    }

    if (!panel.message().empty())
        draw_note(canvas, panel.message());
    else if (hand && settled && !panel.waiting())
        draw_result(canvas);

    if (playing())
        return draw_actions(canvas, bank, now);
    panel.draw(canvas, bank, false);
    panel.draw_button(canvas, bank, hand ? "Deal again" : "Deal");
}

}
