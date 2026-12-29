#pragma once
#include "Executor.hpp"
#include <ostream>
#include <tuple>
namespace adas {
inline bool operator==(const Pose& a, const Pose& b) noexcept {
    return std::tie(a.x, a.y, a.heading) == std::tie(b.x, b.y, b.heading);
}
inline void PrintTo(const Pose& p, std::ostream* os) {
    *os << "Pose(" << p.x << ", " << p.y << ", " << p.heading << ')';
}
}
