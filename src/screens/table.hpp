#pragma once

#include "draw/canvas.hpp"
#include "game/bank.hpp"
#include "phone/buttons.hpp"

namespace casino {

class Table {
public:
    virtual ~Table() = default;
    virtual bool press(Button button, const Bank& bank, std::uint64_t now) = 0;
    virtual void update(Bank& bank, std::uint64_t now) = 0;
    virtual void leave(Bank& bank) = 0;
    virtual void drop() = 0;
    virtual bool playing() const = 0;
    virtual void draw(Canvas& canvas, const Bank& bank, std::uint64_t now) const = 0;
};

}
