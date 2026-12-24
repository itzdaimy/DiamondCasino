#pragma once

#include "screens/blackjack_table.hpp"
#include "screens/crash_table.hpp"
#include "screens/slots_table.hpp"

#include <array>

namespace casino {

class Casino {
public:
    Casino() = default;
    Casino(const Casino&) = delete;
    Casino& operator=(const Casino&) = delete;

    void open() { table = nullptr; }
    bool press(Button button, const Bank& bank, std::uint64_t now);
    void update(Bank& bank, std::uint64_t now);
    void leave(Bank& bank);
    void drop();
    bool playing() const;
    void draw(Canvas& canvas, const Bank& bank, std::uint64_t now) const;

private:
    void draw_lobby(Canvas& canvas, const Bank& bank) const;

    BlackjackTable blackjack;
    SlotsTable slots;
    CrashTable crash;
    std::array<Table*, 3> tables{&blackjack, &slots, &crash};
    Table* table = nullptr;
    int selected = 0;
};

void draw_loading(Canvas& canvas);

}
