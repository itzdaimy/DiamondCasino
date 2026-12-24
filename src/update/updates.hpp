#pragma once

#include "update/settings.hpp"

#include <gta6mods.hpp>
#include <vise.hpp>

#include <cstdint>
#include <optional>
#include <string>
#include <vector>

namespace casino {

class Updates {
public:
    enum class Stage : std::uint8_t { none, offered, loading, failed, installed };

    static constexpr std::uint32_t mod = 12;

    Updates(vise::Host host, std::string version, std::string game_build, Settings& settings);

    void poll();
    void follow(const gta6mods::Status& found);

    bool unseen() const;
    bool ask();
    bool waiting() const;
    void install();
    void cancel();
    void skip() { settings.set_skipped(next); }

    Stage stage() const { return step; }
    int progress() const { return percent; }
    bool installable() const { return can_install; }
    const std::string& current() const { return version; }
    const std::string& latest() const { return next; }
    const std::string& problem() const { return reason; }
    const std::vector<std::string>& changes() const { return news; }

private:
    bool offer(const gta6mods::Status& found);
    void fail(const gta6mods::Status& found);
    void log(const std::string& message, vise_log_level_t level = VISE_LOG_INFO) const;

    vise::Host host;
    std::string version;
    std::string game_build;
    Settings& settings;
    std::optional<gta6mods::Updater> sdk;
    gta6mods::State state = gta6mods::State::idle;
    Stage step = Stage::none;
    int percent = 0;
    bool can_install = false;
    bool retrying = false;
    bool asked = false;
    std::string next;
    std::string reason;
    std::vector<std::string> news;
};

}
