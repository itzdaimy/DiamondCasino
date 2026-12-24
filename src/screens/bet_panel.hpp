#pragma once

#include "draw/canvas.hpp"
#include "game/bank.hpp"
#include "phone/buttons.hpp"

#include <string_view>

namespace casino {

class BetPanel {
public:
    void press(Button button, const Bank& bank, std::uint64_t now);
    void ask(std::int64_t amount, std::uint64_t now);
    bool taken(Bank& bank, std::uint64_t now);
    void fit(const Bank& bank);
    void cancel();
    void clear_note() { note = {}; }

    std::int64_t amount() const;
    bool waiting() const { return asked > 0; }
    std::string_view message() const { return note; }
    void draw(Canvas& canvas, const Bank& bank, bool locked) const;
    void draw_button(Canvas& canvas, const Bank& bank, std::string_view label) const;

private:
    bool can_raise(const Bank& bank) const;

    std::size_t step = 1;
    std::int64_t asked = 0;
    std::uint64_t ask_until = 0;
    std::string_view note;
    bool on_bet = false;
};

}
