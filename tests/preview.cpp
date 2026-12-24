#include "fake_bank.hpp"
#include "screens/casino.hpp"

#include <windows.h>
#include <objidl.h>
namespace Gdiplus {
using std::max;
using std::min;
}
#include <gdiplus.h>

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <filesystem>

using namespace casino;

namespace {

struct Letters {
    static constexpr int width = 1024, height = 1024, size = 48;
    Picture picture{width, height, std::vector<std::uint8_t>(width * height * 4)};
    std::vector<vise_gameui_glyph> glyphs[2];
    vise_gameui_atlas_font fonts[2]{};
    vise_gameui_atlas atlas{};

    Letters()
    {
        Gdiplus::Bitmap bitmap(width, height, PixelFormat32bppARGB);
        Gdiplus::Graphics graphics(&bitmap);
        graphics.SetTextRenderingHint(Gdiplus::TextRenderingHintAntiAlias);
        const Gdiplus::FontFamily family(L"Arial");
        const Gdiplus::SolidBrush white(Gdiplus::Color(255, 255, 255));
        const auto* format = Gdiplus::StringFormat::GenericTypographic();
        int x = 0, y = 0;
        for (int face = 0; face < 2; ++face) {
            const Gdiplus::Font font(&family, size, face ? Gdiplus::FontStyleBold : Gdiplus::FontStyleRegular, Gdiplus::UnitPixel);
            for (std::uint32_t code = 32; code < 127; ++code) {
                const auto letter = static_cast<wchar_t>(code);
                Gdiplus::RectF box;
                Gdiplus::StringFormat spaced(format);
                spaced.SetFormatFlags(spaced.GetFormatFlags() | Gdiplus::StringFormatFlagsMeasureTrailingSpaces);
                graphics.MeasureString(&letter, 1, &font, Gdiplus::PointF(), &spaced, &box);
                const int advance = static_cast<int>(std::lround(box.Width));
                if (x + advance + 12 > width) {
                    x = 0;
                    y += 64;
                }
                graphics.DrawString(&letter, 1, &font, Gdiplus::PointF(x + 4.f, y + 4.f), format, &white);
                glyphs[face].push_back({code, static_cast<std::uint16_t>(x), static_cast<std::uint16_t>(y),
                                        static_cast<std::uint16_t>(advance + 8), 60, -4, static_cast<std::int16_t>(advance)});
                x += advance + 12;
            }
            fonts[face] = {face ? "bold" : "plain", size, 56, 44, 10, 4, 13, 34, static_cast<std::uint32_t>(glyphs[face].size()),
                           glyphs[face].data()};
        }
        graphics.Flush();
        for (int row = 0; row < height; ++row)
            for (int column = 0; column < width; ++column) {
                Gdiplus::Color color;
                bitmap.GetPixel(column, row, &color);
                auto* out = &picture.pixels[(static_cast<std::size_t>(row) * width + column) * 4];
                out[0] = out[1] = out[2] = 255;
                out[3] = color.GetA();
            }
        atlas.key = 2;
        atlas.width = width;
        atlas.height = height;
        atlas.font_count = 2;
        atlas.fonts = fonts;
    }
};

float sample(const Picture& picture, float u, float v)
{
    const float x = u * picture.width - 0.5f, y = v * picture.height - 0.5f;
    const int left = static_cast<int>(std::floor(x)), top = static_cast<int>(std::floor(y));
    const auto at = [&](int px, int py) {
        px = std::clamp(px, 0, picture.width - 1);
        py = std::clamp(py, 0, picture.height - 1);
        return picture.pixels[(static_cast<std::size_t>(py) * picture.width + px) * 4 + 3] / 255.f;
    };
    const float fx = x - left, fy = y - top;
    return std::lerp(std::lerp(at(left, top), at(left + 1, top), fx), std::lerp(at(left, top + 1), at(left + 1, top + 1), fx), fy);
}

void save(const Canvas& canvas, const Picture& sheet, const Picture& letters, const std::filesystem::path& file)
{
    constexpr int width = static_cast<int>(Canvas::width), height = static_cast<int>(Canvas::height);
    std::vector<std::uint8_t> image(width * height * 4, 255);
    for (const auto& sprite : canvas.sprites()) {
        const auto& picture = sprite.texture.picture == 2 ? letters : sheet;
        const int x1 = std::max(0, static_cast<int>(std::ceil(sprite.x - 0.5f)));
        const int y1 = std::max(0, static_cast<int>(std::ceil(sprite.y - 0.5f)));
        const int x2 = std::min(width, static_cast<int>(std::ceil(sprite.x + sprite.width - 0.5f)));
        const int y2 = std::min(height, static_cast<int>(std::ceil(sprite.y + sprite.height - 0.5f)));
        for (int y = y1; y < y2; ++y)
            for (int x = x1; x < x2; ++x) {
                const float u = std::lerp(sprite.u1, sprite.u2, (x + 0.5f - sprite.x) / sprite.width);
                const float v = std::lerp(sprite.v1, sprite.v2, (y + 0.5f - sprite.y) / sprite.height);
                const float alpha = sample(picture, u, v) * sprite.color.a / 255.f;
                auto* out = &image[(static_cast<std::size_t>(y) * width + x) * 4];
                out[0] = static_cast<std::uint8_t>(std::lround(std::lerp(float(out[0]), float(sprite.color.b), alpha)));
                out[1] = static_cast<std::uint8_t>(std::lround(std::lerp(float(out[1]), float(sprite.color.g), alpha)));
                out[2] = static_cast<std::uint8_t>(std::lround(std::lerp(float(out[2]), float(sprite.color.r), alpha)));
            }
    }
    Gdiplus::Bitmap bitmap(width, height, width * 4, PixelFormat32bppRGB, image.data());
    const CLSID png{0x557cf406, 0x1a04, 0x11d3, {0x9a, 0x73, 0x00, 0x00, 0xf8, 0x1e, 0xf3, 0x2e}};
    bitmap.Save(file.c_str(), &png);
    std::printf("%s: %zu pieces\n", file.filename().string().c_str(), canvas.sprites().size());
}

}

