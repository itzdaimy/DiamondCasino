#include "screens/stats_page.hpp"
#include "screens/parts.hpp"

#include <string>

namespace casino {

void StatsPage::draw(Canvas& canvas, const Bank& bank, std::uint64_t) const
{
    const auto& stats = bank.stats();
    draw_header(canvas, "Stats", bank);
    canvas.panel(24, 126, 642, 210, 20, colors::card);
    canvas.text("Net result", 56, 180, {.color = colors::muted});
    const auto net = stats.net < 0 ? "-" + dollars(-stats.net) : (stats.net > 0 ? "+" : "") + dollars(stats.net);
    canvas.text(net, 56, 264, {.size = 72, .bold = true, .color = stats.net < 0 ? colors::loss : stats.net ? colors::win : colors::text});

    const auto row = [&](float y, std::string_view label, const std::string& value) {
        canvas.panel(24, y, 642, 105, 20, colors::card);
        canvas.text(label, 56, y + 52, {.color = colors::muted});
        canvas.text(value, 634, y + 52, {.bold = true, .align = Align::right});
    };
    row(356, "Total bet", dollars(stats.bet));
    row(481, "Biggest win", stats.best_win ? dollars(stats.best_win) : "None yet");
    row(606, "Best Crash cash out", stats.best_crash ? times(stats.best_crash) : "None yet");
    canvas.text("Kept in your story save", 345, 760, {.color = colors::muted, .align = Align::center});
}

}
