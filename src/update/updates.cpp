#include "update/updates.hpp"

#include <algorithm>
#include <array>
#include <string_view>
#include <utility>

namespace casino {

using gta6mods::State;

namespace {

bool readable(std::string_view version)
{
    return !version.empty() && version.find_first_not_of("0123456789.") == std::string_view::npos;
}

std::string plain(std::string line)
{
    constexpr std::array<std::pair<std::string_view, std::string_view>, 4> simpler = {{
        {"\u2019", "'"}, {"\u2013", "-"}, {"\u2026", "..."}, {"\u2192", ">"}}};
    for (const auto& [fancy, simple] : simpler)
        for (auto at = line.find(fancy); at != std::string::npos; at = line.find(fancy, at + simple.size()))
            line.replace(at, fancy.size(), simple);
    std::erase_if(line, [](char letter) { return letter < ' ' || letter > '~'; });
    line.erase(0, line.find_first_not_of("-*# "));
    line.erase(line.find_last_not_of(' ') + 1);
    return line;
}

std::vector<std::string> split_changes(std::string_view changelog)
{
    constexpr std::array<std::string_view, 6> headings = {"Added", "Changed", "Deprecated", "Removed", "Fixed", "Security"};
    std::vector<std::string> changes;
    while (!changelog.empty() && changes.size() < 5) {
        const auto end = std::min(changelog.find('\n'), changelog.size());
        auto line = plain(std::string(changelog.substr(0, end)));
        changelog.remove_prefix(std::min(end + 1, changelog.size()));
        if (!line.empty() && std::ranges::find(headings, line) == headings.end())
            changes.push_back(std::move(line));
    }
    return changes;
}

std::string sentence(std::string text)
{
    if (text.empty())
        return "Something went wrong.";
    if (text[0] >= 'a' && text[0] <= 'z')
        text[0] = static_cast<char>(text[0] - 'a' + 'A');
    return text + ".";
}

}

Updates::Updates(vise::Host host, std::string version, std::string game_build, Settings& settings)
    : host(host), version(std::move(version)), game_build(std::move(game_build)), settings(settings)
{
}

void Updates::log(const std::string& message, vise_log_level_t level) const
{
    host.log(level, "DiamondCasino: " + message);
}

void Updates::poll()
{
    if (!settings.updates())
        return;
    if (!sdk) {
        sdk.emplace(mod, version.c_str());
        sdk->check();
    }
    follow(sdk->status());
}

void Updates::follow(const gta6mods::Status& found)
{
    if (found.state == state && found.progress == percent)
        return;
    const auto before = std::exchange(state, found.state);
    percent = found.progress;
    switch (found.state) {
    case State::current:
        step = Stage::none;
        log("up to date");
        break;
    case State::available:
        if (before == State::downloading) {
            step = Stage::offered;
            log("update download cancelled");
        } else if (const bool again = std::exchange(retrying, false); offer(found) && again) {
            install();
        }
        break;
    case State::ready:
        next = found.version;
        step = Stage::installed;
        log("installed " + next + ", restart the game to use it");
        break;
    case State::failed:
        fail(found);
        break;
    default:
        break;
    }
}

bool Updates::offer(const gta6mods::Status& found)
{
    step = Stage::none;
    next = found.version;
    if (!readable(next)) {
        log("an update was ignored, its version could not be read", VISE_LOG_WARN);
        return false;
    }
    if (found.game_version[0] && game_build != found.game_version) {
        log("update " + next + " is for another game build, not offered");
        return false;
    }
    step = Stage::offered;
    can_install = found.can_install != 0;
    news = split_changes(found.changelog);
    log("update " + next + (can_install ? " is available" : " is available on the mod page only"));
    return true;
}

void Updates::fail(const gta6mods::Status& found)
{
    retrying = false;
    if (step != Stage::loading) {
        log(std::string("update check failed, ") + found.error, VISE_LOG_WARN);
        return;
    }
    step = Stage::failed;
    reason = sentence(found.error);
    log("update " + next + " was not installed, " + found.error, VISE_LOG_WARN);
}

bool Updates::unseen() const
{
    return !asked && (waiting() || step == Stage::installed);
}

bool Updates::ask()
{
    const bool asking = unseen();
    asked = asked || asking;
    return asking;
}

bool Updates::waiting() const
{
    return (step == Stage::offered || step == Stage::failed) && next != settings.skipped();
}

void Updates::install()
{
    if (!can_install || (step != Stage::offered && step != Stage::failed))
        return;
    retrying = step == Stage::failed;
    state = retrying ? State::checking : State::downloading;
    step = Stage::loading;
    percent = 0;
    if (!sdk)
        return;
    if (retrying)
        sdk->check();
    else
        sdk->install();
}

void Updates::cancel()
{
    retrying = false;
    if (sdk)
        sdk->cancel();
}

}
