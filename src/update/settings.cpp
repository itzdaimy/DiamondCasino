#include "update/settings.hpp"

#include <utility>

#include <windows.h>

namespace casino {

namespace {

constexpr wchar_t section[] = L"DiamondCasino";

}

std::filesystem::path Settings::place()
{
    static const wchar_t here = 0;
    HMODULE plugin = nullptr;
    if (!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT, &here, &plugin))
        return {};
    std::wstring name(32768, L'\0');
    const auto length = GetModuleFileNameW(plugin, name.data(), static_cast<DWORD>(name.size()));
    if (!length || length >= name.size())
        return {};
    name.resize(length);
    auto folder = std::filesystem::path(name).parent_path();
    if (folder.filename() == L".vise-hot")
        folder = folder.parent_path();
    return folder / L"DiamondCasino.ini";
}

Settings::Settings(std::filesystem::path place) : file(std::move(place))
{
    if (file.empty())
        return;
    std::error_code error;
    if (!std::filesystem::exists(file, error))
        write(L"updates", L"1");
    check = GetPrivateProfileIntW(section, L"updates", 1, file.c_str()) != 0;
    wchar_t version[64]{};
    GetPrivateProfileStringW(section, L"skip_update", L"", version, 64, file.c_str());
    for (const wchar_t* letter = version; *letter; ++letter)
        skip += static_cast<char>(*letter);
}

void Settings::set_skipped(const std::string& version)
{
    skip = version;
    write(L"skip_update", std::wstring(version.begin(), version.end()));
}

int Settings::number(const wchar_t* key, int fallback) const
{
    return file.empty() ? fallback : static_cast<int>(GetPrivateProfileIntW(section, key, fallback, file.c_str()));
}

void Settings::remember(const wchar_t* key, int value) const
{
    if (number(key, -1) != value)
        write(key, std::to_wstring(value));
}

void Settings::write(const wchar_t* key, const std::wstring& value) const
{
    if (!file.empty())
        WritePrivateProfileStringW(section, key, value.c_str(), file.c_str());
}

}
