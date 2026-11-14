#pragma once

#include <geometry/shared_utils/concepts/numeric.hpp>
#include <geometry/shared_utils/type_traits/bind_template_params.hpp>

namespace geometry::shared_utils::detail::numeric_transformations {
    template<typename From, typename To>
    concept UniformInitializableFrom = requires {
        { To{std::declval<From>()} };
    };
}

using namespace geometry::shared_utils::detail::numeric_transformations;

namespace geometry::shared_utils {
    template<typename From, typename To>
    concept NumericUniformInitializableFrom = Numeric<From> && Numeric<To> && UniformInitializableFrom<From, To>;

    template<typename From, typename To>
    concept NumericImplicitlyConvertibleTo = NumericUniformInitializableFrom<From, To> && std::convertible_to<From, To>;

    template<typename From, typename To>
    concept NumericExplicitlyConvertibleTo = NumericUniformInitializableFrom<From, To> && !std::convertible_to<From, To>;
}

namespace geometry::shared_utils::detail::numeric_transformations {
    template<typename To, typename From>
        struct NumericExplicitlyConvertibleToTypeTrait {
        static constexpr bool value = NumericExplicitlyConvertibleTo<From, To>;
    };
}

namespace geometry::shared_utils {
    template<typename To, typename... From>
    concept AnyNumericExplicitlyConvertibleTo = AnyTupleElementSatisfy<
        std::tuple<From...>,
        BindTemplateParams<NumericExplicitlyConvertibleToTypeTrait, To>::template type
    >;
}
