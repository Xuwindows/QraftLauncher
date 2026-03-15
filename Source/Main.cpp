#include "MainWindow.hpp"
#include <QApplication>

int main (int argc, char *argv[]) {
    QApplication app (argc, argv);

    Q_INIT_RESOURCE (Images);
    Q_INIT_RESOURCE (Fonts);

    MainWindow window;
    window.show ();

    return app.exec ();
}
