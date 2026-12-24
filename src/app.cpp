#include "app.hpp"

#include <algorithm>

namespace casino {

App::App(vise::Host host, const char* version, const char* game_build)
    : host(host), game(host), bank(host), updates(host, version, game_build, settings)
{
}

void App::log(std::string_view message, vise_log_level_t level) const
{
    host.log(level, "DiamondCasino: " + std::string(message));
}

void App::tick(std::uint64_t now)
{
    updates.poll();
    const auto ui = Ui::connect();
    if (ui) {
        prepare(*ui, now);
        watch_save(*ui);
    }
    if (state != State::closed || bank.owes())
        bank.update(now);
    if (ui)
        keep_stats(*ui, now);
    if (state == State::closing && finish_closing(now)) {
        state = State::closed;
        log("phone screen given back");
    }
    if (!ui) {
        if (state == State::open)
            close(nullptr, "VISE's phone support went away", now);
        return;
    }
    if (!app)
        return;
    watch_phone(*ui);
    if (dotted != updates.unseen()) {
        dotted = updates.unseen();
        ui->dot(app, *dotted);
    }
    if (state == State::closed && ui->launched(app)) {
        state = State::open;
        shown = false;
        used = false;
        buttons.reset();
        casino.open();
        ui->claim_phone(app, true);
        log("app opened");
    }
    if (state == State::open)
        run(*ui, now);
}

void App::prepare(const Ui& ui, std::uint64_t now)
{
    if (!font && now >= next_font_try) {
        std::string problem;
        const auto result = ui.font(font, problem);
        if (result != VISE_OK)
            font = nullptr;
        next_font_try = now + (result == VISE_ERR_NOT_FOUND ? 10'000 : 1'000);
        if (font)
            log("game font ready");
        else if (problem != font_problem)
            log("waiting for the game font: " + problem);
        font_problem = problem;
    }
    if (app || now < next_try)
        return;
    next_try = now + 2'000;
    if (!sheet)
        sheet = ui.upload("diamond_casino_sheet", draw_sheet());
    if (!icon)
        icon = ui.upload("diamond_casino_icon", draw_icon());
    if (!sheet || !icon)
        return;
    app = ui.add_app("diamond_casino", "Diamond Casino", icon->picture);
    if (app)
        log("icon added to the phone");
}

void App::watch_phone(const Ui& ui)
{
    const bool open = ui.phone_open();
    if (open != phone_was_open)
        log(open ? "phone opened" : "phone put away");
    phone_was_open = open;
    const bool focused = open && state == State::closed && ui.focused(app);
    if (focused && !was_focused)
        log("icon selected");
    was_focused = focused;
}

void App::watch_save(const Ui& ui)
{
    const auto loaded = ui.save();
    if (!loaded || save == loaded->number)
        return;
    if (save) {
        log(casino.playing() ? "a save was loaded, the round is dropped" : "a save was loaded");
        casino.drop();
        bank.forget();
    }
    save = loaded->number;
    kept = Stats::from(loaded->stats);
    bank.stats() = kept;
}

void App::keep_stats(const Ui& ui, std::uint64_t now)
{
    if (!save || bank.stats() == kept || now < next_keep)
        return;
    next_keep = now + 1000;
    if (ui.keep({*save, bank.stats().text()})) {
        kept = bank.stats();
        stats_refused = false;
    } else if (!stats_refused) {
        stats_refused = true;
        log("the stats can't be kept in this save yet");
    }
}

void App::run(const Ui& ui, std::uint64_t now)
{
    block_phone_buttons(game);
    if (!phone_was_open)
        return close(&ui, "phone put away", now);
    const auto held = controller.read(now);
    if (!held)
        buttons.reset();
    const auto button = held ? buttons.poll(*held, now) : std::nullopt;
    if (button && !used) {
        used = true;
        log("buttons work");
    }
    if (button && !casino.press(*button, bank, now))
        return close(&ui, "back", now);
    casino.update(bank, now);
    Canvas canvas(*sheet, font);
    if (canvas.can_write())
        casino.draw(canvas, bank, now);
    else
        draw_loading(canvas);
    if (!handset.draw(game, canvas.sprites(), now))
        return close(&ui, "could not draw on the phone", now);
    if (!shown && handset.visible()) {
        shown = true;
        log("showing on the phone, " + std::to_string(canvas.sprites().size()) + " pieces, buttons from " +
            (held ? controller.describe() : "nothing, the game is not in front"));
    }
}

bool App::finish_closing(std::uint64_t now)
{
    const auto held = controller.read(now).value_or(Held{});
    holding = holding && now < closed_at + 2000 && std::ranges::find(held, true) != held.end();
    const bool blocking = holding || now < closed_at + 300;
    if (blocking)
        block_phone_buttons(game);
    if (!handset.close(game, now) || blocking)
        return false;
    controller.release();
    return true;
}

void App::close(const Ui* ui, std::string_view why, std::uint64_t now)
{
    state = State::closing;
    closed_at = now;
    holding = true;
    casino.leave(bank);
    if (ui)
        ui->claim_phone(app, false);
    log("app closed: " + std::string(why));
}

}
