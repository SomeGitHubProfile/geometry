#pragma once

#include <geometry/shared_utils/concepts/binary_result.hpp>
#include <geometry/shared_utils/concepts/numeric.hpp>

using namespace  geometry::shared_utils;

namespace geometry::maths::types {
    template<Numeric T = double>
    struct Point2D final {
        T x{};
        T y{};

        constexpr Point2D() noexcept = default;

        template<Numeric U, Numeric V>
        constexpr Point2D(U x, V y) noexcept : x{x}, y{y} {}

        template<Numeric U>
        constexpr Point2D(const Point2D<U>& rhs) noexcept
            : x{static_cast<T>(rhs.x)}
            , y{static_cast<T>(rhs.y)}
        {}

        friend constexpr auto operator<=>(const Point2D& lhs, const Point2D& rhs) noexcept = default;

        template<Numeric U>
        constexpr Point2D& operator+=(const Point2D<U>& rhs) noexcept {
            x += static_cast<T>(rhs.x);
            y += static_cast<T>(rhs.y);
            return *this;
        }

        template<Numeric U>
        constexpr Point2D& operator-=(const Point2D<U>& rhs) noexcept {
            x -= static_cast<T>(rhs.x);
            y -= static_cast<T>(rhs.y);
            return *this;
        }

        constexpr Point2D& operator*=(const Numeric auto scalar) noexcept {
            x *= scalar;
            y *= scalar;
            return *this;
        }

        constexpr Point2D& operator/=(const Numeric auto scalar) noexcept {
            x /= scalar;
            y /= scalar;
            return *this;
        }

        template<Numeric U>
        constexpr Point2D operator+(const Point2D<U>& rhs) const noexcept {
            return {x + rhs.x, y + rhs.y};
        }

        template<Numeric U>
        constexpr Point2D operator-(const Point2D<U>& rhs) const noexcept {
            return {x - rhs.x, y - rhs.y};
        }

        constexpr Point2D operator-() const noexcept {
            return {-x, -y};
        }

        template<Numeric Scalar>
        friend constexpr auto operator*(const Point2D& lhs, const Scalar scalar) noexcept {
            using ResultType = MultiplicationResultOf<T, Scalar>;
            return Point2D<ResultType>(lhs) *= static_cast<ResultType>(scalar);
        }

        template<Numeric Scalar>
        friend constexpr auto operator/(const Point2D& lhs, const Scalar scalar) noexcept {
            using ResultType = DivisionResultOf<T, Scalar>;
            return Point2D<ResultType>(lhs) /= static_cast<ResultType>(scalar);
        }
    };
}



// [[nodiscard]] constexpr bool is_close(
//     const Point2D& rhs,
//     T atol = std::integral<T> ? T{} : std::numeric_limits<T>::epsilon() * 10,
//     T rtol = std::integral<T> ? T{} : std::numeric_limits<T>::epsilon() * 10
// ) const noexcept {
//     return are_close(x, rhs.x, atol, rtol) && are_close(y, rhs.y, atol, rtol);
// }
