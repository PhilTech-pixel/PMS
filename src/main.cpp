#include <QApplication>
#include <QFile>
#include "mainwindow.h"
#include "payroll_system.hpp"

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);

    // Set a modern stylesheet
    QFile styleFile(":/styles/style.qss");
    if (styleFile.open(QFile::ReadOnly | QFile::Text)) {
        app.setStyleSheet(styleFile.readAll());
    }

    PayrollSystem payroll;
    payroll.loadFromFile();

    MainWindow window(&payroll);
    window.resize(1280, 720);
    window.show();

    return app.exec();
}
