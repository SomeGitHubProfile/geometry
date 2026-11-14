#pragma once

#include <vector>

#include <geometry/application/convex_hull_use_case.hpp>
#include <geometry/presentation/convex_hull_view.hpp>

namespace geometry::presentation {
    class ConvexHullPresenter final {
        ConvexHullView& view_;
        const application::ConvexHullUseCase& use_case_;

        std::vector<maths::types::Point2D<>> points_;
        std::vector<maths::types::Point2D<>> convex_hull_;
        bool actual_convex_hull = true;
        bool compute_on_point_added_ = false;

    public:
        ConvexHullPresenter(
            ConvexHullView& view,
            const application::ConvexHullUseCase& use_case
        );

        ~ConvexHullPresenter();

        ConvexHullPresenter(const ConvexHullPresenter&) = delete;
        ConvexHullPresenter& operator=(const ConvexHullPresenter&) = delete;

        ConvexHullPresenter(ConvexHullPresenter&&) = delete;
        ConvexHullPresenter& operator=(ConvexHullPresenter&&) = delete;

    private:
        void on_point_added(maths::types::Point2D<> point);
        void on_compute_requested();
        void on_clear_requested();
        void on_toggle_compute_on_point_added_requested();
    };
}
