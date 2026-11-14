#include <memory>

#include <QApplication>
#include <QLabel>
#include <QString>
#include <Qt>

#include <geometry/application/compute_convex_hull.hpp>
#include <geometry/presentation/convex_hull_presenter.hpp>
#include <geometry/ui/convex_hull_widget/convex_hull_widget.hpp>
#include <geometry/ui/main_window.hpp>

int main(int argc, char* argv[]) {
    QApplication application{argc, argv};

    geometry::ui::MainWindow window;
    geometry::application::ComputeConvexHull compute_convex_hull;

    auto* overview = new QLabel{QStringLiteral("Computational Geometry")};
    overview->setAlignment(Qt::AlignCenter);
    window.add_tab(QStringLiteral("Overview"), overview);

    auto* convex_hull_view = new geometry::ui::convex_hull_widget::ConvexHullWidget;
    auto presenter = std::make_unique<geometry::presentation::ConvexHullPresenter>(*convex_hull_view, compute_convex_hull);
    window.add_tab(QStringLiteral("Convex Hull"), convex_hull_view);

    window.show();
    return QApplication::exec();
}
