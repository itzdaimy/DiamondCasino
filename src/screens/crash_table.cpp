#include "screens/crash_table.hpp"
#include "screens/parts.hpp"

#include <algorithm>
#include <array>
#include <cmath>
#include <string>

namespace casino {

namespace {

std::string times(std::int64_t hundredths)
{
    const auto cents = std::to_string(hundredths % 100);
    return std::to_string(hundredths / 100) + (cents.size() < 2 ? ".0" : ".") + cents + "x";
}

}

bool CrashTable::press(Button button, const Bank& bank, std::uint64_t now)
{
    if (button == Button::back && !playing() && !panel.waiting())
        return false;
    if (panel.waiting() || now < ready_at)
        return true;
    if (!climbing())
        panel.press(button, bank, now);
    else if (button == Button::select)
        round->cash_out();
    return true;
}

void CrashTable::update(Bank& bank, std::uint64_t now)
{
    const auto passed = std::min<std::uint64_t>(now - last, 100);
    last = now;
    if (climbing()) {
        pay(bank);
        round->advance(passed);
        pay(bank);
        if (round->over()) {
            past.push_front(round->multiplier());
            if (past.size() > 4)
                past.pop_back();
            ready_at = now + (round->cashed_at() ? 300 : 900);
        }
    }
    if (panel.taken(bank, now)) {
        std::uniform_real_distribution<double> luck;
        start(Crash(panel.amount(), Crash::point_for(1 - luck(random))), now);
    }
    if (!climbing())
        panel.fit(bank);
}

void CrashTable::start(const Crash& next, std::uint64_t now)
{
    round = next;
    paid = false;
    last = now;
    ready_at = now + 300;
}

void CrashTable::pay(Bank& bank)
{
    if (paid || !round->cashed_at())
        return;
    paid = true;
    bank.pay(round->payout());
}

void CrashTable::leave(Bank& bank)
{
    panel.cancel();
    if (!climbing())
        return;
    round->cash_out();
    pay(bank);
}

void CrashTable::drop()
{
    panel.cancel();
    round.reset();
}

void CrashTable::draw_line(Canvas& canvas) const
{
    const float length = static_cast<float>(round->seconds());
    const float wide = 540 / std::max(4.f, length);
    const float high = 300 / (std::max(1.8f, static_cast<float>(Crash::growth(length))) - 1);
    const auto color = round->over() ? colors::loss : colors::ice;
    const auto height = [&](float at) { return static_cast<float>(Crash::growth(at) - 1) * high; };
    const auto dot = [&](float at, float size, Color color) {
        canvas.shape(Shape::dot, 52 + at * wide - size / 2, 670 - height(at) - size / 2, size, color);
    };
    const float gap = std::max(4.f, std::hypot(length * wide, height(length)) / 120);
    for (float at = 0; at < length;) {
        dot(at, 12, color);
        at += gap / std::hypot(wide, static_cast<float>(Crash::growth(at)) * 0.2f * high);
    }
    dot(length, 32, colors::text);
}

void CrashTable::draw_result(Canvas& canvas) const
{
    const auto out = round->cashed_at();
    draw_outcome(canvas, out ? "Out at " + times(*out) : "Too late", round->payout() - round->stake());
}

void CrashTable::draw(Canvas& canvas, const Bank& bank, std::uint64_t) const
{
    draw_header(canvas, "Crash", bank);
    canvas.panel(24, 126, 642, 580, 20, colors::card);
    const bool over = round && round->over();
    canvas.text(times(round ? round->multiplier() : 100), 60, 212,
                {.size = 108, .bold = true, .color = over ? colors::loss : colors::text, .even_digits = true});
    if (over)
        canvas.text("Crashed", 64, 300, {.color = colors::muted});
    if (round)
        draw_line(canvas);
    constexpr std::array<float, 4> places = {36, 257, 433, 654};
    for (std::size_t i = 0; i < past.size(); ++i)
        canvas.text(times(past[i]), places[i], 754,
                    {.color = colors::muted, .align = i == 0 ? Align::left : i == 3 ? Align::right : Align::center});

    if (!panel.message().empty())
        draw_note(canvas, panel.message());
    else if (round && round->settled() && !panel.waiting())
        draw_result(canvas);
    panel.draw(canvas, bank, climbing());
    if (playing()) {
        canvas.panel(24, 1061, 642, 113, 20, colors::ice);
        canvas.text("Cash out " + dollars(round->stake() * round->multiplier() / 100), 345, 1117,
                    {.bold = true, .color = colors::background, .align = Align::center, .even_digits = true});
    } else if (climbing()) {
        draw_button(canvas, 24, 642, "Cashed out", false, false);
    } else {
        panel.draw_button(canvas, bank, round ? "Play again" : "Play");
    }
}

}
