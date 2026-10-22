#include <QApplication>
#include <QLabel>
#include <QString>
#include <Qt>

#include <geometry/ui/main_window.hpp>

int main(int argc, char* argv[]) {
    QApplication application{argc, argv};

    geometry::ui::MainWindow window;

    auto* overview = new QLabel{
        QStringLiteral("Computational Geometry Playground")
    };
    overview->setAlignment(Qt::AlignCenter);

    window.add_tab(QStringLiteral("Overview"), overview);

    auto* convex_hull = new QLabel{
        QStringLiteral("Convex hull demonstration will be added here")
    };
    convex_hull->setAlignment(Qt::AlignCenter);

    window.add_tab(QStringLiteral("Convex Hull"), convex_hull);

    window.show();

    return application.exec();
}
