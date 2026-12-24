#pragma once

#include "draw/artwork.hpp"
#include "draw/colors.hpp"

#include <vise/game_ui.hpp>

#include <cstdint>
#include <span>
#include <string_view>
#include <vector>

namespace casino {

struct Texture {
    std::uint64_t picture = 0;
    std::uint32_t name = 0;
};

struct Sprite {
    Texture texture;
    float x, y, width, height;
    float u1, v1, u2, v2;
    Color color;
};

enum class Align : std::uint8_t { left, center, right };

struct Style {
    float size = 36;
    bool bold = false;
    Color color = colors::text;
    Align align = Align::left;
    bool even_digits = false;
};

class Canvas {
public:
    static constexpr float width = 690;
    static constexpr float height = 1206;

    Canvas(Texture sheet, const vise_gameui_atlas* font);

    void fill(float x, float y, float w, float h, Color color);
    void panel(float x, float y, float w, float h, float radius, Color color);
    void outlined(float x, float y, float w, float h, float radius, Color line, Color inside);
    void shape(Shape shape, float x, float y, float size, Color color);
    void shape(Shape shape, float x, float y, float w, float h, Color color);
    void text(std::string_view words, float x, float middle, const Style& style = {});
    std::vector<std::string_view> wrap(std::string_view words, float room, const Style& style = {}) const;

    void clip(float top, float bottom);
    void unclip() { clip(0, height); }

    bool can_write() const { return font != nullptr; }
    std::span<const Sprite> sprites() const { return list; }

private:
    void add(Sprite sprite);
    void piece(Shape shape, float x, float y, float w, float h, float u1, float v1, float u2, float v2, Color color);

    Texture sheet;
    const vise_gameui_atlas* font;
    std::vector<Sprite> list;
    float clip_top = 0;
    float clip_bottom = height;
};

}
