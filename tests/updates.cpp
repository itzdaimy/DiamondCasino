#include "fake_bank.hpp"
#include "screens/casino.hpp"

#include <cstdio>
#include <cstdlib>
#include <filesystem>

using namespace casino;
using gta6mods::State;
using Stage = Updates::Stage;

namespace {

void expect(bool good, const char* what)
{
    if (good)
        return;
    std::printf("failed: %s\n", what);
    std::exit(1);
}

gta6mods::Status answer(State state, const char* version, int progress = 0)
{
    gta6mods::Status found;
    found.state = state;
    found.can_install = true;
    found.progress = progress;
    std::snprintf(found.version, sizeof(found.version), "%s", version);
    std::snprintf(found.error, sizeof(found.error), "no response from gta6mods.site");
    std::snprintf(found.changelog, sizeof(found.changelog), "Added\n\n- Mines\r\nIt\u2019s faster");
    return found;
}

}

int main()
{
    const auto file = std::filesystem::temp_directory_path() / "DiamondCasino-test.ini";
    std::filesystem::remove(file);
    FakeBank fake;
    const vise::Host host(&fake.api);
    Bank bank(host);
    const auto session = [&](Settings& settings) { return Updates(host, "0.3.0", "1.0.2.1", settings); };

    {
        Settings settings(file);
        auto updates = session(settings);
        updates.follow(answer(State::failed, ""));
        expect(updates.stage() == Stage::none && !updates.ask(), "a failed check stays quiet");
        updates.follow(answer(State::available, "0.4.0"));
        expect(updates.changes() == std::vector<std::string>{"Mines", "It's faster"}, "the changes are readable");
        expect(updates.unseen(), "a new version puts a dot on the icon");
        Casino casino(updates, settings);
        casino.open();
        expect(!updates.unseen(), "the dot goes away once you have seen it");
        casino.press(Button::back, bank, 0);
        expect(updates.waiting() && !updates.ask(), "later asks once per session");
        for (int i = 0; i < 5; ++i)
            casino.press(Button::down, bank, 0);
        casino.press(Button::select, bank, 0);
        casino.press(Button::select, bank, 0);
        expect(updates.stage() == Stage::loading, "the lobby button leads to the update");
    }
    {
        Settings settings(file);
        auto updates = session(settings);
        updates.follow(answer(State::available, "0.4.0"));
        updates.install();
        updates.follow(answer(State::downloading, "0.4.0", 40));
        expect(updates.progress() == 40, "the download shows its progress");
        updates.follow(answer(State::available, "0.4.0"));
        expect(updates.stage() == Stage::offered, "a cancelled download can start again");
        updates.install();
        updates.follow(answer(State::failed, "0.4.0"));
        expect(updates.stage() == Stage::failed && updates.problem() == "No response from gta6mods.site.", "a failure says why");
        updates.install();
        updates.follow(answer(State::available, "0.4.1"));
        expect(updates.stage() == Stage::loading && updates.latest() == "0.4.1", "trying again gets the newest version");
        updates.follow(answer(State::ready, "0.4.1", 100));
        expect(updates.stage() == Stage::installed && !updates.waiting(), "the update is installed");
    }
    {
        Settings settings(file);
        auto updates = session(settings);
        updates.follow(answer(State::available, "0.4.0"));
        updates.skip();
        expect(!updates.ask(), "a skipped version stays quiet");
    }
    {
        Settings settings(file);
        auto updates = session(settings);
        updates.follow(answer(State::available, "0.4.0"));
        expect(!updates.ask() && !updates.waiting(), "a skipped version is remembered");
        updates.follow(answer(State::checking, ""));
        auto other = answer(State::available, "0.5.0");
        std::snprintf(other.game_version, sizeof(other.game_version), "1.0.3.0");
        updates.follow(other);
        expect(updates.stage() == Stage::none, "another game build is not offered");
        updates.follow(answer(State::checking, ""));
        updates.follow(answer(State::available, "0.5.0"));
        expect(updates.ask(), "a newer version asks again");
    }
    {
        Settings settings(file);
        MinesTable first(settings);
        bank.update(0);
        for (auto button : {Button::up, Button::right, Button::up, Button::right, Button::select, Button::select})
            first.press(button, bank, 0);
        for (std::uint64_t now = 0; now < 200; now += 16) {
            bank.update(now);
            first.update(bank, now);
        }
        expect(first.playing() && first.current()->stake() == 1000, "a round with another bet");
        const Settings later(file);
        expect(later.number(L"bet_mines", 0) == 1000 && later.number(L"mines", 0) == 5, "the last bet is remembered");
        expect(later.number(L"bet_slots", 0) == 0 && later.updates() && later.skipped() == "0.4.0", "the other settings stay");
    }
    std::filesystem::remove(file);
    std::puts("updates: ok");
}
