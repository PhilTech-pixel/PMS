#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "payroll_system.hpp"

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(PayrollSystem* payroll, QWidget *parent = nullptr);
    ~MainWindow();

private:
    Ui::MainWindow *ui;
    PayrollSystem* payrollSystem;
};

#endif // MAINWINDOW_H
