#include "phone/buttons.hpp"

#include <utility>

namespace casino {

namespace {

constexpr std::uint32_t phone_controls[] = {
    0xAD7FCC5B, 0x1AF81D9E, 0xA65EBAB4,
    0x65F9EC5B, 0x82A9B758, 0xDEB34313,
    0x911CB09E, 0x0DC15ADD, 0x6319DB71,
    0x4403F97F, 0xB1DA5574, 0x05CA7C52,
    0x43DBF61F, 0x37933367, 0xC7B5340A,
    0x308588E6, 0x22A3B800, 0x156F7119,
    0xFBD7B3E6, 0xA4DB0458, 0x6DB8C62F,
    0xD596CFB0, 0x771D6E13, 0x7C0162C0,
    0xCBD5B26E, 0xE624C062, 0xE885EF16,
    0x110AD1D2, 0x91E9231C, 0x17BEC168,
    0x4CF871D0,
};

}

std::optional<Button> Buttons::poll(const Held& down, std::uint64_t now)
{
    const auto before = std::exchange(held, down);
    if (!listening) {
        listening = true;
        quiet_until.fill(now + 250);
        return std::nullopt;
    }
    std::optional<Button> result;
    for (std::size_t i = 0; i < down.size(); ++i) {
        if (!down[i] || before[i] || now < quiet_until[i])
            continue;
        quiet_until[i] = now + 75;
        result = static_cast<Button>(i);
    }
    return result;
}

void block_phone_buttons(const Game& game)
{
    for (auto control : phone_controls)
        game.run(vise::natives::PAD::DISABLE_CONTROL_ACTION, 0, control, false);
}

}
