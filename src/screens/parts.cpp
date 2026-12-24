#include "screens/parts.hpp"

namespace casino {

std::string times(std::int64_t hundredths)
{
    const auto cents = std::to_string(hundredths % 100);
    return std::to_string(hundredths / 100) + (cents.size() < 2 ? ".0" : ".") + cents + "x";
}

void draw_balance(Canvas& canvas, const Bank& bank, float x, float middle, Align align)
{
    const auto balance = bank.balance();
    canvas.text(balance ? dollars(*balance) : "Bank unavailable", x, middle,
                {.color = balance ? colors::ice : colors::muted, .align = align});
}

void draw_header(Canvas& canvas, std::string_view title, const Bank& bank)
{
    canvas.text(title, 36, 61, {.size = 40, .bold = true});
    draw_balance(canvas, bank, 654, 61, Align::right);
}

void draw_box(Canvas& canvas, float x, float y, float w, float h, bool selected)
{
    if (selected)
        canvas.outlined(x, y, w, h, 20, colors::ice, colors::card);
    else
        canvas.panel(x, y, w, h, 20, colors::card);
}

void draw_button(Canvas& canvas, float x, float w, std::string_view label, bool selected, bool enabled, float y)
{
    draw_box(canvas, x, y, w, 113, selected && enabled);
    canvas.text(label, x + w / 2, y + 56, {.bold = true, .color = enabled ? colors::text : colors::muted, .align = Align::center});
}

void draw_picker(Canvas& canvas, float y, std::string_view label, std::string_view value, bool selected, bool lower, bool higher)
{
    draw_box(canvas, 24, y, 642, 105, selected);
    canvas.text(label, 56, y + 52, {.color = colors::muted});
    canvas.shape(Shape::left, 352, y + 34, 36, lower ? colors::ice : colors::line);
    canvas.text(value, 494, y + 52, {.bold = true, .align = Align::center});
    canvas.shape(Shape::right, 600, y + 34, 36, higher ? colors::ice : colors::line);
}

void draw_band(Canvas& canvas, std::string_view left, std::string_view right, Color background, Color ink)
{
    canvas.fill(0, 811, Canvas::width, 89, background);
    canvas.text(left, 36, 855, {.bold = true, .color = ink});
    canvas.text(right, 654, 855, {.bold = true, .color = ink, .align = Align::right});
}

void draw_note(Canvas& canvas, std::string_view note)
{
    draw_band(canvas, note, "", colors::line, colors::text);
}

void draw_outcome(Canvas& canvas, std::string_view what, std::int64_t won)
{
    if (won > 0)
        draw_band(canvas, what, "+" + dollars(won), colors::win, colors::background);
    else if (won < 0)
        draw_band(canvas, what, "-" + dollars(-won), colors::loss, colors::background);
    else
        draw_band(canvas, what, "Bet back", colors::line, colors::text);
}

}
