#pragma once

#include <bitset>
#include <cstdint>
#include <optional>
#include <random>

namespace casino {

class Mines {
public:
    static constexpr int tiles = 25;
    static constexpr std::int64_t limit = 100'000;
    using Field = std::bitset<tiles>;

    static Field scatter(int mines, std::random_device& random);
    static std::int64_t multiplier_for(int mines, int opened);

    Mines(std::int64_t bet, const Field& mines) : bet(bet), mines(mines) {}

    void open(int tile);
    void cash_out();

    bool over() const { return hit || cashed; }
    bool lost() const { return hit.has_value(); }
    bool can_cash_out() const { return !over() && opened.any(); }
    bool is_open(int tile) const { return opened[tile]; }
    bool is_mine(int tile) const { return mines[tile]; }
    std::optional<int> hit_at() const { return hit; }
    std::int64_t multiplier() const { return multiplier_for(count(), found()); }
    std::int64_t next_multiplier() const { return multiplier_for(count(), found() + 1); }
    std::int64_t stake() const { return bet; }
    std::int64_t worth() const { return bet * multiplier() / 100; }
    std::int64_t payout() const { return cashed ? worth() : 0; }

private:
    int count() const { return static_cast<int>(mines.count()); }
    int found() const { return static_cast<int>(opened.count()); }

    std::int64_t bet;
    Field mines;
    Field opened;
    std::optional<int> hit;
    bool cashed = false;
};

}
