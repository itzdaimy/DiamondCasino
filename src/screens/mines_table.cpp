#include "screens/mines_table.hpp"
#include "screens/parts.hpp"

#include <algorithm>
#include <array>
#include <string>

namespace casino {

namespace {

constexpr std::array<int, 4> picks = {1, 3, 5, 10};
constexpr int side = 5;
constexpr float size = 100;
constexpr float pitch = 110;
constexpr std::uint64_t turn = 90;

}

MinesTable::MinesTable(Settings& settings) : settings(settings), panel(settings, L"bet_mines", 2)
{
    const auto last = std::ranges::find(picks, settings.number(L"mines", 0));
    if (last != picks.end())
        pick = static_cast<std::size_t>(last - picks.begin());
}

bool MinesTable::press(Button button, const Bank& bank, std::uint64_t now)
{
    if (button == Button::back && !playing() && !panel.waiting())
        return false;
    if (panel.waiting() || now < ready_at)
        return true;
    if (playing()) {
        play(button, now);
        return true;
    }
    if (panel.above() && button == Button::left && pick > 0)
        --pick;
    if (panel.above() && button == Button::right && pick + 1 < picks.size())
        ++pick;
    panel.press(button, bank, now);
    return true;
}

void MinesTable::play(Button button, std::uint64_t now)
{
    switch (button) {
    case Button::left:
        if (!on_button && cursor % side > 0)
            --cursor;
        break;
    case Button::right:
        if (!on_button && cursor % side < side - 1)
            ++cursor;
        break;
    case Button::up:
        if (on_button)
            on_button = false;
        else if (cursor >= side)
            cursor -= side;
        break;
    case Button::down:
        if (cursor < Mines::tiles - side)
            cursor += side;
        else
            on_button = round->can_cash_out();
        break;
    case Button::select:
        if (on_button) {
            round->cash_out();
        } else if (!round->is_open(cursor)) {
            round->open(cursor);
            turned = cursor;
            turned_at = now;
        }
        break;
    default: break;
    }
}

void MinesTable::update(Bank& bank, std::uint64_t now)
{
    if (panel.taken(bank, now)) {
        settings.remember(L"mines", picks[pick]);
        start(Mines(panel.amount(), Mines::scatter(picks[pick], random)));
    }
    if (playing() && round->over()) {
        settle(bank);
        shown_at = std::max(now, turned_at + turn * 2 + (round->lost() ? 250 : 0));
        ready_at = shown_at + 400;
    }
    if (!playing())
        panel.fit(bank);
}

void MinesTable::start(const Mines& next)
{
    round = next;
    settled = false;
    on_button = false;
    turned = -1;
    turned_at = 0;
}

void MinesTable::settle(Bank& bank)
{
    settled = true;
    bank.settle(round->stake(), round->payout());
}

void MinesTable::leave(Bank& bank)
{
    panel.cancel();
    if (!playing())
        return;
    round->cash_out();
    settle(bank);
    shown_at = ready_at = turned_at = 0;
}

void MinesTable::drop()
{
    panel.cancel();
    round.reset();
    ready_at = 0;
}

void MinesTable::draw_tile(Canvas& canvas, int tile, std::uint64_t now) const
{
    float x = 75 + pitch * static_cast<float>(tile % side);
    float y = 126 + pitch * static_cast<float>(tile / side);
    float width = size, height = size;
    if (playing() && !on_button && tile == cursor) {
        canvas.shape(Shape::tile, x, y, size, colors::ice);
        x += 4;
        y += 4;
        width = height = size - 8;
        canvas.shape(Shape::tile, x, y, width, colors::background);
    }
    const bool hit = round && round->hit_at() == tile;
    const bool mine = hit || (round && settled && now >= shown_at && round->is_mine(tile));
    bool open = mine || (round && round->is_open(tile));
    const float turning = tile == turned ? std::min(static_cast<float>(now - turned_at) / turn, 2.f) : 2;
    if (turning < 1)
        open = false;
    const float narrow = turning < 1 ? 1 - turning : turning - 1;
    x += width * (1 - narrow) / 2;
    width *= narrow;
    if (!open) {
        canvas.shape(Shape::tile, x, y, width, height, colors::card);
        return;
    }
    canvas.shape(Shape::tile, x, y, width, height, hit ? colors::loss : mine ? colors::card : colors::line);
    canvas.shape(mine ? Shape::mine : Shape::gem, x + width * 0.2f, y + height * 0.2f, width * 0.6f, height * 0.6f,
                 hit ? colors::background : mine ? colors::muted : colors::ice);
}

void MinesTable::draw_result(Canvas& canvas) const
{
    draw_outcome(canvas, round->lost() ? "Hit a mine" : "Out at " + times(round->multiplier()), round->payout() - round->stake());
}

void MinesTable::draw(Canvas& canvas, const Bank& bank, std::uint64_t now) const
{
    draw_header(canvas, "Mines", bank);
    for (int tile = 0; tile < Mines::tiles; ++tile)
        draw_tile(canvas, tile, now);

    const bool busy = playing() || (round && now < shown_at);
    if (busy) {
        canvas.panel(24, 684, 642, 105, 20, colors::card);
        canvas.text(times(round->multiplier()), 56, 736, {.bold = true});
        if (!round->over())
            canvas.text("Next " + times(round->next_multiplier()), 634, 736, {.color = colors::muted, .align = Align::right});
    } else {
        draw_picker(canvas, 684, "Mines", std::to_string(picks[pick]), panel.above(), pick > 0, pick + 1 < picks.size());
    }

    if (!panel.message().empty())
        draw_note(canvas, panel.message());
    else if (round && !busy && !panel.waiting())
        draw_result(canvas);
    panel.draw(canvas, bank, busy);
    if (busy)
        draw_button(canvas, 24, 642, "Cash out " + dollars(round->worth()), on_button, round->can_cash_out());
    else
        panel.draw_button(canvas, bank, round ? "Play again" : "Play");
}

}
