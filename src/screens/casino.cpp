#include "screens/casino.hpp"
#include "screens/parts.hpp"

#include <algorithm>

namespace casino {

namespace {

struct Entry {
    Shape icon;
    std::string_view name, about, detail;
};

constexpr std::array<Entry, 3> games = {{
    {Shape::spade, "Blackjack", "Beat the dealer", "3 to 2"},
    {Shape::reels, "Slots", "Three reels", "Up to 100x"},
    {Shape::rise, "Crash", "Cash out in time", "Up to 1,000x"},
}};

}

void Casino::open()
{
    table = nullptr;
    if (!updates.ask())
        return;
    update_page.open();
    updating = true;
}

int Casino::rows() const
{
    return static_cast<int>(tables.size()) + updates.waiting();
}

bool Casino::press(Button button, const Bank& bank, std::uint64_t now)
{
    if (updating) {
        updating = update_page.press(button);
        return true;
    }
    if (table) {
        if (!table->press(button, bank, now))
            table = nullptr;
        return true;
    }
    switch (button) {
    case Button::back: return false;
    case Button::up: selected = std::max(selected - 1, 0); break;
    case Button::down: selected = std::min(selected + 1, rows() - 1); break;
    case Button::select:
        if (selected < static_cast<int>(tables.size())) {
            table = tables[selected];
        } else {
            update_page.open();
            updating = true;
        }
        break;
    default: break;
    }
    return true;
}

void Casino::update(Bank& bank, std::uint64_t now)
{
    for (auto* each : tables)
        each->update(bank, now);
    updating = updating && updates.stage() != Updates::Stage::none;
    selected = std::min(selected, rows() - 1);
}

void Casino::leave(Bank& bank)
{
    for (auto* each : tables)
        each->leave(bank);
}

void Casino::drop()
{
    for (auto* each : tables)
        each->drop();
}

bool Casino::playing() const
{
    return std::ranges::any_of(tables, [](const Table* each) { return each->playing(); });
}

void Casino::draw(Canvas& canvas, const Bank& bank, std::uint64_t now) const
{
    canvas.fill(0, 0, Canvas::width, Canvas::height, colors::background);
    if (updating)
        update_page.draw(canvas);
    else if (table)
        table->draw(canvas, bank, now);
    else
        draw_lobby(canvas, bank);
}

void Casino::draw_lobby(Canvas& canvas, const Bank& bank) const
{
    canvas.text("Diamond Casino", 36, 61, {.size = 40, .bold = true});
    draw_balance(canvas, bank, 36, 108, Align::left);
    canvas.shape(Shape::gem, 586, 50, 68, colors::ice);
    canvas.text("Games", 36, 193, {.color = colors::muted});
    for (int i = 0; i < static_cast<int>(games.size()); ++i) {
        const auto& game = games[i];
        const float y = 232 + i * 227.f;
        draw_box(canvas, 24, y, 642, 207, i == selected);
        canvas.shape(game.icon, 56, y + 30, 48, colors::text);
        canvas.text(game.name, 128, y + 54, {.bold = true});
        canvas.fill(28, y + 104, 634, 2, colors::line);
        canvas.text(game.about, 56, y + 154, {.color = colors::muted});
        canvas.text(game.detail, 634, y + 154, {.color = colors::muted, .align = Align::right});
    }
    if (updates.waiting())
        draw_button(canvas, 24, 642, "Update to " + updates.latest(), selected == rows() - 1, true);
}

void draw_loading(Canvas& canvas)
{
    canvas.fill(0, 0, Canvas::width, Canvas::height, colors::background);
    canvas.shape(Shape::gem, 273, 531, 144, colors::ice);
}

}
