#include <geometry/ui/convex_hull_widget/convex_hull_widget.hpp>

#include <vector>

#include <QMouseEvent>
#include <QPainter>
#include <QVBoxLayout>
#include <QPolygonF>
#include <QPen>
#include <QString>

#include <geometry/ui/convex_hull_widget/convex_hull_widgets_descriptors.hpp>

using geometry::maths::types::Point2D;
using PointAddedHandler = geometry::presentation::ConvexHullView::PointAddedHandler;

class geometry::ui::convex_hull_widget::ConvexHullCanvas final : public QWidget {
    std::vector<Point2D<>> points_;
    std::vector<Point2D<>> hull_;

    PointAddedHandler point_added_handler_;

public:
    explicit ConvexHullCanvas(QWidget* parent = nullptr) : QWidget{parent} {
        setMinimumSize(400, 300);
        setMouseTracking(false);
    }

protected:
    void paintEvent(QPaintEvent*) override {
        QPainter painter{this};
        painter.setRenderHint(QPainter::Antialiasing);

        painter.fillRect(rect(), palette().base());

        QPolygonF polygon;
        for (const auto& [x, y] : hull_) {
            polygon << QPointF{x, y};
        }

        QPen hull_pen{palette().highlight().color()};
        hull_pen.setWidthF(2.0);
        painter.setPen(hull_pen);
        painter.setBrush(Qt::NoBrush);

        if (polygon.size() >= 3) {
            painter.drawPolygon(polygon);
        } else if (polygon.size() == 2) {
            painter.drawLine(polygon.at(0), polygon.at(1));
        }

        painter.setPen(palette().text().color());
        painter.setBrush(palette().text());

        for (const auto& [x, y] : points_) {
            painter.drawEllipse(QPointF{x, y}, 4.0, 4.0);
        }
    }

    void mousePressEvent(QMouseEvent* event) override {
        if (event->button() == Qt::LeftButton) {
            if (point_added_handler_) {
                point_added_handler_(Point2D{event->position().x(), event->position().y()});
            }

            event->accept();
            return;
        }

        QWidget::mousePressEvent(event);
    }

public:
    void set_points(std::span<const Point2D<>> points) {
        points_.assign(points.begin(), points.end());
        update();
    }

    void set_hull(std::span<const Point2D<>> hull) {
        hull_.assign(hull.begin(), hull.end());
        update();
    }

    void set_point_added_handler(PointAddedHandler handler) {
        point_added_handler_ = std::move(handler);
    }
};

geometry::ui::convex_hull_widget::ConvexHullWidget::ConvexHullWidget(QWidget* parent)
    : QWidget{parent}
    , canvas_{withName(new ConvexHullCanvas{this}, canvas_descriptor)}
    , compute_on_point_added_checkbox_{withName(new QCheckBox{"Dynamic computing", this}, compute_on_point_added_checkbox_descriptor)}
    , status_label_{withName(new QLabel{this}, status_label_descriptor)}
{
    auto* root_layout = new QVBoxLayout{this};
    auto* controls_layout = new QHBoxLayout;
    auto* compute_button = withName(new QPushButton{QStringLiteral("Compute hull"), this}, compute_button_descriptor);
    auto* clear_button = withName(new QPushButton{QStringLiteral("Clear"), this}, clear_button_descriptor);

    controls_layout->addWidget(compute_button);
    controls_layout->addWidget(clear_button);
    controls_layout->addWidget(compute_on_point_added_checkbox_);
    controls_layout->addStretch();

    root_layout->addLayout(controls_layout);
    root_layout->addWidget(canvas_, 1);
    root_layout->addWidget(status_label_);

    canvas_->set_point_added_handler(
        [this](const Point2D<> point) {
            if (point_added_handler_) {
                point_added_handler_(point);
            }
        }
    );

    connect(
        compute_button,
        &QPushButton::clicked,
        this,
        [this] {
            if (compute_requested_handler_) {
                compute_requested_handler_();
            }
        }
    );

    connect(
        clear_button,
        &QPushButton::clicked,
        this,
        [this] {
            if (clear_requested_handler_) {
                clear_requested_handler_();
            }
        }
    );

    connect(
        compute_on_point_added_checkbox_,
        &QCheckBox::clicked,
        this,
        [this] {
            if (toggle_compute_on_point_added_requested_handler_) {
                toggle_compute_on_point_added_requested_handler_();
            }
        }
    );
}

void geometry::ui::convex_hull_widget::ConvexHullWidget::set_point_added_handler(PointAddedHandler handler) {
    point_added_handler_ = std::move(handler);
}

void geometry::ui::convex_hull_widget::ConvexHullWidget::set_compute_requested_handler(ActionHandler handler) {
    compute_requested_handler_ = std::move(handler);
}

void geometry::ui::convex_hull_widget::ConvexHullWidget::set_clear_requested_handler(ActionHandler handler) {
    clear_requested_handler_ = std::move(handler);
}

void geometry::ui::convex_hull_widget::ConvexHullWidget::set_toggle_compute_on_point_added_requested_handler(ActionHandler handler) {
    toggle_compute_on_point_added_requested_handler_ = std::move(handler);
}

void geometry::ui::convex_hull_widget::ConvexHullWidget::display_points(const std::span<const Point2D<>> points) {
    canvas_->set_points(points);
}

void geometry::ui::convex_hull_widget::ConvexHullWidget::display_hull(const std::span<const Point2D<>> hull) {
    canvas_->set_hull(hull);
}

void geometry::ui::convex_hull_widget::ConvexHullWidget::display_compute_on_point_added_state(const bool state) {
    compute_on_point_added_checkbox_->blockSignals(true);
    compute_on_point_added_checkbox_->setChecked(state);
    compute_on_point_added_checkbox_->blockSignals(false);
}

void geometry::ui::convex_hull_widget::ConvexHullWidget::display_status(const std::string status) {
    status_label_->setText(
        QString::fromUtf8(
            status.data(),
            static_cast<qsizetype>(status.size())
        )
    );
}
