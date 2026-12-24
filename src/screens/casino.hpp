#pragma once

#include "screens/blackjack_table.hpp"
#include "screens/crash_table.hpp"
#include "screens/mines_table.hpp"
#include "screens/slots_table.hpp"
#include "screens/stats_page.hpp"
#include "screens/update_page.hpp"

#include <array>

namespace casino {

class Casino {
public:
    Casino(Updates& updates, Settings& settings)
        : updates(updates), update_page(updates), blackjack(settings), slots(settings), crash(settings), mines(settings) {}
    Casino(const Casino&) = delete;
    Casino& operator=(const Casino&) = delete;

    void open();
    bool press(Button button, const Bank& bank, std::uint64_t now);
    void update(Bank& bank, std::uint64_t now);
    void leave(Bank& bank);
    void drop();
    bool playing() const;
    void draw(Canvas& canvas, const Bank& bank, std::uint64_t now) const;

private:
    void draw_lobby(Canvas& canvas, const Bank& bank) const;
    int rows() const;
    float list_bottom() const { return updates.waiting() ? 1041 : Canvas::height; }
    void follow_selection(std::uint64_t now);

    Updates& updates;
    UpdatePage update_page;
    BlackjackTable blackjack;
    SlotsTable slots;
    CrashTable crash;
    MinesTable mines;
    StatsPage stats;
    std::array<Table*, 5> tables{&blackjack, &slots, &crash, &mines, &stats};
    Table* table = nullptr;
    int selected = 0;
    float scroll = 0;
    float scroll_to = 0;
    std::uint64_t last = 0;
    bool updating = false;
};

void draw_loading(Canvas& canvas);

}
