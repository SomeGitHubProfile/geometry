#pragma once

#include <functional>
#include <span>
#include <string>

#include <geometry/maths/types/point2d.hpp>

namespace geometry::presentation {
    class ConvexHullView {
    public:
        using PointAddedHandler = std::function<void(maths::types::Point2D<>)>;
        using ActionHandler = std::function<void()>;

        virtual ~ConvexHullView() = default;

        virtual void set_point_added_handler(PointAddedHandler handler) = 0;
        virtual void set_compute_requested_handler(ActionHandler handler) = 0;
        virtual void set_clear_requested_handler(ActionHandler handler) = 0;
        virtual void set_toggle_compute_on_point_added_requested_handler(ActionHandler handler) = 0;

        virtual void display_points(std::span<const maths::types::Point2D<>> points) = 0;
        virtual void display_hull(std::span<const maths::types::Point2D<>> hull) = 0;
        virtual void display_compute_on_point_added_state(bool state) = 0;
        virtual void display_status(std::string status) = 0;
    };
}
