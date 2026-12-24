#include "screens/slots_table.hpp"
#include "screens/parts.hpp"

#include <algorithm>
#include <cmath>
#include <string>
#include <utility>

namespace casino {

namespace {

constexpr float top = 126;
constexpr float row = 168;
constexpr float column = 214;
constexpr int count = static_cast<int>(slots::reel.size());

constexpr std::uint64_t duration(std::size_t reel)
{
    return 1300 + reel * 450;
}

void draw_symbol(Canvas& canvas, Symbol symbol, float middle, float y)
{
    const auto shape = [&](Shape shape, Color color) { canvas.shape(shape, middle - 52, y - 52, 104, color); };
    switch (symbol) {
    case Symbol::diamond: return shape(Shape::gem, colors::ice);
    case Symbol::seven: return canvas.text("7", middle, y, {.size = 116, .bold = true, .color = colors::loss, .align = Align::center});
    case Symbol::bell: return shape(Shape::bell, colors::gold);
    case Symbol::cherry: return shape(Shape::cherry, colors::loss);
    case Symbol::spade: return shape(Shape::spade, colors::text);
    }
}

std::string_view plural(Symbol symbol)
{
    switch (symbol) {
    case Symbol::diamond: return "3 diamonds";
    case Symbol::seven: return "3 sevens";
    case Symbol::bell: return "3 bells";
    case Symbol::cherry: return "3 cherries";
    default: return "3 spades";
    }
}

}

bool SlotsTable::press(Button button, const Bank& bank, std::uint64_t now)
{
    if (button == Button::back && !spinning && !panel.waiting())
        return false;
    if (!spinning && !panel.waiting() && now >= ready_at)
        panel.press(button, bank, now);
    return true;
}

void SlotsTable::update(Bank& bank, std::uint64_t now)
{
    if (panel.taken(bank, now)) {
        bank.stats().jackpot += slots::jackpot_share(panel.amount());
        start(panel.amount(), slots::spin(random), now);
    }
    if (spinning && now >= started + duration(2) + 150) {
        settle(bank);
        ready_at = now + 300;
    }
    if (!spinning)
        panel.fit(bank);
}

void SlotsTable::start(std::int64_t amount, const slots::Stops& result, std::uint64_t now)
{
    for (std::size_t i = 0; i < stops.size(); ++i) {
        const int turns = 12 + 6 * static_cast<int>(i);
        travel[i] = (result[i] - stops[i] + count) % count;
        while (travel[i] < turns)
            travel[i] += count;
    }
    bet = amount;
    won = 0;
    stops = result;
    started = now;
    spinning = true;
}

void SlotsTable::settle(Bank& bank)
{
    spinning = false;
    if (slots::jackpot(stops))
        won = std::exchange(bank.stats().jackpot, 0);
    bank.settle(bet, payout());
}

void SlotsTable::leave(Bank& bank)
{
    panel.cancel();
    if (spinning)
        settle(bank);
}

void SlotsTable::drop()
{
    panel.cancel();
    spinning = false;
    bet = won = 0;
}

float SlotsTable::position(std::size_t reel, std::uint64_t now) const
{
    const float left = spinning ? 1 - std::min(static_cast<float>(now - started) / static_cast<float>(duration(reel)), 1.f) : 0;
    return static_cast<float>(stops[reel] + count) - static_cast<float>(travel[reel]) * left * left * left * left;
}

void SlotsTable::draw_jackpot(Canvas& canvas, const Bank& bank) const
{
    canvas.panel(24, 654, 642, 105, 20, colors::card);
    for (int i = 0; i < 3; ++i)
        canvas.shape(Shape::gem, 52 + i * 42.f, 688, 38, colors::ice);
    canvas.text("Jackpot", 194, 706, {.color = colors::muted});
    canvas.text(dollars(bank.stats().jackpot), 634, 706, {.bold = true, .align = Align::right});
}

void SlotsTable::draw_result(Canvas& canvas) const
{
    const int times = slots::multiplier(stops);
    draw_outcome(canvas, won ? "Jackpot" : times > 1 ? plural(slots::reel[stops[0]]) : times ? "2 cherries" : "No win", payout() - bet);
}

void SlotsTable::draw(Canvas& canvas, const Bank& bank, std::uint64_t now) const
{
    draw_header(canvas, "Slots", bank);
    canvas.panel(24, top, 642, row * 3, 20, colors::card);
    canvas.clip(top, top + row * 3);
    for (std::size_t i = 0; i < stops.size(); ++i) {
        const float at = position(i, now);
        const int first = static_cast<int>(std::floor(at)) - 1;
        for (int stop = first; stop < first + 4; ++stop)
            draw_symbol(canvas, slots::reel[(stop % count + count) % count], 24 + column * (static_cast<float>(i) + 0.5f),
                        top + row * (static_cast<float>(stop) - at + 1.5f));
    }
    canvas.unclip();
    canvas.fill(24 + column - 1, top, 2, row * 3, colors::line);
    canvas.fill(24 + column * 2 - 1, top, 2, row * 3, colors::line);
    canvas.fill(24, top + row, 642, 4, colors::ice);
    canvas.fill(24, top + row * 2 - 4, 642, 4, colors::ice);
    draw_jackpot(canvas, bank);

    if (!panel.message().empty())
        draw_note(canvas, panel.message());
    else if (bet && !spinning && !panel.waiting())
        draw_result(canvas);
    panel.draw(canvas, bank, spinning);
    if (spinning)
        draw_button(canvas, 24, 642, "Spinning", false, false);
    else
        panel.draw_button(canvas, bank, "Spin");
}

}
