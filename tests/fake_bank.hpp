#pragma once

#include <vise.hpp>

#include <cstdint>
#include <string_view>

struct FakeBank {
    std::int64_t balance = 48'250;
    std::int64_t visible = 48'250;
    std::uint64_t now = 0;
    std::uint64_t booked_at = 0;
    int fail_every = 0;
    int calls = 0;
    vise_host_api_v1 api{};

    FakeBank()
    {
        api.size = sizeof(api);
        api.abi_major = VISE_ABI_MAJOR;
        api.abi_minor = VISE_ABI_MINOR;
        api.ctx = this;
        api.resolve_native_name = [](void*, vise_str_view_t name, std::uint64_t* id) -> vise_status_t {
            const auto text = vise::view(name);
            *id = text == "VISE::_ADD_CASH" ? 1 : text == "VISE::_BANK_DEBIT" ? 2 : text == "VISE::_BANK_CREDIT" ? 3 : 0;
            return *id ? VISE_OK : VISE_ERR_NOT_FOUND;
        };
        api.invoke_native = [](void* self, std::uint64_t id, vise_native_ctx_v1* call) -> vise_status_t {
            return static_cast<FakeBank*>(self)->answer(id, *call);
        };
    }

    vise_status_t answer(std::uint64_t id, vise_native_ctx_v1& call)
    {
        std::int64_t result = -1;
        if (now >= booked_at)
            visible = balance;
        const bool failing = fail_every && ++calls % fail_every == 0;
        if (id == 1) {
            result = visible;
        } else if (const auto amount = static_cast<std::int64_t>(call.args[0]); failing || (id == 2 && now < booked_at)) {
            result = -1;
        } else if (id == 2) {
            result = balance >= amount ? amount : 0;
            balance -= result;
            booked_at = now + 90;
        } else {
            result = amount;
            balance += amount;
        }
        call.returns[0] = static_cast<std::uint64_t>(result);
        call.return_count = 1;
        return VISE_OK;
    }
};
