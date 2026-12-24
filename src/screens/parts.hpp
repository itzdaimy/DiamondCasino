#pragma once

#include "draw/canvas.hpp"
#include "game/bank.hpp"

#include <string_view>

namespace casino {

void draw_header(Canvas& canvas, std::string_view title, const Bank& bank);
void draw_balance(Canvas& canvas, const Bank& bank, float x, float middle, Align align);
void draw_box(Canvas& canvas, float x, float y, float w, float h, bool selected);
void draw_button(Canvas& canvas, float x, float w, std::string_view label, bool selected, bool enabled, float y = 1061);
void draw_band(Canvas& canvas, std::string_view left, std::string_view right, Color background, Color ink);
void draw_note(Canvas& canvas, std::string_view note);
void draw_outcome(Canvas& canvas, std::string_view what, std::int64_t won);

}
