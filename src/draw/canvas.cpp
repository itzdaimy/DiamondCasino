#include "draw/canvas.hpp"

#include <algorithm>

namespace casino {

namespace {

const vise_gameui_atlas_font* pick(const vise_gameui_atlas& atlas, const Style& style)
{
    const std::span fonts(atlas.fonts, atlas.font_count);
    const std::string_view face = style.bold ? "bold" : "plain";
    const vise_gameui_atlas_font* best = nullptr;
    for (const auto& font : fonts) {
        if (!font.face || face != font.face || !font.size)
            continue;
        const bool fits = font.size >= style.size * 0.95f;
        const bool best_fits = best && best->size >= style.size * 0.95f;
        if (!best || (fits && (!best_fits || font.size < best->size)) || (!fits && !best_fits && font.size > best->size))
            best = &font;
    }
    return best || fonts.empty() ? best : &fonts.front();
}

const vise_gameui_glyph* find(const vise_gameui_atlas_font& font, char letter)
{
    const std::span glyphs(font.glyphs, font.glyph_count);
    const auto code = static_cast<std::uint32_t>(static_cast<unsigned char>(letter));
    auto found = std::ranges::find(glyphs, code, &vise_gameui_glyph::code);
    if (found == glyphs.end())
        found = std::ranges::find(glyphs, std::uint32_t{'?'}, &vise_gameui_glyph::code);
    return found == glyphs.end() ? nullptr : &*found;
}

}

Canvas::Canvas(Texture sheet, const vise_gameui_atlas* font) : sheet(sheet), font(font)
{
    list.reserve(256);
}

void Canvas::clip(float top, float bottom)
{
    clip_top = top;
    clip_bottom = bottom;
}

void Canvas::add(Sprite sprite)
{
    const float top = std::max(sprite.y, clip_top);
    const float bottom = std::min(sprite.y + sprite.height, clip_bottom);
    if (bottom <= top)
        return;
    const float slope = (sprite.v2 - sprite.v1) / sprite.height;
    sprite.v2 = sprite.v1 + (bottom - sprite.y) * slope;
    sprite.v1 += (top - sprite.y) * slope;
    sprite.y = top;
    sprite.height = bottom - top;
    list.push_back(sprite);
}

void Canvas::piece(Shape shape, float x, float y, float w, float h, float u1, float v1, float u2, float v2, Color color)
{
    const auto from = region(shape);
    const auto across = [&](float part) { return (from.x + from.width * part) / sheet_size; };
    const auto down = [&](float part) { return (from.y + from.height * part) / sheet_size; };
    add({sheet, x, y, w, h, across(u1), down(v1), across(u2), down(v2), color});
}

void Canvas::fill(float x, float y, float w, float h, Color color)
{
    piece(Shape::block, x, y, w, h, 0.25f, 0.25f, 0.75f, 0.75f, color);
}

void Canvas::panel(float x, float y, float w, float h, float radius, Color color)
{
    radius = std::min({radius, w / 2, h / 2});
    const float right = x + w - radius;
    const float bottom = y + h - radius;
    piece(Shape::disc, x, y, radius, radius, 0, 0, 0.5f, 0.5f, color);
    piece(Shape::disc, right, y, radius, radius, 0.5f, 0, 1, 0.5f, color);
    piece(Shape::disc, x, bottom, radius, radius, 0, 0.5f, 0.5f, 1, color);
    piece(Shape::disc, right, bottom, radius, radius, 0.5f, 0.5f, 1, 1, color);
    fill(x + radius, y, w - radius * 2, h, color);
    fill(x, y + radius, radius, h - radius * 2, color);
    fill(right, y + radius, radius, h - radius * 2, color);
}

void Canvas::outlined(float x, float y, float w, float h, float radius, Color line, Color inside)
{
    constexpr float thickness = 4;
    panel(x, y, w, h, radius, line);
    panel(x + thickness, y + thickness, w - thickness * 2, h - thickness * 2, radius - thickness, inside);
}

void Canvas::shape(Shape shape, float x, float y, float size, Color color)
{
    piece(shape, x, y, size, size, 0, 0, 1, 1, color);
}

void Canvas::shape(Shape shape, float x, float y, float w, float h, Color color)
{
    piece(shape, x, y, w, h, 0, 0, 1, 1, color);
}

void Canvas::text(std::string_view words, float x, float middle, const Style& style)
{
    const auto* face = font ? pick(*font, style) : nullptr;
    if (!face)
        return;
    const float scale = style.size / face->size;
    float widest = 0;
    if (style.even_digits)
        for (char digit = '0'; digit <= '9'; ++digit)
            if (const auto* glyph = find(*face, digit))
                widest = std::max(widest, glyph->advance * scale);
    const auto space = [&](char letter, const vise_gameui_glyph& glyph) {
        return widest > 0 && letter >= '0' && letter <= '9' ? widest : glyph.advance * scale;
    };
    float length = 0;
    for (char letter : words)
        if (const auto* glyph = find(*face, letter))
            length += space(letter, *glyph);
    if (style.align == Align::center)
        x -= length / 2;
    else if (style.align == Align::right)
        x -= length;
    const float top = middle - (face->cap_top + face->cap / 2.f) * scale;
    const Texture letters{font->key, font->texture_hash};
    const auto wide = static_cast<float>(font->width);
    const auto tall = static_cast<float>(font->height);
    for (char letter : words) {
        const auto* glyph = find(*face, letter);
        if (!glyph)
            continue;
        const float room = space(letter, *glyph);
        const float left = x + glyph->xoff * scale + (room - glyph->advance * scale) / 2;
        if (letter != ' ')
            add({letters, left, top, glyph->w * scale, glyph->h * scale, glyph->x / wide,
                            glyph->y / tall, (glyph->x + glyph->w) / wide, (glyph->y + glyph->h) / tall, style.color});
        x += room;
    }
}

std::vector<std::string_view> Canvas::wrap(std::string_view words, float room, const Style& style) const
{
    std::vector<std::string_view> lines;
    const auto* face = font ? pick(*font, style) : nullptr;
    if (!face)
        return lines;
    std::size_t start = 0, space = 0;
    float used = 0, last_word = 0;
    for (std::size_t i = 0; i < words.size(); ++i) {
        const auto* glyph = find(*face, words[i]);
        const float step = glyph ? glyph->advance * style.size / face->size : 0;
        used += step;
        last_word += step;
        if (words[i] == ' ') {
            space = i;
            last_word = 0;
        } else if (used > room && space > start) {
            lines.push_back(words.substr(start, space - start));
            start = space + 1;
            used = last_word;
        }
    }
    if (start < words.size())
        lines.push_back(words.substr(start));
    return lines;
}

}
