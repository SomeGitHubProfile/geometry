#pragma once

#include <tuple>

namespace geometry::shared_utils {
    template<typename T>
    struct AllModifiers {
        using t = T;

        using clean = std::remove_cvref_t<T>;
        using lref = std::add_lvalue_reference_t<clean>;
        using rref = std::add_rvalue_reference_t<clean>;

        using c = const clean;
        using c_lref = const lref;
        using c_rref = const rref;

        using v = volatile clean;
        using v_lref = volatile lref;
        using v_rref = volatile rref;

        using cv = const volatile clean;
        using cv_lref = const volatile lref;
        using cv_rref = const volatile rref;

        using only_lvalue = std::tuple<lref, c_lref, v_lref, cv_lref>;
        using only_rvalue = std::tuple<clean, rref, c, c_rref, v, v_rref, cv, cv_rref>;

        using without_lref = std::tuple<clean, rref, c, c_rref, v, v_rref, cv, cv_rref>;
        using without_rref = std::tuple<clean, lref, c, c_lref, v, v_lref, cv, cv_lref>;

        using all = std::tuple<clean, lref, rref, c, c_lref, c_rref, v, v_lref, v_rref, cv, cv_lref, cv_rref>;
    };
}
