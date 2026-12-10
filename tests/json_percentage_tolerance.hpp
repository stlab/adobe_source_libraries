#pragma once

#include <algorithm>
#include <cmath>

/// Returns whether the values differ by at most the given percentage of the smaller magnitude.
inline bool close_percent(double left, double right, double percentage) {
    const double scale = std::min(std::abs(left), std::abs(right));
    return std::abs(left - right) <= scale * (percentage / 100.0);
}
