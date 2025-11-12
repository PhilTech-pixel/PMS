#include "mainwindow.h"
#include <QVBoxLayout>
#include <QWidget>
#include <QMenuBar>
#include <QAction>
#include <QMessageBox>
#include <QSplitter>
#include <QTreeView>
#include <QStandardItemModel>
#include <QHeaderView>
#include <QGroupBox>
#include <QFormLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QDialog>
#include <QDialogButtonBox>
#include <QInputDialog>
#include <QApplication>
#include <QStyleFactory>

MainWindow::MainWindow(PayrollSystem* payroll, QWidget *parent)
    : QMainWindow(parent), payrollSystem(payroll) {

    // Apply a modern style
    qApp->setStyle(QStyleFactory::create("Fusion"));

    // Create a dark color palette
    QPalette darkPalette;
    darkPalette.setColor(QPalette::Window, QColor(53, 53, 53));
    darkPalette.setColor(QPalette::WindowText, Qt::white);
    darkPalette.setColor(QPalette::Base, QColor(25, 25, 25));
    darkPalette.setColor(QPalette::AlternateBase, QColor(53, 53, 53));
    darkPalette.setColor(QPalette::ToolTipBase, Qt::white);
    darkPalette.setColor(QPalette::ToolTipText, Qt::white);
    darkPalette.setColor(QPalette::Text, Qt::white);
    darkPalette.setColor(QPalette::Button, QColor(53, 53, 53));
    darkPalette.setColor(QPalette::ButtonText, Qt::white);
    darkPalette.setColor(QPalette::BrightText, Qt::red);
    darkPalette.setColor(QPalette::Link, QColor(42, 130, 218));
    darkPalette.setColor(QPalette::Highlight, QColor(42, 130, 218));
    darkPalette.setColor(QPalette::HighlightedText, Qt::black);

    qApp->setPalette(darkPalette);


    setWindowTitle("Payroll Management System");

    // --- Menu Bar ---
    QMenuBar* menuBar = new QMenuBar(this);
    setMenuBar(menuBar);

    QMenu* fileMenu = menuBar->addMenu("File");
    QAction* saveAction = fileMenu->addAction("Save");
    connect(saveAction, &QAction::triggered, this, [this]() {
        payrollSystem->saveToFile();
        QMessageBox::information(this, "Saved", "Data saved successfully.");
    });
    QAction* exitAction = fileMenu->addAction("Exit");
    connect(exitAction, &QAction::triggered, this, &MainWindow::close);

    QMenu* helpMenu = menuBar->addMenu("Help");
    QAction* aboutAction = helpMenu->addAction("About");
    connect(aboutAction, &QAction::triggered, this, [this]() {
        QMessageBox::about(this, "About", "Payroll Management System v1.0");
    });


    // --- Central Widget ---
    QWidget* centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);
    QVBoxLayout* mainLayout = new QVBoxLayout(centralWidget);

    QSplitter* splitter = new QSplitter(Qt::Horizontal, this);
    mainLayout->addWidget(splitter);

    // --- Left Side (Employee List) ---
    QGroupBox* employeeListGroup = new QGroupBox("Employees", this);
    QVBoxLayout* employeeListLayout = new QVBoxLayout(employeeListGroup);
    splitter->addWidget(employeeListGroup);

    QTreeView* employeeView = new QTreeView(this);
    employeeListLayout->addWidget(employeeView);
    employeeView->header()->hide();
    QStandardItemModel* employeeModel = new QStandardItemModel(this);
    employeeView->setModel(employeeModel);

    // Populate employee list
    for (const auto& emp : payrollSystem->getEmployees()) {
        QStandardItem* item = new QStandardItem(QString::fromStdString(emp.getName()));
        item->setData(QVariant::fromValue(emp.getEmployeeID()));
        employeeModel->appendRow(item);
    }


    // --- Right Side (Employee Details) ---
    QGroupBox* detailsGroup = new QGroupBox("Employee Details", this);
    QFormLayout* detailsLayout = new QFormLayout(detailsGroup);
    splitter->addWidget(detailsGroup);

    QLineEdit* nameEdit = new QLineEdit(this);
    detailsLayout->addRow("Name:", nameEdit);
    QLineEdit* idEdit = new QLineEdit(this);
    idEdit->setReadOnly(true);
    detailsLayout->addRow("ID:", idEdit);
    QLineEdit* emailEdit = new QLineEdit(this);
    detailsLayout->addRow("Email:", emailEdit);
    QLineEdit* contactEdit = new QLineEdit(this);
    detailsLayout->addRow("Contact:", contactEdit);
    QLineEdit* departmentEdit = new QLineEdit(this);
    detailsLayout->addRow("Department:", departmentEdit);
    QLineEdit* salaryEdit = new QLineEdit(this);
    detailsLayout->addRow("Salary:", salaryEdit);
    QLineEdit* hourlyRateEdit = new QLineEdit(this);
    detailsLayout->addRow("Hourly Rate:", hourlyRateEdit);
    QLineEdit* bankNameEdit = new QLineEdit(this);
    detailsLayout->addRow("Bank Name:", bankNameEdit);
    QLineEdit* accountNumEdit = new QLineEdit(this);
    detailsLayout->addRow("Account Number:", accountNumEdit);
    QLineEdit* overtimeEdit = new QLineEdit(this);
    detailsLayout->addRow("Overtime Hours:", overtimeEdit);
    QLineEdit* leaveDaysEdit = new QLineEdit(this);
    detailsLayout->addRow("Leave Days:", leaveDaysEdit);
    QLineEdit* lateAbsencesEdit = new QLineEdit(this);
    detailsLayout->addRow("Late/Absences:", lateAbsencesEdit);


    QPushButton* saveButton = new QPushButton("Save Changes", this);
    detailsLayout->addWidget(saveButton);

    connect(saveButton, &QPushButton::clicked, [this, idEdit, nameEdit, departmentEdit, salaryEdit, emailEdit, contactEdit, hourlyRateEdit, bankNameEdit, accountNumEdit, overtimeEdit, leaveDaysEdit, lateAbsencesEdit, employeeView, employeeModel]() {
        if (idEdit->text().isEmpty()) {
            QMessageBox::warning(this, "No Employee", "Please select an employee to save.");
            return;
        }
        int employeeID = idEdit->text().toInt();
        Employee* emp = payrollSystem->findEmployee(employeeID);
        if (emp) {
            emp->setName(nameEdit->text().toStdString());
            emp->setDepartment(departmentEdit->text().toStdString());
            emp->setSalary(salaryEdit->text().toDouble());
            emp->setEmail(emailEdit->text().toStdString());
            emp->setContactNumber(contactEdit->text().toStdString());
            emp->setHourlyRate(hourlyRateEdit->text().toDouble());
            emp->setBankName(bankNameEdit->text().toStdString());
            emp->setAccountNumber(accountNumEdit->text().toStdString());
            emp->setOvertimeHours(overtimeEdit->text().toDouble());
            emp->setLeaveDays(leaveDaysEdit->text().toInt());
            emp->setLateAbsences(lateAbsencesEdit->text().toInt());

            payrollSystem->saveToFile();

            // Update the name in the tree view
            QModelIndexList selected = employeeView->selectionModel()->selectedIndexes();
            if (!selected.isEmpty()) {
                employeeModel->itemFromIndex(selected.first())->setText(nameEdit->text());
            }

            QMessageBox::information(this, "Saved", "Employee details updated.");
        }
    });

    // Connect selection change to update details
    connect(employeeView->selectionModel(), &QItemSelectionModel::selectionChanged,
            [this, employeeView, nameEdit, idEdit, departmentEdit, salaryEdit, emailEdit, contactEdit, hourlyRateEdit, bankNameEdit, accountNumEdit, overtimeEdit, leaveDaysEdit, lateAbsencesEdit](const QItemSelection& selected, const QItemSelection& deselected) {
        Q_UNUSED(deselected);
        if (selected.indexes().isEmpty()) return;

        int employeeID = selected.indexes().first().data(Qt::UserRole + 1).toInt();
        Employee* emp = payrollSystem->findEmployee(employeeID);
        if (emp) {
            nameEdit->setText(QString::fromStdString(emp->getName()));
            idEdit->setText(QString::number(emp->getEmployeeID()));
            departmentEdit->setText(QString::fromStdString(emp->getDepartment()));
            salaryEdit->setText(QString::number(emp->getSalary(), 'f', 2));
            emailEdit->setText(QString::fromStdString(emp->getEmail()));
            contactEdit->setText(QString::fromStdString(emp->getContactNumber()));
            hourlyRateEdit->setText(QString::number(emp->getHourlyRate(), 'f', 2));
            bankNameEdit->setText(QString::fromStdString(emp->getBankName()));
            accountNumEdit->setText(QString::fromStdString(emp->getAccountNumber()));
            overtimeEdit->setText(QString::number(emp->getOvertimeHours(), 'f', 1));
            leaveDaysEdit->setText(QString::number(emp->getLeaveDays()));
            lateAbsencesEdit->setText(QString::number(emp->getLateAbsences()));
        }
    });


    // --- Buttons below employee list ---
    QHBoxLayout* buttonLayout = new QHBoxLayout();
    employeeListLayout->addLayout(buttonLayout);

    QPushButton* addButton = new QPushButton("Add", this);
    buttonLayout->addWidget(addButton);
    QPushButton* deleteButton = new QPushButton("Delete", this);
    buttonLayout->addWidget(deleteButton);
    QPushButton* populateButton = new QPushButton("Populate Employees", this);
    buttonLayout->addWidget(populateButton);
    QPushButton* payslipButton = new QPushButton("Generate Payslip", this);
    employeeListLayout->addWidget(payslipButton);

    connect(populateButton, &QPushButton::clicked, [this, employeeModel]() {
        this->payrollSystem->populateWithMockData();
        employeeModel->clear();
        for (const auto& emp : this->payrollSystem->getEmployees()) {
            QStandardItem* item = new QStandardItem(QString::fromStdString(emp.getName()));
            item->setData(QVariant::fromValue(emp.getEmployeeID()));
            employeeModel->appendRow(item);
        }
        QMessageBox::information(this, "Success", "Populated with 30 employees.");
    });

    connect(addButton, &QPushButton::clicked, [this, employeeModel]() {
        QDialog dialog(this);
        dialog.setWindowTitle("Add Employee");
        QFormLayout form(&dialog);

        QLineEdit *nameEdit = new QLineEdit(&dialog);
        form.addRow("Name:", nameEdit);
        QLineEdit *departmentEdit = new QLineEdit(&dialog);
        form.addRow("Department:", departmentEdit);
        QLineEdit *salaryEdit = new QLineEdit(&dialog);
        form.addRow("Salary:", salaryEdit);
        QLineEdit *emailEdit = new QLineEdit(&dialog);
        form.addRow("Email:", emailEdit);
        QLineEdit *contactEdit = new QLineEdit(&dialog);
        form.addRow("Contact:", contactEdit);

        QDialogButtonBox buttonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, Qt::Horizontal, &dialog);
        form.addRow(&buttonBox);
        connect(&buttonBox, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
        connect(&buttonBox, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);

        if (dialog.exec() == QDialog::Accepted) {
            Employee newEmployee;
            newEmployee.setEmployeeID(payrollSystem->getNextAvailableID());
            newEmployee.setName(nameEdit->text().toStdString());
            newEmployee.setDepartment(departmentEdit->text().toStdString());
            newEmployee.setSalary(salaryEdit->text().toDouble());
            newEmployee.setEmail(emailEdit->text().toStdString());
            newEmployee.setContactNumber(contactEdit->text().toStdString());
            
            payrollSystem->addEmployee(newEmployee);

            QStandardItem* item = new QStandardItem(nameEdit->text());
            item->setData(QVariant::fromValue(newEmployee.getEmployeeID()));
            employeeModel->appendRow(item);
        }
    });

    connect(deleteButton, &QPushButton::clicked, [this, employeeView, employeeModel]() {
        QModelIndexList selected = employeeView->selectionModel()->selectedIndexes();
        if (selected.isEmpty()) {
            QMessageBox::warning(this, "No Selection", "Please select an employee to delete.");
            return;
        }

        int employeeID = selected.first().data(Qt::UserRole + 1).toInt();
        payrollSystem->deleteEmployee(employeeID);
        employeeModel->removeRow(selected.first().row());
    });

    connect(payslipButton, &QPushButton::clicked, [this, employeeView]() {
        QModelIndexList selected = employeeView->selectionModel()->selectedIndexes();
        if (selected.isEmpty()) {
            QMessageBox::warning(this, "No Selection", "Please select an employee to generate a payslip.");
            return;
        }

        bool ok;
        QString payPeriod = QInputDialog::getText(this, "Generate Payslip", "Enter Pay Period:", QLineEdit::Normal, "Monthly", &ok);

        if (ok && !payPeriod.isEmpty()) {
            int employeeID = selected.first().data(Qt::UserRole + 1).toInt();
            try {
                Payslip payslip = payrollSystem->generatePayslip(employeeID, payPeriod.toStdString());
                std::string filename = "payslip_" + std::to_string(employeeID) + ".pdf";
                payrollSystem->exportPayslipToPDF(payslip, filename);
                QMessageBox::information(this, "Success", QString::fromStdString("Payslip generated and exported to " + filename));
            } catch (const std::runtime_error& e) {
                QMessageBox::critical(this, "Error", e.what());
            }
        }
    });



    // Set initial splitter sizes
    splitter->setSizes({300, 600});
}

MainWindow::~MainWindow() {
    // No need for ui->setupUi(this) if creating UI manually
}
