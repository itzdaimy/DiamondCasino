#pragma once

#include "draw/canvas.hpp"
#include "game/bank.hpp"

#include <string>
#include <string_view>

namespace casino {

std::string times(std::int64_t hundredths);
void draw_header(Canvas& canvas, std::string_view title, const Bank& bank);
void draw_balance(Canvas& canvas, const Bank& bank, float x, float middle, Align align);
void draw_box(Canvas& canvas, float x, float y, float w, float h, bool selected);
void draw_button(Canvas& canvas, float x, float w, std::string_view label, bool selected, bool enabled, float y = 1061);
void draw_picker(Canvas& canvas, float y, std::string_view label, std::string_view value, bool selected, bool lower, bool higher);
void draw_band(Canvas& canvas, std::string_view left, std::string_view right, Color background, Color ink);
void draw_note(Canvas& canvas, std::string_view note);
void draw_outcome(Canvas& canvas, std::string_view what, std::int64_t won);

}
