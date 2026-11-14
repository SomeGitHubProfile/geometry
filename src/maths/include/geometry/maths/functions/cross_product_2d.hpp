#pragma once

#include <geometry/maths/types/point2d.hpp>

namespace geometry::maths::functions {
    [[nodiscard]] inline long double cross_product_2d(
        const types::Point2D<>& origin,
        const types::Point2D<>& first,
        const types::Point2D<>& second
    ) noexcept {
        const auto first_x = static_cast<long double>(first.x) - origin.x;
        const auto first_y = static_cast<long double>(first.y) - origin.y;
        const auto second_x = static_cast<long double>(second.x) - origin.x;
        const auto second_y = static_cast<long double>(second.y) - origin.y;
        return first_x * second_y - first_y * second_x;
    }
}
