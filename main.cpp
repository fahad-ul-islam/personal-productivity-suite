#include <QApplication>
#include "MainWindow.h"

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);
    app.setApplicationName("ProductivitySuite");
    app.setOrganizationName("OOPLab");

    MainWindow w;
    w.show();
    return app.exec();
}