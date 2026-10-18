#include <QApplication>

#include <geometry/ui/main_window.hpp>

int main(int argc, char* argv[])
{
    QApplication application{argc, argv};

    geometry::ui::MainWindow window;
    window.show();

    return application.exec();
}
