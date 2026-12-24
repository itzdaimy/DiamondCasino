#pragma once

#include <filesystem>
#include <string>

namespace casino {

class Settings {
public:
    explicit Settings(std::filesystem::path file);
    static std::filesystem::path place();

    bool updates() const { return check; }
    const std::string& skipped() const { return skip; }
    void set_skipped(const std::string& version);
    int number(const wchar_t* key, int fallback) const;
    void remember(const wchar_t* key, int value) const;

private:
    void write(const wchar_t* key, const std::wstring& value) const;

    std::filesystem::path file;
    std::string skip;
    bool check = true;
};

}
