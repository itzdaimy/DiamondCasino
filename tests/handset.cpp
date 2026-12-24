#include "phone/handset.hpp"

#include <cstdio>
#include <cstdlib>

using namespace vise::natives;

namespace {

struct FakeGame {
    int phone_screen = 7;
    int drawing_on = 1;
    int allocated = 0;
    int frame = 0;
    int draws_before_swap = 0;
    bool holding_phone = true;
    bool fail_sprites = false;
    bool freed_while_shown = false;
    bool drew_on_game = false;
    std::uint64_t native = 0;
} fake;

void expect(bool good, const char* what)
{
    if (good)
        return;
    std::printf("failed: %s\n", what);
    std::exit(1);
}

vise_status_t VISE_CALL invoke(void*, std::uint64_t native, vise_native_ctx_v1* call)
{
    const auto answer = [&](std::uint64_t value) {
        call->returns[0] = value;
        call->return_count = 1;
        return VISE_OK;
    };
    const auto handle = [&](std::uint64_t value) {
        call->returns[1] = value;
        call->return_count = 2;
        return VISE_OK;
    };
    switch (native) {
    case PLAYER::PLAYER_PED_ID: return handle(100);
    case ENTITY::_GET_ENTITY_ATTACHED_TO_PED_LEFT_HAND: return handle(0);
    case ENTITY::_GET_ENTITY_ATTACHED_TO_PED_RIGHT_HAND: return handle(fake.holding_phone ? 200 : 0);
    case MOBILE::_GET_MOBILE_PHONE_MODEL_FOR_PED:
    case ENTITY::GET_ENTITY_MODEL: return answer(55);
    case ENTITY::DOES_ENTITY_EXIST: return answer(call->args[1] == 200 && fake.holding_phone);
    case MISC::GET_FRAME_COUNT: return answer(fake.frame);
    case HUD::GET_DEFAULT_SCRIPT_RENDERTARGET_RENDER_ID: return answer(1);
    case HUD::_GET_ENTITY_RENDER_TARGET_ID: return answer(fake.phone_screen);
    case HUD::SET_TEXT_RENDER_ID: fake.drawing_on = static_cast<int>(call->args[0]); return VISE_OK;
    case GRAPHICS::_ALLOCATE_RENDER_TARGET: fake.allocated = 42; return answer(42);
    case GRAPHICS::_UPDATE_RENDER_TARGET_ON_ENTITY: fake.phone_screen = static_cast<int>(call->args[3]); return VISE_OK;
    case GRAPHICS::_DEALLOCATE_RENDER_TARGET:
        fake.freed_while_shown |= fake.holding_phone && fake.phone_screen == 42;
        fake.allocated = 0;
        return VISE_OK;
    case GRAPHICS::_DRAW_SCRIPT_SPRITE_WITH_UV:
        fake.drew_on_game |= fake.drawing_on != 42;
        fake.draws_before_swap += fake.phone_screen != 42;
        return fake.fail_sprites ? VISE_ERR_INTERNAL : VISE_OK;
    default: return VISE_OK;
    }
}

}

int main()
{
    vise_host_api_v1 api{};
    api.size = sizeof(api);
    api.abi_major = VISE_ABI_MAJOR;
    api.abi_minor = VISE_ABI_MINOR;
    api.invoke_native = invoke;
    const casino::Game game{vise::Host(&api)};
    const casino::Sprite sprite{{1, 2}, 0, 0, 690, 1206, 0, 0, 1, 1, {}};
    casino::Handset handset;
    std::uint64_t now = 1000;

    const auto draw = [&] {
        ++fake.frame;
        return handset.draw(game, {&sprite, 1}, now += 16);
    };
    const auto close = [&] {
        for (int i = 0; i < 200; ++i)
            if (handset.close(game, now += 16))
                return true;
        return false;
    };

    for (int round = 0; round < 3; ++round) {
        fake.draws_before_swap = 0;
        for (int i = 0; i < 10; ++i)
            expect(draw(), "drawing works");
        expect(fake.draws_before_swap == 3, "three draws before the swap");
        expect(handset.visible() && fake.phone_screen == 42, "our screen is on the phone");
        expect(close(), "closing finishes");
        expect(fake.phone_screen == 7 && !fake.allocated, "the phone has its own screen back");
    }

    for (int i = 0; i < 5; ++i)
        draw();
    fake.fail_sprites = true;
    expect(!draw(), "a failed draw is reported");
    expect(fake.drawing_on == 1, "the game draws on its own screen after a failure");
    fake.fail_sprites = false;
    expect(close() && fake.phone_screen == 7, "closing after a failure");

    for (int i = 0; i < 5; ++i)
        draw();
    fake.holding_phone = false;
    expect(!draw(), "a phone that is gone is reported");
    expect(close() && !fake.allocated, "closing without a phone");
    fake.phone_screen = 7;

    expect(draw(), "waiting for the phone");
    now += 4000;
    expect(!draw(), "giving up without a phone");
    expect(close(), "closing before anything was shown");

    expect(!fake.freed_while_shown, "never freed while on the phone");
    expect(!fake.drew_on_game, "never drew on the game's own screen");
    std::puts("handset: ok");
}
