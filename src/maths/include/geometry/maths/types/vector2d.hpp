#pragma once

#include <geometry/shared_utils/concepts/numeric.hpp>
#include <geometry/shared_utils/concepts/numeric_transformations.hpp>

using namespace geometry::shared_utils;

namespace geometry::maths::types {
    template<Numeric T = double>
    struct Vector2D final {
        T x{};
        T y{};

        constexpr Vector2D() noexcept(std::is_nothrow_default_constructible_v<T>) = default;
        constexpr Vector2D(const Vector2D& rhs) noexcept(std::is_nothrow_copy_constructible_v<T>) = default;
        constexpr Vector2D(Vector2D&& rhs) noexcept(std::is_nothrow_move_constructible_v<T>) = default;
        constexpr auto operator<=>(const Vector2D&) const = default;

        template<NumericUniformInitializableFrom<T> U, NumericUniformInitializableFrom<T> V>
        constexpr explicit(AnyNumericExplicitlyConvertibleTo<T, U, V>) Vector2D(U&& x, V&& y) noexcept(
            std::is_nothrow_constructible_v<T, U> && std::is_nothrow_constructible_v<T, V>
        ) : x{std::forward<U>(x)}, y{std::forward<V>(y)} {}

        template <NumericUniformInitializableFrom<T> U>
        constexpr explicit(NumericExplicitlyConvertibleTo<U, T>) Vector2D(const Vector2D<U>& rhs) noexcept(
            std::is_nothrow_constructible_v<T, const U&>
        ) : x{rhs.x}, y{rhs.y} {}

        template <NumericUniformInitializableFrom<T> U>
        constexpr explicit(NumericExplicitlyConvertibleTo<U, T>) Vector2D(Vector2D<U>&& rhs) noexcept(
            std::is_nothrow_constructible_v<T, U&&>
        ) : x{std::move(rhs.x)}, y{std::move(rhs.y)} {}

        constexpr Vector2D& operator+=(const Vector2D& rhs)
            noexcept(noexcept(x += rhs.x)) {
            x += rhs.x;
            y += rhs.y;
            return *this;
        }
    };
}
