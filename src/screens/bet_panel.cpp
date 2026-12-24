#include "screens/bet_panel.hpp"
#include "screens/parts.hpp"

#include <algorithm>
#include <array>

namespace casino {

namespace {

constexpr std::array<std::int64_t, 8> steps = {100, 500, 1'000, 5'000, 10'000, 25'000, 50'000, 100'000};

}

BetPanel::BetPanel(Settings& settings, const wchar_t* key, int top) : settings(settings), key(key), top(top)
{
    const auto last = std::ranges::find(steps, settings.number(key, 0));
    if (last != steps.end())
        step = static_cast<std::size_t>(last - steps.begin());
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
    case Button::up: spot = std::min(spot + 1, top); break;
    case Button::down: spot = std::max(spot - 1, 0); break;
    case Button::left:
        if (spot == 1 && step > 0)
            --step;
        break;
    case Button::right:
        if (spot == 1 && can_raise(bank))
            ++step;
        break;
    case Button::select:
        if (spot > 0)
            spot = 0;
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
    if (answer == Bank::Answer::paid) {
        settings.remember(key, static_cast<int>(amount()));
        return true;
    }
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
    draw_picker(canvas, 924, "Bet", dollars(amount()), spot == 1 && !locked, step > 0 && !locked, can_raise(bank) && !locked);
}

void BetPanel::draw_button(Canvas& canvas, const Bank& bank, std::string_view label) const
{
    casino::draw_button(canvas, 24, 642, label, spot == 0, !waiting() && bank.covers(amount()));
}

}
