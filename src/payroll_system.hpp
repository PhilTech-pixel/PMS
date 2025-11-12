#pragma once

#include "employee.hpp"
#include <vector>
#include <string>
#include <memory> // For std::unique_ptr

// Struct to hold payslip data
struct Payslip {
    int employeeID;
    std::string employeeName;
    std::string payPeriod;

    double grossSalary;
    double overtimePay;
    double totalAllowances;
    double totalDeductions;
    double netSalary;

    // Detailed lists
    std::vector<Allowance> allowances;
    std::vector<Deduction> deductions;
};

class PayrollSystem {
private:
    std::vector<Employee> employees;
    const std::string dataFile = "payroll.csv";
    int nextEmployeeID = 1;

    void updateNextEmployeeID();

public:
    PayrollSystem();
    ~PayrollSystem();

    // --- Core Operations ---
    void addEmployee(const Employee& employee);
    bool deleteEmployee(int employeeID);
    Employee* findEmployee(int employeeID);
    std::vector<Employee>& getEmployees();
    int getNextAvailableID() const;

    // --- Analytics ---
    double calculateTotalPayrollCost() const;
    size_t getTotalEmployees() const;

    // --- Payslip Management ---
    Payslip generatePayslip(int employeeID, const std::string& payPeriod);
    bool exportPayslipToCSV(const Payslip& payslip, const std::string& filePath);
    bool exportPayslipToPDF(const Payslip& payslip, const std::string& filePath);

    // --- Persistence ---
    void saveToFile();
    void loadFromFile();
    void populateWithMockData();
};
