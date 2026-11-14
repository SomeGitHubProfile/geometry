#pragma once

#include <QCheckBox>

#include <geometry/presentation/convex_hull_view.hpp>

class QLabel;
class QPushButton;

namespace geometry::ui::convex_hull_widget {
    class ConvexHullCanvas;

    class ConvexHullWidget final : public QWidget, public presentation::ConvexHullView {
        ConvexHullCanvas* canvas_;
        QCheckBox* compute_on_point_added_checkbox_;
        QLabel* status_label_;

        PointAddedHandler point_added_handler_;
        ActionHandler compute_requested_handler_;
        ActionHandler clear_requested_handler_;
        ActionHandler toggle_compute_on_point_added_requested_handler_;
    public:
        explicit ConvexHullWidget(QWidget* parent = nullptr);

        void set_point_added_handler(PointAddedHandler handler) override;
        void set_compute_requested_handler(ActionHandler handler) override;
        void set_clear_requested_handler(ActionHandler handler) override;
        void set_toggle_compute_on_point_added_requested_handler(ActionHandler handler) override;

        void display_points(std::span<const maths::types::Point2D<>> points) override;
        void display_hull(std::span<const maths::types::Point2D<>> hull) override;
        void display_compute_on_point_added_state(bool state) override;
        void display_status(std::string status) override;
    };
}
