#pragma once

#include "phone/buttons.hpp"

#include <array>
#include <cstdint>
#include <optional>
#include <span>

#include <windows.h>

namespace casino {

std::optional<Held> decode_dualsense(std::span<const std::uint8_t> report);

class DualSense {
public:
    DualSense() = default;
    ~DualSense() { close(); }
    DualSense(const DualSense&) = delete;
    DualSense& operator=(const DualSense&) = delete;

    Held poll(std::uint64_t now);
    bool connected() const { return device != INVALID_HANDLE_VALUE; }
    void close();

private:
    HANDLE device = INVALID_HANDLE_VALUE;
    OVERLAPPED request{};
    std::array<std::uint8_t, 78> report{};
    Held latest{};
    bool pending = false;
    std::uint64_t last_report = 0;
    std::uint64_t retry_at = 0;
};

}
