#include <geometry/ui/main_window.hpp>

#include <QLabel>
#include <QString>

namespace geometry::ui {

    MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent) {
        setWindowTitle(QStringLiteral("Geometry Playground"));
        resize(1100, 750);

        auto* placeholder = new QLabel{
            QStringLiteral("Computational Geometry Playground")
        };

        placeholder->setAlignment(Qt::AlignCenter);
        setCentralWidget(placeholder);
    }

}
