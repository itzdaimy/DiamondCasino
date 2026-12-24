#include "phone/controller.hpp"

#include <bit>
#include <string_view>

#include <Xinput.h>

namespace casino {

namespace {

bool playing()
{
    DWORD process = 0;
    GetWindowThreadProcessId(GetForegroundWindow(), &process);
    return process == GetCurrentProcessId();
}

void add(Held& held, const Held& more)
{
    for (std::size_t i = 0; i < held.size(); ++i)
        held[i] |= more[i];
}

Held read_keyboard()
{
    const auto down = [](int key) { return GetAsyncKeyState(key) < 0; };
    return {down(VK_LEFT), down(VK_RIGHT), down(VK_UP), down(VK_DOWN), down(VK_RETURN), down(VK_BACK)};
}

struct Pad;

struct Sdl {
    HMODULE library;

    template <typename T>
    T get(const char* name) const
    {
        return std::bit_cast<T>(GetProcAddress(library, name));
    }

    void (*lock)() = get<decltype(lock)>("SDL_LockJoysticks");
    void (*unlock)() = get<decltype(unlock)>("SDL_UnlockJoysticks");
    std::uint32_t* (*list)(int*) = get<decltype(list)>("SDL_GetGamepads");
    void (*release)(void*) = get<decltype(release)>("SDL_free");
    Pad* (*find)(std::uint32_t) = get<decltype(find)>("SDL_GetGamepadFromID");
    const char* (*name)(std::uint32_t) = get<decltype(name)>("SDL_GetJoystickNameForID");
    bool (*button)(Pad*, int) = get<decltype(button)>("SDL_GetGamepadButton");

    bool complete() const { return lock && unlock && list && release && find && name && button; }
};

std::optional<Held> read_sdl()
{
    const auto library = GetModuleHandleW(L"SDL3.dll");
    if (!library)
        return std::nullopt;
    static const Sdl sdl{library};
    if (!sdl.complete())
        return std::nullopt;
    std::optional<Held> held;
    sdl.lock();
    int count = 0;
    auto* ids = sdl.list(&count);
    for (int i = 0; ids && i < count; ++i) {
        const auto* name = sdl.name(ids[i]);
        auto* pad = sdl.find(ids[i]);
        if (!pad || (name && std::string_view(name) == "VISE Virtual Controller"))
            continue;
        const auto down = [&](int button) { return sdl.button(pad, button); };
        if (!held)
            held.emplace();
        add(*held, {down(13), down(14), down(11), down(12), down(0), down(1)});
    }
    sdl.release(ids);
    sdl.unlock();
    return held;
}

}

std::optional<Held> Controller::read(std::uint64_t now)
{
    if (!playing())
        return std::nullopt;
    auto held = read_keyboard();
    add(held, dualsense.poll(now));

    const auto pads = read_sdl();
    sdl = pads.has_value();
    if (pads)
        add(held, *pads);

    xinput = false;
    for (DWORD slot = 0; slot < next_look.size(); ++slot) {
        if (now < next_look[slot])
            continue;
        XINPUT_STATE state{};
        if (XInputGetState(slot, &state) != ERROR_SUCCESS) {
            next_look[slot] = now + 1000;
            continue;
        }
        xinput = true;
        const auto down = [&](WORD button) { return (state.Gamepad.wButtons & button) != 0; };
        add(held, {down(XINPUT_GAMEPAD_DPAD_LEFT), down(XINPUT_GAMEPAD_DPAD_RIGHT), down(XINPUT_GAMEPAD_DPAD_UP),
                   down(XINPUT_GAMEPAD_DPAD_DOWN), down(XINPUT_GAMEPAD_A), down(XINPUT_GAMEPAD_B)});
    }
    return held;
}

std::string Controller::describe() const
{
    std::string found = "keyboard";
    if (dualsense.connected())
        found += ", DualSense";
    if (sdl)
        found += ", SDL";
    if (xinput)
        found += ", XInput";
    return found;
}

}
