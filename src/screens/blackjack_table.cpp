#include "screens/blackjack_table.hpp"
#include "screens/parts.hpp"

#include <algorithm>
#include <array>
#include <string>

namespace casino {

namespace {

constexpr float card_width = 156;
constexpr float card_height = 220;
constexpr std::uint64_t slide = 260;
constexpr std::uint64_t turn = 110;
constexpr std::array<std::string_view, 13> ranks = {"A", "2", "3", "4", "5", "6", "7", "8", "9", "10", "J", "Q", "K"};

Shape symbol(Suit suit)
{
    switch (suit) {
    case Suit::spade: return Shape::spade;
    case Suit::heart: return Shape::heart;
    case Suit::club: return Shape::club;
    default: return Shape::diamond;
    }
}

void draw_face(Canvas& canvas, const Card& card, float x, float y)
{
    const auto ink = card.suit == Suit::heart || card.suit == Suit::diamond ? colors::red_suit : colors::black_suit;
    canvas.panel(x, y, card_width, card_height, 16, colors::paper);
    canvas.text(ranks[card.rank - 1], x + 18, y + 42, {.size = 52, .bold = true, .color = ink});
    canvas.shape(symbol(card.suit), x + 78, y + 144, 60, ink);
}

void draw_back(Canvas& canvas, float x, float y, float width)
{
    const float left = x + (card_width - width) / 2;
    canvas.panel(left, y, width, card_height, 16, colors::paper);
    if (width > 40)
        canvas.panel(left + 10, y + 10, width - 20, card_height - 20, 8, colors::card_back);
}

void draw_places(Canvas& canvas, float y)
{
    for (int i = 0; i < 2; ++i)
        canvas.outlined(36 + i * 176.f, y, card_width, card_height, 16, colors::line, colors::background);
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
    else if (button == Button::right && (action == Action::hit || (action == Action::stand && can_double(bank))))
        action = static_cast<Action>(spot + 1);
    else if (button == Button::select)
        choose(bank, now);
    return true;
}

bool BlackjackTable::can_double(const Bank& bank) const
{
    return hand && hand->can_double() && bank.covers(hand->stake());
}

void BlackjackTable::choose(const Bank& bank, std::uint64_t now)
{
    if (action == Action::double_down) {
        if (can_double(bank))
            panel.ask(hand->stake(), now);
        return;
    }
    if (action == Action::hit)
        hand->hit();
    else
        hand->stand();
    follow(now);
}

void BlackjackTable::update(Bank& bank, std::uint64_t now)
{
    const bool asked = panel.waiting();
    if (!panel.taken(bank, now)) {
        if (asked && !panel.waiting())
            action = Action::hit;
    } else if (playing()) {
        hand->double_down();
        follow(now);
    } else {
        start(Blackjack(panel.amount(), shuffled_cards(6)), now);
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
    your_times = {now};
    dealer_times = {now + 180, now + 540};
    follow(now + 360);
}

void BlackjackTable::follow(std::uint64_t now)
{
    if (your_times.size() < hand->yours().size())
        your_times.push_back(now);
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
    if (const auto payout = hand->payout(); payout > 0)
        bank.pay(payout);
}

void BlackjackTable::leave(Bank& bank)
{
    panel.cancel();
    if (!playing())
        return;
    hand->stand();
    settle(bank);
    your_times.assign(hand->yours().size(), 0);
    dealer_times.assign(hand->dealers().size(), 0);
    reveal_at = result_at = ready_at = 0;
}

void BlackjackTable::drop()
{
    panel.cancel();
    hand.reset();
    ready_at = 0;
}

void BlackjackTable::draw_hand(Canvas& canvas, const std::vector<Card>& cards, const std::vector<std::uint64_t>& times,
                               float y, bool dealer, std::uint64_t now) const
{
    const auto count = cards.size();
    const float step = count > 1 ? std::min(176.f, (618 - card_width) / static_cast<float>(count - 1)) : 176;
    const bool revealed = !dealer || (hand->over() && now >= reveal_at + turn);
    std::vector<Card> visible;
    for (std::size_t i = 0; i < count; ++i) {
        if (now < times[i])
            continue;
        const float left = 1 - std::min(static_cast<float>(now - times[i]) / slide, 1.f);
        const float x = 36 + static_cast<float>(i) * step + left * left * left * Canvas::width;
        const bool hole = dealer && i == 1;
        if (!hole || revealed)
            if (now >= times[i] + slide / 2)
                visible.push_back(cards[i]);
        if (step < card_width && i > 0)
            canvas.panel(x - 4, y, card_width, card_height, 16, colors::background);
        const float turned = hand->over() && now > reveal_at ? static_cast<float>(now - reveal_at) / turn : 0;
        if (!hole || turned >= 2)
            draw_face(canvas, cards[i], x, y);
        else if (turned < 1)
            draw_back(canvas, x, y, card_width * (1 - turned));
        else
            canvas.panel(x + card_width * (2 - turned) / 2, y, card_width * (turned - 1), card_height, 16, colors::paper);
    }
    if (!visible.empty())
        canvas.text(std::to_string(total(visible)), 654, y - 43, {.bold = true, .align = Align::right});
}

void BlackjackTable::draw_result(Canvas& canvas) const
{
    using Outcome = Blackjack::Outcome;
    const int house = total(hand->dealers());
    const auto words = [&]() -> std::string_view {
        switch (hand->outcome()) {
        case Outcome::natural: return "Blackjack";
        case Outcome::win: return house > 21 ? "Dealer busts" : "You win";
        case Outcome::push: return "Push";
        case Outcome::bust: return "Bust";
        default: return house == 21 && hand->dealers().size() == 2 ? "Dealer has blackjack" : "Dealer wins";
        }
    };
    draw_outcome(canvas, words(), hand->payout() - hand->stake());
}

void BlackjackTable::draw(Canvas& canvas, const Bank& bank, std::uint64_t now) const
{
    draw_header(canvas, "Blackjack", bank);
    canvas.text("Dealer", 36, 168, {.color = colors::muted});
    canvas.text("You", 36, 505, {.color = colors::muted});
    if (hand) {
        draw_hand(canvas, hand->dealers(), dealer_times, 211, true, now);
        draw_hand(canvas, hand->yours(), your_times, 548, false, now);
    } else {
        draw_places(canvas, 211);
        draw_places(canvas, 548);
    }

    if (!panel.message().empty())
        draw_note(canvas, panel.message());
    else if (hand && settled && !panel.waiting())
        draw_result(canvas);

    if (playing()) {
        const bool ready = !panel.waiting() && now >= ready_at && !hand->over();
        constexpr float width = 610.f / 3;
        canvas.text("Bet", 36, 1015, {.color = colors::muted});
        canvas.text(dollars(hand->stake()), 654, 1015, {.bold = true, .align = Align::right});
        draw_button(canvas, 24, width, "Hit", action == Action::hit, ready);
        draw_button(canvas, 40 + width, width, "Stand", action == Action::stand, ready);
        draw_button(canvas, 56 + width * 2, width, "Double", action == Action::double_down, ready && can_double(bank));
        return;
    }
    panel.draw(canvas, bank, false);
    panel.draw_button(canvas, bank, hand ? "Deal again" : "Deal");
}

}
