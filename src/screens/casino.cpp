#include "screens/casino.hpp"
#include "screens/parts.hpp"

#include <algorithm>
#include <cmath>

namespace casino {

namespace {

struct Entry {
    Shape icon;
    std::string_view name, about, detail;
};

constexpr std::array<Entry, 5> entries = {{
    {Shape::spade, "Blackjack", "Beat the dealer", "3 to 2"},
    {Shape::reels, "Slots", "Three reels", "100x + jackpot"},
    {Shape::rise, "Crash", "Cash out in time", "Up to 1,000x"},
    {Shape::mine, "Mines", "Find the diamonds", "1 to 10 mines"},
    {Shape::bars, "Stats", "Your bets and wins", ""},
}};

constexpr float list_top = 150;
constexpr float first_card = 232;
constexpr float card_height = 207;
constexpr float card_pitch = 227;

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
    follow_selection(now);
}

void Casino::follow_selection(std::uint64_t now)
{
    constexpr float peek = 86;
    const auto count = static_cast<int>(tables.size());
    if (selected < count) {
        const float y = first_card + card_pitch * selected;
        const float most = first_card + card_pitch * (count - 1) + card_height + 32 - list_bottom();
        scroll_to = std::clamp(scroll_to, y + card_height + peek - list_bottom(), y - peek - list_top);
        scroll_to = std::clamp(scroll_to, 0.f, most);
    }
    const auto passed = static_cast<float>(std::min<std::uint64_t>(now - last, 100));
    last = now;
    scroll += (scroll_to - scroll) * (1 - std::exp(-passed / 60));
    if (std::abs(scroll_to - scroll) < 0.5f)
        scroll = scroll_to;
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
    canvas.clip(list_top, list_bottom());
    canvas.text("Games", 36, 193 - scroll, {.color = colors::muted});
    for (int i = 0; i < static_cast<int>(entries.size()); ++i) {
        const auto& entry = entries[i];
        const float y = first_card + card_pitch * i - scroll;
        draw_box(canvas, 24, y, 642, card_height, i == selected);
        canvas.shape(entry.icon, 56, y + 30, 48, colors::text);
        canvas.text(entry.name, 128, y + 54, {.bold = true});
        canvas.fill(28, y + 104, 634, 2, colors::line);
        canvas.text(entry.about, 56, y + 154, {.color = colors::muted});
        canvas.text(entry.detail, 634, y + 154, {.color = colors::muted, .align = Align::right});
    }
    canvas.unclip();
    if (updates.waiting())
        draw_button(canvas, 24, 642, "Update to " + updates.latest(), selected == rows() - 1, true);
}

void draw_loading(Canvas& canvas)
{
    canvas.fill(0, 0, Canvas::width, Canvas::height, colors::background);
    canvas.shape(Shape::gem, 273, 531, 144, colors::ice);
}

}
