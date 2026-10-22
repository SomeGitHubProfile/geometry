#pragma once

#include <QMainWindow>
#include <QString>

class QTabWidget;

namespace geometry::ui {
    class MainWindow final : public QMainWindow {
    public:
        explicit MainWindow(QWidget* parent = nullptr);

        int add_tab(QString title, QWidget* page);

    private:
        QTabWidget* tabs;
    };

}
