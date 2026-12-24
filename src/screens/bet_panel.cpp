#include "screens/bet_panel.hpp"
#include "screens/parts.hpp"

#include <array>

namespace casino {

namespace {

constexpr std::array<std::int64_t, 8> steps = {100, 500, 1'000, 5'000, 10'000, 25'000, 50'000, 100'000};

}

std::int64_t BetPanel::amount() const
{
    return steps[step];
}

bool BetPanel::can_raise(const Bank& bank) const
{
    return step + 1 < steps.size() && bank.covers(steps[step + 1]);
}

void BetPanel::press(Button button, const Bank& bank, std::uint64_t now)
{
    note = {};
    switch (button) {
    case Button::up: on_bet = true; break;
    case Button::down: on_bet = false; break;
    case Button::left:
        if (on_bet && step > 0)
            --step;
        break;
    case Button::right:
        if (on_bet && can_raise(bank))
            ++step;
        break;
    case Button::select:
        if (on_bet)
            on_bet = false;
        else if (bank.covers(amount()))
            ask(amount(), now);
        else
            note = bank.balance() ? "Not enough money" : "The bank is unavailable";
        break;
    default: break;
    }
}

void BetPanel::ask(std::int64_t amount, std::uint64_t now)
{
    asked = amount;
    ask_until = now + 2000;
}

bool BetPanel::taken(Bank& bank, std::uint64_t now)
{
    if (!waiting())
        return false;
    const auto answer = bank.withdraw(asked, now);
    if (answer == Bank::Answer::busy && now < ask_until)
        return false;
    asked = 0;
    if (answer == Bank::Answer::paid)
        return true;
    note = answer == Bank::Answer::refused ? "Not enough money" : "The bank didn't answer";
    return false;
}

void BetPanel::fit(const Bank& bank)
{
    while (step > 0 && bank.balance() && !bank.covers(amount()))
        --step;
}

void BetPanel::cancel()
{
    asked = 0;
    note = {};
}

void BetPanel::draw(Canvas& canvas, const Bank& bank, bool locked) const
{
    const auto arrow = [&](bool usable) { return usable && !locked ? colors::ice : colors::line; };
    draw_box(canvas, 24, 924, 642, 105, on_bet && !locked);
    canvas.text("Bet", 56, 976, {.color = colors::muted});
    canvas.shape(Shape::left, 352, 958, 36, arrow(step > 0));
    canvas.text(dollars(amount()), 494, 976, {.bold = true, .align = Align::center});
    canvas.shape(Shape::right, 600, 958, 36, arrow(can_raise(bank)));
}

void BetPanel::draw_button(Canvas& canvas, const Bank& bank, std::string_view label) const
{
    casino::draw_button(canvas, 24, 642, label, !on_bet, !waiting() && bank.covers(amount()));
}

}
