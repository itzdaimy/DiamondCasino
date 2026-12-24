#pragma once

#include <cstdint>
#include <optional>

namespace casino {

class Crash {
public:
    static constexpr std::int64_t limit = 100'000;

    static std::int64_t point_for(double luck);
    static double growth(double seconds);

    Crash(std::int64_t bet, std::int64_t point) : bet(bet), point(point) {}

    void advance(std::uint64_t milliseconds);
    void cash_out();

    bool over() const { return crashed; }
    std::optional<std::int64_t> cashed_at() const { return cashed; }
    bool settled() const { return crashed || cashed; }
    std::int64_t stake() const { return bet; }
    std::int64_t payout() const { return cashed ? bet * *cashed / 100 : 0; }
    std::int64_t multiplier() const { return current; }
    double seconds() const;

private:
    std::int64_t bet;
    std::int64_t point;
    std::int64_t current = 100;
    std::uint64_t elapsed = 0;
    std::optional<std::int64_t> cashed;
    bool crashed = false;
};

}
