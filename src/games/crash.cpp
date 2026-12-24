#include "games/crash.hpp"

#include <algorithm>
#include <cmath>

namespace casino {

std::int64_t Crash::point_for(double luck)
{
    const double point = 97 / std::max(luck, 1e-6);
    return std::clamp(static_cast<std::int64_t>(point), std::int64_t{100}, limit);
}

double Crash::growth(double seconds)
{
    return std::exp(0.2 * seconds);
}

void Crash::advance(std::uint64_t milliseconds)
{
    if (crashed)
        return;
    elapsed += milliseconds;
    const auto reached = static_cast<std::int64_t>(growth(static_cast<double>(elapsed) / 1000) * 100);
    current = std::min(reached, point);
    if (current >= limit)
        cash_out();
    crashed = reached > point;
}

void Crash::cash_out()
{
    if (!settled())
        cashed = current;
}

double Crash::seconds() const
{
    return crashed ? std::log(static_cast<double>(point) / 100) / 0.2 : static_cast<double>(elapsed) / 1000;
}

}
