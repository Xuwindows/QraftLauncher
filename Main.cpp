#include "Launcher.hpp"
#include <QApplication>

int main (int argc, char *argv[]) {
    QApplication app (argc, argv);

    Q_INIT_RESOURCE (Resources);

    Launcher window;
    window.show ();

    return app.exec ();
}
