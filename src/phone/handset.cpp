#include "phone/handset.hpp"

namespace casino {

using namespace vise::natives;

namespace {

constexpr int warm_up_draws = 3;
constexpr int rgba8 = 28;

bool exists(const Game& game, vise::NativeHandle entity)
{
    return entity.valid() && game.read<bool>(ENTITY::DOES_ENTITY_EXIST, entity).value_or(false);
}

vise::NativeHandle find_phone(const Game& game)
{
    const auto player = game.read<vise::NativeHandle>(PLAYER::PLAYER_PED_ID).value_or(vise::NativeHandle{});
    if (!player.valid())
        return {};
    const auto model = game.read<std::uint32_t>(MOBILE::_GET_MOBILE_PHONE_MODEL_FOR_PED, player).value_or(0);
    if (!model)
        return {};
    for (auto hand : {ENTITY::_GET_ENTITY_ATTACHED_TO_PED_RIGHT_HAND, ENTITY::_GET_ENTITY_ATTACHED_TO_PED_LEFT_HAND}) {
        const auto held = game.read<vise::NativeHandle>(hand, player).value_or(vise::NativeHandle{});
        if (exists(game, held) && game.read<std::uint32_t>(ENTITY::GET_ENTITY_MODEL, held) == model)
            return held;
    }
    return {};
}

std::optional<std::int32_t> screen_of(const Game& game, vise::NativeHandle phone)
{
    return game.read<std::int32_t>(HUD::_GET_ENTITY_RENDER_TARGET_ID, phone, 0);
}

bool put_on(const Game& game, vise::NativeHandle phone, std::int32_t screen)
{
    return game.run(GRAPHICS::_UPDATE_RENDER_TARGET_ON_ENTITY, phone, 0, screen);
}

}

bool Handset::draw(const Game& game, std::span<const Sprite> sprites, std::uint64_t now)
{
    if (closing || !leave_screen(game))
        return false;
    if (!opened_at)
        opened_at = now;

    const auto phone = find_phone(game);
    if (!phone.valid())
        return !screen && now - *opened_at < 3000;
    if (!screen) {
        const auto id = game.read<std::int32_t>(GRAPHICS::_ALLOCATE_RENDER_TARGET, static_cast<std::int32_t>(Canvas::width),
                                                static_cast<std::int32_t>(Canvas::height), rgba8, false);
        if (id.value_or(0) <= 0)
            return false;
        screen.emplace();
        screen->id = *id;
        screen->phone = phone;
    }
    if (screen->phone != phone)
        return false;

    const auto frame = game.read<std::uint32_t>(MISC::GET_FRAME_COUNT);
    if (frame && frame == screen->frame)
        return true;
    if (screen->draws == warm_up_draws && !attach(game))
        return false;
    if (!paint(game, sprites))
        return false;
    screen->frame = frame;
    if (screen->draws < warm_up_draws)
        ++screen->draws;
    return true;
}

bool Handset::attach(const Game& game)
{
    const auto current = screen_of(game, screen->phone);
    if (screen->attached) {
        if (current == screen->id)
            screen->confirmed = true;
        return current == screen->id || !screen->confirmed;
    }
    if (current.value_or(0) <= 0 || current == screen->id)
        return false;
    screen->original = *current;
    screen->attached = put_on(game, screen->phone, screen->id);
    return screen->attached;
}

bool Handset::paint(const Game& game, std::span<const Sprite> sprites)
{
    game_screen = game.read<std::int32_t>(HUD::GET_DEFAULT_SCRIPT_RENDERTARGET_RENDER_ID);
    if (!game_screen)
        return false;
    bool good = game.run(HUD::SET_TEXT_RENDER_ID, screen->id);
    for (const auto& sprite : sprites) {
        if (!good)
            break;
        const float w = sprite.width / Canvas::width;
        const float h = sprite.height / Canvas::height;
        const auto [r, g, b, a] = sprite.color;
        good = game.run(GRAPHICS::_DRAW_SCRIPT_SPRITE_WITH_UV, sprite.texture.picture, sprite.texture.name,
                        sprite.x / Canvas::width + w / 2, sprite.y / Canvas::height + h / 2, w, h, 0.f, int{r}, int{g},
                        int{b}, int{a}, sprite.u1, sprite.v1, sprite.u2, sprite.v2);
    }
    return leave_screen(game) && good;
}

bool Handset::leave_screen(const Game& game)
{
    if (game_screen && !game.run(HUD::SET_TEXT_RENDER_ID, *game_screen))
        return false;
    game_screen.reset();
    return true;
}

bool Handset::close(const Game& game, std::uint64_t now)
{
    if (!opened_at)
        return true;
    closing = true;
    if (!leave_screen(game) || (screen && !give_back(game, now)))
        return false;
    *this = {};
    return true;
}

bool Handset::give_back(const Game& game, std::uint64_t now)
{
    if (screen->attached && exists(game, screen->phone)) {
        const auto current = screen_of(game, screen->phone);
        if (!current)
            return false;
        const bool still_ours = *current == screen->id || *current <= 0;
        if (still_ours || (*current == screen->original && !screen->returned)) {
            screen->returned = put_on(game, screen->phone, screen->original);
            screen->free_since.reset();
            return false;
        }
    }
    if (!screen->free_since)
        screen->free_since = now;
    if (now - *screen->free_since < 500 || !game.run(GRAPHICS::_DEALLOCATE_RENDER_TARGET, screen->id))
        return false;
    screen.reset();
    return true;
}

}
