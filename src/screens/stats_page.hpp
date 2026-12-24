#pragma once

#include "screens/table.hpp"

namespace casino {

class StatsPage : public Table {
public:
    bool press(Button button, const Bank&, std::uint64_t) override { return button != Button::back; }
    void update(Bank&, std::uint64_t) override {}
    void leave(Bank&) override {}
    void drop() override {}
    bool playing() const override { return false; }
    void draw(Canvas& canvas, const Bank& bank, std::uint64_t now) const override;
};

}
