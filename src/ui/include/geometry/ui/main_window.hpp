#pragma once

#include <QMainWindow>

namespace geometry::ui {

    class MainWindow final : public QMainWindow {
    public:
        explicit MainWindow(QWidget* parent = nullptr);
    };

}
