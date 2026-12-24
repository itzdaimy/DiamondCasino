#pragma once

#include "draw/canvas.hpp"
#include "phone/buttons.hpp"
#include "update/updates.hpp"

#include <string_view>
#include <vector>

namespace casino {

class UpdatePage {
public:
    explicit UpdatePage(Updates& updates) : updates(updates) {}

    void open() { selected = 0; }
    bool press(Button button);
    void draw(Canvas& canvas) const;

private:
    enum class Action : std::uint8_t { install, cancel, skip, close };

    struct Choice {
        std::string_view label;
        Action action;
    };

    std::vector<Choice> choices() const;
    void draw_changes(Canvas& canvas) const;
    void draw_progress(Canvas& canvas) const;

    Updates& updates;
    std::size_t selected = 0;
};

}
