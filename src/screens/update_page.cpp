#include "screens/update_page.hpp"
#include "screens/parts.hpp"

#include <algorithm>
#include <string>

namespace casino {

using Stage = Updates::Stage;

namespace {

float line_at(std::size_t row)
{
    return 360 + row * 44.f;
}

void draw_lines(Canvas& canvas, std::string_view words, Color color)
{
    std::size_t row = 0;
    for (const auto line : canvas.wrap(words, 578))
        canvas.text(line, 56, 306 + row++ * 44.f, {.color = color});
}

}

std::vector<UpdatePage::Choice> UpdatePage::choices() const
{
    if (updates.stage() == Stage::loading)
        return {{"Cancel", Action::cancel}};
    if (updates.stage() == Stage::installed)
        return {{"Back to the casino", Action::close}};
    std::vector<Choice> list;
    if (updates.installable())
        list.push_back({updates.stage() == Stage::failed ? "Try again" : "Update now", Action::install});
    list.push_back({"Later", Action::close});
    list.push_back({"Skip this version", Action::skip});
    return list;
}

bool UpdatePage::press(Button button)
{
    const auto list = choices();
    selected = std::min(selected, list.size() - 1);
    if (button == Button::up && selected > 0)
        --selected;
    if (button == Button::down && selected + 1 < list.size())
        ++selected;
    if (button != Button::select && button != Button::back)
        return true;

    const auto back = updates.stage() == Stage::loading ? Action::cancel : Action::close;
    switch (button == Button::back ? back : list[selected].action) {
    case Action::install:
        updates.install();
        selected = 0;
        return true;
    case Action::cancel:
        updates.cancel();
        return true;
    case Action::skip:
        updates.skip();
        return false;
    default:
        return false;
    }
}

void UpdatePage::draw_changes(Canvas& canvas) const
{
    if (updates.changes().empty())
        return draw_lines(canvas, "It starts working the next time you start the game.", colors::muted);
    constexpr std::size_t most = 5;
    canvas.text("What's new", 56, 306, {.color = colors::muted});
    std::size_t row = 0;
    for (const auto& change : updates.changes()) {
        const auto lines = canvas.wrap(change, 542, {.size = 32});
        if (row && row + lines.size() > most)
            break;
        canvas.shape(Shape::dot, 58, line_at(row) - 6, 12, colors::ice);
        for (std::size_t i = 0; i < std::min(lines.size(), most); ++i) {
            const bool cut = i + 1 == most && lines.size() > most;
            canvas.text(std::string(lines[i]) + (cut ? "..." : ""), 92, line_at(row++), {.size = 32});
        }
    }
}

void UpdatePage::draw_progress(Canvas& canvas) const
{
    const auto percent = static_cast<float>(updates.progress());
    canvas.text("Downloading", 56, 306);
    canvas.text(std::to_string(updates.progress()) + "%", 634, 306, {.color = colors::ice, .align = Align::right, .even_digits = true});
    canvas.panel(56, 350, 578, 16, 8, colors::line);
    if (percent > 0)
        canvas.panel(56, 350, std::max(16.f, 578 * percent / 100), 16, 8, colors::ice);
}

void UpdatePage::draw(Canvas& canvas) const
{
    const auto stage = updates.stage();
    const float height = stage == Stage::offered ? 460.f : stage == Stage::failed ? 336.f : 300.f;
    canvas.text("Update", 36, 61, {.size = 40, .bold = true});
    canvas.panel(24, 126, 642, height, 20, colors::card);
    canvas.shape(Shape::gem, 56, 158, 68, colors::ice);
    canvas.text("Diamond Casino " + updates.latest(), 148, 174, {.bold = true});
    canvas.text("You have " + updates.current(), 148, 218, {.size = 32, .color = colors::muted});
    canvas.fill(28, 256, 634, 2, colors::line);
    switch (stage) {
    case Stage::loading: draw_progress(canvas); break;
    case Stage::installed: draw_lines(canvas, "Installed. Restart the game to play the new version.", colors::win); break;
    case Stage::failed: draw_lines(canvas, updates.problem(), colors::loss); break;
    default: draw_changes(canvas); break;
    }
    if (stage == Stage::offered && !updates.installable())
        draw_note(canvas, "Get it on gta6mods.site/mod/" + std::to_string(Updates::mod));

    const auto list = choices();
    const auto active = std::min(selected, list.size() - 1);
    for (std::size_t i = 0; i < list.size(); ++i)
        draw_button(canvas, 24, 642, list[i].label, i == active, true, 1061 - 133.f * (list.size() - 1 - i));
}

}
