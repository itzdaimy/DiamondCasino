#pragma once

#include <vise_game.hpp>
#include <vise_natives.hpp>

#include <cstdint>
#include <optional>

namespace casino {

class Game {
public:
    explicit Game(vise::Host host) noexcept : host(host) {}

    template <typename... Args>
    bool run(std::uint64_t native, const Args&... args) const noexcept
    {
        vise::NativeCall call;
        return invoke(native, call, args...);
    }

    template <typename T, typename... Args>
    std::optional<T> read(std::uint64_t native, const Args&... args) const noexcept
    {
        vise::NativeCall call;
        if (!invoke(native, call, args...) || !call.ctx.return_count)
            return std::nullopt;
        return vise::game::NativeInvoker::read_return<T>(call);
    }

private:
    template <typename... Args>
    bool invoke(std::uint64_t native, vise::NativeCall& call, const Args&... args) const noexcept
    {
        return (vise::game::NativeInvoker::push_arg(call, args) && ...) && host.invoke_native(native, call) == VISE_OK;
    }

    vise::Host host;
};

}