int main(int count, char** arguments)
{
    const std::filesystem::path folder = count > 1 ? arguments[1] : ".";
    std::filesystem::create_directories(folder);
    Gdiplus::GdiplusStartupInput input;
    ULONG_PTR token = 0;
    Gdiplus::GdiplusStartup(&token, &input, nullptr);
    {
        const auto sheet = draw_sheet();
        const Letters letters;
        FakeBank fake;
        Bank bank{vise::Host(&fake.api)};
        bank.update(0);
        const auto show = [&](const char* name, const auto& screen, std::uint64_t now) {
            Canvas canvas({1, 0}, &letters.atlas);
            canvas.fill(0, 0, Canvas::width, Canvas::height, colors::background);
            screen.draw(canvas, bank, now);
            save(canvas, sheet, letters.picture, folder / name);
        };
        const auto deal = [](std::int64_t bet, std::vector<Card> cards) {
            std::ranges::reverse(cards);
            return Blackjack(bet, cards);
        };
        const auto finish = [&](BlackjackTable& table, const char* name) {
            table.leave(bank);
            show(name, table, 20'000);
        };
        const Card king{13, Suit::spade}, eight{8, Suit::diamond}, nine{9, Suit::heart}, seven{7, Suit::club}, four{4, Suit::spade},
            two{2, Suit::heart}, ace{1, Suit::club}, ten{10, Suit::diamond};

        const auto answer = [](gta6mods::State state, bool installable, int progress = 0) {
            gta6mods::Status found;
            found.state = state;
            found.can_install = installable;
            found.progress = progress;
            std::snprintf(found.version, sizeof(found.version), "0.4.0");
            std::snprintf(found.error, sizeof(found.error),
                          "a file of the mod is in use or read-only, it is tried again the next time you start the game");
            std::snprintf(found.changelog, sizeof(found.changelog), "Added\n\nMines, a new game where you pick tiles and cash out "
                          "before you hit a mine.\nCrash can cash out by itself at a multiplier you choose.\nSlots shows what every symbol pays.");
            return found;
        };
        using gta6mods::State;
        Updates updates(vise::Host(&fake.api), "0.3.0", "1.0.2.1", Settings({}));
        Casino lobby(updates);
        show("lobby.png", lobby, 0);
        updates.follow(answer(State::available, true));
        show("lobby-update.png", lobby, 0);
        lobby.open();
        show("update.png", lobby, 0);
        updates.install();
        updates.follow(answer(State::downloading, true, 42));
        show("update-loading.png", lobby, 0);
        updates.follow(answer(State::failed, true));
        show("update-failed.png", lobby, 0);
        updates.install();
        updates.follow(answer(State::ready, true, 100));
        show("update-installed.png", lobby, 0);
        updates.follow(answer(State::available, false));
        show("update-page-only.png", lobby, 0);
        BlackjackTable table;
        show("bet.png", table, 0);
        table.start(deal(500, {nine, king, seven, eight, four}), 1000);
        show("dealing.png", table, 1470);
        show("playing.png", table, 5000);
        table.press(Button::select, bank, 5000);
        table.press(Button::right, bank, 6000);
        table.press(Button::select, bank, 6000);
        show("turning.png", table, 6490);
        finish(table, "win.png");
        table.start(deal(100'000, {two, two, two, four, ace, ace, two, two, ace, ace, two, ace, king, two, ace, king}), 1000);
        for (std::uint64_t now = 5000; now < 14'000; now += 1000)
            table.press(Button::select, bank, now);
        show("many.png", table, 15'000);
        table.start(deal(500, {ten, king, eight, eight}), 1000);
        finish(table, "push.png");

        SlotsTable reels;
        show("slots.png", reels, 0);
        reels.start(500, {2, 5, 9}, 1000);
        show("spinning.png", reels, 2150);
        reels.leave(bank);
        show("cherries.png", reels, 9000);
        SlotsTable jackpot;
        jackpot.start(500, {0, 0, 0}, 1000);
        jackpot.leave(bank);
        show("jackpot.png", jackpot, 9000);

        CrashTable crash;
        show("crash.png", crash, 0);
        std::uint64_t now = 1000;
        const auto play = [&](std::int64_t point, int out, int ticks) {
            crash.start(Crash(500, point), now);
            for (int i = 0; i < ticks; ++i) {
                crash.update(bank, now += 16);
                if (i == out)
                    crash.press(Button::select, bank, now);
            }
        };
        play(132, -1, 200);
        play(480, -1, 600);
        play(107, -1, 200);
        play(2217, -1, 700);
        show("climbing.png", crash, now);
        play(2217, -1, 1000);
        play(308, 230, 300);
        show("cashed.png", crash, now);
        play(308, 230, 500);
        show("crashed.png", crash, now);
        play(174, -1, 500);
        show("late.png", crash, now);

        Canvas shapes({1, 0}, nullptr);
        draw_loading(shapes);
        int place = 0;
        for (auto shape : {Shape::spade, Shape::heart, Shape::club, Shape::bell, Shape::cherry})
            shapes.shape(shape, 20 + 130.f * place++, 80, 104, colors::text);
        save(shapes, sheet, letters.picture, folder / "loading.png");

        const auto icon = draw_icon();
        auto pixels = icon.pixels;
        for (std::size_t i = 0; i < pixels.size(); i += 4)
            std::swap(pixels[i], pixels[i + 2]);
        Gdiplus::Bitmap bitmap(icon.width, icon.height, icon.width * 4, PixelFormat32bppARGB, pixels.data());
        const CLSID png{0x557cf406, 0x1a04, 0x11d3, {0x9a, 0x73, 0x00, 0x00, 0xf8, 0x1e, 0xf3, 0x2e}};
        bitmap.Save((folder / "icon.png").c_str(), &png);
    }
    Gdiplus::GdiplusShutdown(token);
}
