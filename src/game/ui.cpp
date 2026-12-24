#include "game/ui.hpp"

#include <vise_game.hpp>

#include <cstddef>

#include <windows.h>

namespace casino {

std::optional<Ui> Ui::connect()
{
    using Connect = int(VISE_CALL*)(void*, std::uint32_t);
    const auto core = GetModuleHandleW(L"vise_core.dll");
    const auto get = core ? reinterpret_cast<Connect>(GetProcAddress(core, "vise_core_get_gameui_api")) : nullptr;
    Ui ui;
    if (!get || !get(&ui.api, sizeof(ui.api)))
        return std::nullopt;
    const auto& api = ui.api;
    constexpr auto needed = offsetof(vise_gameui_api_v1, phone_overlay_set) + sizeof(api.phone_overlay_set);
    if (!api.available || api.version != VISE_GAMEUI_API_VERSION || api.size < needed)
        return std::nullopt;
    if (!api.picture_rgba || !api.game_atlas || !api.phone_app_add || !api.phone_app_poll || !api.phone_is_open ||
        !api.phone_screen_state || !api.phone_overlay_set)
        return std::nullopt;
    return ui;
}

std::optional<Texture> Ui::upload(const char* name, const Picture& picture) const
{
    std::uint64_t key = 0;
    if (picture.pixels.empty() ||
        api.picture_rgba(api.ctx, name, picture.width, picture.height, picture.pixels.data(), picture.pixels.size(), &key) != VISE_OK)
        return std::nullopt;
    return Texture{key, vise::game::joaat32(name)};
}

std::uint32_t Ui::add_app(const char* name, const char* label, std::uint64_t icon) const
{
    std::uint32_t app = 0;
    const auto result = api.phone_app_add(api.ctx, name, label, icon, &app);
    return result == VISE_OK || result == VISE_ERR_UNAVAILABLE ? app : 0;
}

bool Ui::launched(std::uint32_t app) const
{
    std::uint32_t opened = 0;
    return api.phone_app_poll(api.ctx, app, &opened) == VISE_OK && opened;
}

bool Ui::focused(std::uint32_t app) const
{
    vise_gameui_phone_state_v1 state{};
    state.size = sizeof(state);
    return api.phone_screen_state(api.ctx, &state) == VISE_OK && state.focused_app_id == app;
}

bool Ui::phone_open() const
{
    std::int32_t open = 0;
    return api.phone_is_open(api.ctx, &open) == VISE_OK && open;
}

std::optional<std::uint64_t> Ui::save() const
{
    std::uint64_t loaded = 0;
    std::uint32_t size = 0;
    std::int32_t present = 0;
    if (!api.save_data_get || api.save_data_get(api.ctx, "DiamondCasino", &loaded, nullptr, 0, &size, &present) != VISE_OK)
        return std::nullopt;
    return loaded;
}

void Ui::claim_phone(std::uint32_t app, bool claimed) const
{
    api.phone_overlay_set(api.ctx, app, claimed, "Diamond Casino");
}

vise_status_t Ui::font(const vise_gameui_atlas*& atlas, std::string& reason) const
{
    const char* why = nullptr;
    const auto result = api.game_atlas(api.ctx, &atlas, &why);
    reason = why ? why : "";
    return result;
}

}
