#pragma once

#include "draw/canvas.hpp"

#include <optional>
#include <string>

namespace casino {

class Ui {
public:
    static std::optional<Ui> connect();

    std::optional<Texture> upload(const char* name, const Picture& picture) const;
    std::uint32_t add_app(const char* name, const char* label, std::uint64_t icon) const;
    bool launched(std::uint32_t app) const;
    bool focused(std::uint32_t app) const;
    bool phone_open() const;
    std::optional<std::uint64_t> save() const;
    void claim_phone(std::uint32_t app, bool claimed) const;
    vise_status_t font(const vise_gameui_atlas*& atlas, std::string& reason) const;

private:
    vise_gameui_api_v1 api{};
};

}
