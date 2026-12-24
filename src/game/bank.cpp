#include "game/bank.hpp"

#include <algorithm>

namespace casino {

std::string dollars(std::int64_t amount)
{
    auto text = std::to_string(amount);
    for (auto at = static_cast<int>(text.size()) - 3; at > 0; at -= 3)
        text.insert(static_cast<std::size_t>(at), ",");
    return "$" + text;
}

void Bank::log(const std::string& message) const
{
    host.log(VISE_LOG_INFO, "DiamondCasino: " + message);
}

std::optional<std::int64_t> Bank::ask(Call& call, vise::NativeCall& values) const
{
    if (!call.id && host.resolve_native_name(call.name, &call.id) != VISE_OK)
        call.id = 0;
    if (!call.id || host.invoke_native(call.id, values) != VISE_OK || !values.ctx.return_count)
        return std::nullopt;
    const auto result = values.return_i64();
    return result < 0 ? std::nullopt : std::optional(result);
}

void Bank::change(std::int64_t amount, std::uint64_t now)
{
    if (shown)
        *shown += amount;
    next_read = now + 1000;
}

void Bank::update(std::uint64_t now)
{
    if (owed > 0 && now >= next_payment) {
        vise::NativeCall call;
        call.push_i64(owed);
        const auto booked = ask(credit, call).value_or(0);
        next_payment = now + 1000;
        if (booked > 0) {
            owed -= booked;
            change(booked, now);
            log("paid out " + dollars(booked) + (owed ? ", still owes " + dollars(owed) : ""));
        }
    }
    if (now < next_read)
        return;
    constexpr std::uint32_t bank_account = 0x545AA73A;
    vise::NativeCall call;
    call.push_u32(bank_account);
    call.push_i64(0);
    shown = ask(read, call);
    next_read = now + 500;
}

Bank::Answer Bank::withdraw(std::int64_t amount, std::uint64_t now)
{
    vise::NativeCall call;
    call.push_i64(amount);
    const auto taken = ask(debit, call);
    if (!taken)
        return Answer::busy;
    if (*taken != amount)
        return Answer::refused;
    change(-amount, now);
    totals.bet += amount;
    totals.net -= amount;
    log("took a bet of " + dollars(amount));
    return Answer::paid;
}

void Bank::settle(std::int64_t stake, std::int64_t payout)
{
    if (payout <= 0)
        return;
    owed += payout;
    next_payment = 0;
    totals.net += payout;
    totals.best_win = std::max(totals.best_win, payout - stake);
}

void Bank::forget()
{
    if (owed > 0)
        log("dropped a payout of " + dollars(owed) + " from before the save was loaded");
    owed = 0;
    next_read = 0;
    shown.reset();
}

}
