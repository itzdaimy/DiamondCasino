#pragma once

#include "game/stats.hpp"

#include <vise.hpp>

#include <cstdint>
#include <optional>
#include <string>

namespace casino {

std::string dollars(std::int64_t amount);

class Bank {
public:
    enum class Answer : std::uint8_t { paid, refused, busy };

    explicit Bank(vise::Host host) : host(host) {}

    void update(std::uint64_t now);
    Answer withdraw(std::int64_t amount, std::uint64_t now);
    void settle(std::int64_t stake, std::int64_t payout);
    void forget();

    Stats& stats() { return totals; }
    const Stats& stats() const { return totals; }
    std::optional<std::int64_t> balance() const { return shown; }
    bool owes() const { return owed > 0; }
    bool covers(std::int64_t amount) const { return shown && *shown >= amount; }

private:
    struct Call {
        const char* name;
        std::uint64_t id = 0;
    };

    std::optional<std::int64_t> ask(Call& call, vise::NativeCall& values) const;
    void change(std::int64_t amount, std::uint64_t now);
    void log(const std::string& message) const;

    vise::Host host;
    Call read{"VISE::_ADD_CASH"};
    Call debit{"VISE::_BANK_DEBIT"};
    Call credit{"VISE::_BANK_CREDIT"};
    Stats totals;
    std::optional<std::int64_t> shown;
    std::int64_t owed = 0;
    std::uint64_t next_read = 0;
    std::uint64_t next_payment = 0;
};

}
