#include "phone/dualsense.hpp"

#include <vector>

namespace casino {

namespace {

HANDLE find_device()
{
    constexpr UINT size = sizeof(RAWINPUTDEVICELIST);
    UINT count = 0;
    if (GetRawInputDeviceList(nullptr, &count, size) != 0 || !count)
        return INVALID_HANDLE_VALUE;
    std::vector<RAWINPUTDEVICELIST> devices(count);
    const auto found = GetRawInputDeviceList(devices.data(), &count, size);
    if (found == UINT(-1))
        return INVALID_HANDLE_VALUE;
    devices.resize(found);
    for (const auto& entry : devices) {
        if (entry.dwType != RIM_TYPEHID)
            continue;
        RID_DEVICE_INFO info{};
        UINT bytes = info.cbSize = sizeof(info);
        if (GetRawInputDeviceInfoW(entry.hDevice, RIDI_DEVICEINFO, &info, &bytes) == UINT(-1))
            continue;
        const auto& hid = info.hid;
        const bool gamepad = hid.usUsagePage == 1 && hid.usUsage == 5;
        if (!gamepad || hid.dwVendorId != 0x054C || (hid.dwProductId != 0x0CE6 && hid.dwProductId != 0x0DF2))
            continue;
        wchar_t path[1024]{};
        auto length = static_cast<UINT>(std::size(path));
        if (GetRawInputDeviceInfoW(entry.hDevice, RIDI_DEVICENAME, path, &length) == UINT(-1))
            continue;
        const auto device = CreateFileW(path, GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr, OPEN_EXISTING,
                                        FILE_FLAG_OVERLAPPED, nullptr);
        if (device != INVALID_HANDLE_VALUE)
            return device;
    }
    return INVALID_HANDLE_VALUE;
}

}

std::optional<Held> decode_dualsense(std::span<const std::uint8_t> report)
{
    if (report.empty())
        return std::nullopt;
    std::size_t at = 0;
    if (report[0] == 0x31 && report.size() == 78)
        at = 9;
    else if (report[0] == 0x01 && report.size() == 64)
        at = 8;
    else if (report[0] == 0x01 && (report.size() == 10 || report.size() == 78))
        at = 5;
    else
        return std::nullopt;

    const int face = report[at];
    const int hat = face & 0x0F;
    const auto between = [&](int from, int to) { return hat >= from && hat <= to; };
    return Held{between(5, 7), between(1, 3), hat == 7 || between(0, 1), between(3, 5), (face & 0x20) != 0, (face & 0x40) != 0};
}

Held DualSense::poll(std::uint64_t now)
{
    if (!connected()) {
        if (now < retry_at)
            return {};
        device = find_device();
        if (!connected()) {
            retry_at = now + 1000;
            return {};
        }
        last_report = now;
    }
    for (int i = 0; i < 64; ++i) {
        DWORD bytes = 0;
        if (!pending) {
            request = {};
            if (!ReadFile(device, report.data(), static_cast<DWORD>(report.size()), &bytes, &request)) {
                if (GetLastError() != ERROR_IO_PENDING)
                    break;
                pending = true;
            }
        }
        if (pending) {
            if (!GetOverlappedResult(device, &request, &bytes, FALSE)) {
                if (GetLastError() == ERROR_IO_INCOMPLETE && now - last_report < 750)
                    return latest;
                break;
            }
            pending = false;
        }
        if (const auto held = decode_dualsense({report.data(), bytes})) {
            latest = *held;
            last_report = now;
        }
        if (i == 63)
            return latest;
    }
    close();
    retry_at = now + 1000;
    return {};
}

void DualSense::close()
{
    if (pending) {
        CancelIoEx(device, &request);
        DWORD bytes = 0;
        GetOverlappedResult(device, &request, &bytes, TRUE);
        pending = false;
    }
    if (connected())
        CloseHandle(device);
    device = INVALID_HANDLE_VALUE;
    latest = {};
    retry_at = 0;
}

}
