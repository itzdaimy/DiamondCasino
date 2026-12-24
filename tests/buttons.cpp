#include "phone/dualsense.hpp"

#include <cstdio>
#include <cstdlib>
#include <vector>

using namespace casino;

namespace {

void expect(bool good, const char* what)
{
    if (good)
        return;
    std::printf("failed: %s\n", what);
    std::exit(1);
}

Held pad(std::size_t size, std::uint8_t id, std::size_t at, int face)
{
    std::vector<std::uint8_t> report(size);
    report[0] = id;
    report[at] = static_cast<std::uint8_t>(face);
    return decode_dualsense(report).value();
}

}

int main()
{
    const Held nothing{};
    const Held down{false, false, false, true, false, false};
    const Held select{false, false, false, false, true, false};
    const Held back{false, false, false, false, false, true};

    expect(pad(78, 0x31, 9, 0x08) == nothing, "nothing held over Bluetooth");
    expect(pad(78, 0x31, 9, 0x04) == down, "D-pad down over Bluetooth");
    expect(pad(78, 0x31, 9, 0x28) == select, "Cross over Bluetooth");
    expect(pad(64, 0x01, 8, 0x48) == back, "Circle over USB");
    expect(pad(78, 0x01, 5, 0x00) == Held{false, false, true}, "D-pad up in the short report");
    expect(pad(78, 0x31, 9, 0x06) == Held{true}, "D-pad left");
    expect(pad(78, 0x31, 9, 0x02) == Held{false, true}, "D-pad right");

    Buttons buttons;
    expect(!buttons.poll(select, 0) && !buttons.poll(select, 400), "the press that opened the app does not count");
    buttons.poll(nothing, 420);
    expect(buttons.poll(select, 440) == Button::select, "a new press counts");
    expect(!buttons.poll(select, 460), "holding counts once");
    buttons.poll(nothing, 600);
    expect(buttons.poll(back, 620) == Button::back, "back counts");
    std::puts("buttons: ok");
}
