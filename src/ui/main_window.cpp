#include <geometry/ui/main_window.hpp>

#include <QTabWidget>

#include <stdexcept>

namespace geometry::ui {
    MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent), tabs(new QTabWidget) {
        setWindowTitle(QStringLiteral("Geometry Playground"));
        resize(1100, 750);

        setCentralWidget(tabs);
    }

    int MainWindow::add_tab(QString title, QWidget* page) {
        if (page == nullptr) {
            throw std::invalid_argument("Tab page must not be nullptr");
        }
        return tabs->addTab(page, title);
    }

}
