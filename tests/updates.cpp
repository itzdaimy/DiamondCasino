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
    const auto session = [&] { return Updates(host, "0.3.0", "1.0.2.1", Settings(file)); };

    {
        auto updates = session();
        updates.follow(answer(State::failed, ""));
        expect(updates.stage() == Stage::none && !updates.ask(), "a failed check stays quiet");
        updates.follow(answer(State::available, "0.4.0"));
        expect(updates.changes() == std::vector<std::string>{"Mines", "It's faster"}, "the changes are readable");
        Casino casino(updates);
        casino.open();
        casino.press(Button::back, bank, 0);
        expect(updates.waiting() && !updates.ask(), "later asks once per session");
        for (int i = 0; i < 3; ++i)
            casino.press(Button::down, bank, 0);
        casino.press(Button::select, bank, 0);
        casino.press(Button::select, bank, 0);
        expect(updates.stage() == Stage::loading, "the lobby button leads to the update");
    }
    {
        auto updates = session();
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
        auto updates = session();
        updates.follow(answer(State::available, "0.4.0"));
        updates.skip();
        expect(!updates.ask(), "a skipped version stays quiet");
    }
    {
        auto updates = session();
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
    std::filesystem::remove(file);
    std::puts("updates: ok");
}
