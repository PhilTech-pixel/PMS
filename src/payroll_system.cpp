#include "payroll_system.hpp"
#include <fstream>
#include <sstream>
#include <algorithm>
#include <iostream>
#include <stdexcept>

PayrollSystem::PayrollSystem() {
    loadFromFile();
}

PayrollSystem::~PayrollSystem() {
    saveToFile();
}

void PayrollSystem::updateNextEmployeeID() {
    if (employees.empty()) {
        nextEmployeeID = 1;
    } else {
        int maxID = 0;
        for (const auto& emp : employees) {
            if (emp.getEmployeeID() > maxID) {
                maxID = emp.getEmployeeID();
            }
        }
        nextEmployeeID = maxID + 1;
    }
}

void PayrollSystem::addEmployee(const Employee& employee) {
    employees.push_back(employee);
    updateNextEmployeeID();
}

bool PayrollSystem::deleteEmployee(int employeeID) {
    auto it = std::remove_if(employees.begin(), employees.end(), 
        [employeeID](const Employee& emp) {
            return emp.getEmployeeID() == employeeID;
        });

    if (it != employees.end()) {
        employees.erase(it, employees.end());
        updateNextEmployeeID();
        return true;
    }
    return false;
}

Employee* PayrollSystem::findEmployee(int employeeID) {
    for (auto& emp : employees) {
        if (emp.getEmployeeID() == employeeID) {
            return &emp;
        }
    }
    return nullptr;
}

std::vector<Employee>& PayrollSystem::getEmployees() {
    return employees;
}

int PayrollSystem::getNextAvailableID() const {
    return nextEmployeeID;
}

double PayrollSystem::calculateTotalPayrollCost() const {
    double totalCost = 0.0;
    for (const auto& emp : employees) {
        if (emp.getEmployeeType() == EmployeeType::Salaried) {
            totalCost += emp.getSalary();
        } else {
            totalCost += emp.getHourlyRate() * 2080; // Assuming 40 hours/week * 52 weeks
        }
    }
    return totalCost;
}

size_t PayrollSystem::getTotalEmployees() const {
    return employees.size();
}


Payslip PayrollSystem::generatePayslip(int employeeID, const std::string& payPeriod) {
    Employee* emp = findEmployee(employeeID);
    if (!emp) {
        throw std::runtime_error("Employee not found");
    }

    Payslip payslip;
    payslip.employeeID = emp->getEmployeeID();
    payslip.employeeName = emp->getName();
    payslip.payPeriod = payPeriod;

    // Basic salary calculation
    if (emp->getEmployeeType() == EmployeeType::Salaried) {
        // For salaried employees, the salary is monthly
        payslip.grossSalary = emp->getSalary();
    } else {
        // For hourly employees, calculate based on hours worked (assuming 160 hours for a month)
        payslip.grossSalary = emp->getHourlyRate() * 160; 
    }

    // Overtime
    // Overtime is paid at 1.5x the normal hourly rate
    double hourlyRate = (emp->getEmployeeType() == EmployeeType::Salaried) ? (emp->getSalary() / 160) : emp->getHourlyRate();
    payslip.overtimePay = emp->getOvertimeHours() * hourlyRate * 1.5;

    // Allowances
    payslip.totalAllowances = 0;
    for (const auto& allowance : emp->getAllowances()) {
        payslip.totalAllowances += allowance.amount;
    }
    payslip.allowances = emp->getAllowances();

    // Gross Pay
    double grossPay = payslip.grossSalary + payslip.overtimePay + payslip.totalAllowances;

    // --- Deductions ---
    payslip.totalDeductions = 0;
    std::vector<Deduction> allDeductions = emp->getDeductions(); // Start with existing deductions

    // 1. SHA Insurance (2.75% of Gross Pay)
    double shaInsurance = grossPay * 0.0275;
    allDeductions.push_back({"SHA Insurance", shaInsurance, false, true});

    // 2. House Levy (1.5% of Gross Pay)
    double houseLevy = grossPay * 0.015;
    allDeductions.push_back({"House Levy", houseLevy, false, true});

    // Taxable income is Gross Pay after pre-tax deductions
    double taxableIncome = grossPay;
    for (const auto& deduction : allDeductions) {
        if (deduction.isPreTax) {
             if (deduction.isPercentage) {
                taxableIncome -= (grossPay * (deduction.amount / 100.0));
            } else {
                taxableIncome -= deduction.amount;
            }
        }
    }
    
    // 3. Tax (PAYE) - Simplified progressive model
    double tax = 0.0;
    if (taxableIncome > 32333) {
        tax += (taxableIncome - 32333) * 0.30;
        tax += (32333 - 24000) * 0.25;
        tax += 24000 * 0.10;
    } else if (taxableIncome > 24000) {
        tax += (taxableIncome - 24000) * 0.25;
        tax += 24000 * 0.10;
    } else {
        tax += taxableIncome * 0.10;
    }
    allDeductions.push_back({"Tax (PAYE)", tax, false, false});


    // Calculate total deductions
    for (const auto& deduction : allDeductions) {
        if (deduction.isPercentage) {
            // Note: Percentage deductions are calculated on the original gross pay
            payslip.totalDeductions += (grossPay * (deduction.amount / 100.0));
        } else {
            payslip.totalDeductions += deduction.amount;
        }
    }
    
    payslip.deductions = allDeductions;

    // Net Salary
    payslip.netSalary = grossPay - payslip.totalDeductions;

    return payslip;
}

bool PayrollSystem::exportPayslipToCSV(const Payslip& payslip, const std::string& filePath) {
    std::ofstream outFile(filePath);
    if (!outFile) {
        std::cerr << "Error: Could not open " << filePath << " for writing." << std::endl;
        return false;
    }

    outFile << "Payslip for," << payslip.employeeName << "\n";
    outFile << "Employee ID," << payslip.employeeID << "\n";
    outFile << "Pay Period," << payslip.payPeriod << "\n";
    outFile << "\n";

    outFile << "--- Earnings ---\n";
    outFile << "Description,Amount\n";
    outFile << "Gross Salary," << payslip.grossSalary << "\n";
    outFile << "Overtime Pay," << payslip.overtimePay << "\n";
    
    for(const auto& allowance : payslip.allowances) {
        outFile << allowance.name << "," << allowance.amount << "\n";
    }
    outFile << "Total Allowances," << payslip.totalAllowances << "\n";
    outFile << "\n";

    outFile << "--- Deductions ---\n";
    outFile << "Description,Amount\n";
    for(const auto& deduction : payslip.deductions) {
        outFile << deduction.name << "," << deduction.amount << "\n";
    }
    outFile << "Total Deductions," << payslip.totalDeductions << "\n";
    outFile << "\n";

    outFile << "--- Summary ---\n";
    outFile << "Gross Pay," << (payslip.grossSalary + payslip.overtimePay + payslip.totalAllowances) << "\n";
    outFile << "Net Salary," << payslip.netSalary << "\n";

    outFile.close();
    return true;
}


void PayrollSystem::saveToFile() {
    std::ofstream outFile(dataFile);
    if (!outFile) {
        std::cerr << "Error: Could not open " << dataFile << " for writing." << std::endl;
        return;
    }

    // Header
    outFile << "ID,Name,Email,Contact,Department,DOB_Y,DOB_M,DOB_D,DOE_Y,DOE_M,DOE_D,EmployeeType,PayFrequency,Salary,HourlyRate,BankName,AccountNumber,OvertimeHours,LeaveDays,LateAbsences,Allowances,Deductions\n";

    for (const auto& emp : employees) {
        outFile << emp.getEmployeeID() << ","
                << "\"" << emp.getName() << "\","
                << "\"" << emp.getEmail() << "\","
                << "\"" << emp.getContactNumber() << "\","
                << "\"" << emp.getDepartment() << "\","
                << emp.getDateOfBirth().year << "," << emp.getDateOfBirth().month << "," << emp.getDateOfBirth().day << ","
                << emp.getDateOfEmployment().year << "," << emp.getDateOfEmployment().month << "," << emp.getDateOfEmployment().day << ","
                << static_cast<int>(emp.getEmployeeType()) << ","
                << static_cast<int>(emp.getPayFrequency()) << ","
                << emp.getSalary() << ","
                << emp.getHourlyRate() << ","
                << "\"" << emp.getBankName() << "\","
                << "\"" << emp.getAccountNumber() << "\","
                << emp.getOvertimeHours() << ","
                << emp.getLeaveDays() << ","
                << emp.getLateAbsences() << ",";

        std::string allowancesStr;
        for (const auto& allow : emp.getAllowances()) {
            allowancesStr += allow.name + ":" + std::to_string(allow.amount) + "|";
        }
        if (!allowancesStr.empty()) allowancesStr.pop_back();
        outFile << "\"" << allowancesStr << "\",";

        std::string deductionsStr;
        for (const auto& ded : emp.getDeductions()) {
            deductionsStr += ded.name + ":" + std::to_string(ded.amount) + ":" + std::to_string(ded.isPercentage) + ":" + std::to_string(ded.isPreTax) + "|";
        }
        if (!deductionsStr.empty()) deductionsStr.pop_back();
        outFile << "\"" << deductionsStr << "\"\n";
    }
    outFile.close();
}

void PayrollSystem::loadFromFile() {
    std::ifstream inFile(dataFile);
    if (!inFile) {
        return;
    }

    employees.clear();
    std::string line;
    std::getline(inFile, line); // Skip header

    while (std::getline(inFile, line)) {
        if (line.empty()) continue;

        std::stringstream ss(line);
        std::string item;
        std::vector<std::string> tokens;
        while (std::getline(ss, item, ',')) {
            if (!item.empty() && item.front() == '"' && item.back() == '"') {
                item = item.substr(1, item.length() - 2);
            }
            tokens.push_back(item);
        }

        if (tokens.size() < 22) continue; // Skip malformed lines

        Employee emp;
        try {
            emp.setEmployeeID(std::stoi(tokens[0]));
            emp.setName(tokens[1]);
            emp.setEmail(tokens[2]);
            emp.setContactNumber(tokens[3]);
            emp.setDepartment(tokens[4]);

            Date dob, doe;
            dob.year = std::stoi(tokens[5].empty() ? "0" : tokens[5]);
            dob.month = std::stoi(tokens[6].empty() ? "0" : tokens[6]);
            dob.day = std::stoi(tokens[7].empty() ? "0" : tokens[7]);
            emp.setDateOfBirth(dob);

            doe.year = std::stoi(tokens[8].empty() ? "0" : tokens[8]);
            doe.month = std::stoi(tokens[9].empty() ? "0" : tokens[9]);
            doe.day = std::stoi(tokens[10].empty() ? "0" : tokens[10]);
            emp.setDateOfEmployment(doe);

            emp.setEmployeeType(static_cast<EmployeeType>(std::stoi(tokens[11].empty() ? "0" : tokens[11])));
            emp.setPayFrequency(static_cast<PayFrequency>(std::stoi(tokens[12].empty() ? "0" : tokens[12])));
            emp.setSalary(std::stod(tokens[13].empty() ? "0" : tokens[13]));
            emp.setHourlyRate(std::stod(tokens[14].empty() ? "0" : tokens[14]));

            emp.setBankName(tokens[15]);
            emp.setAccountNumber(tokens[16]);

            emp.setOvertimeHours(std::stod(tokens[17].empty() ? "0" : tokens[17]));
            emp.setLeaveDays(std::stoi(tokens[18].empty() ? "0" : tokens[18]));
            emp.setLateAbsences(std::stoi(tokens[19].empty() ? "0" : tokens[19]));

            std::string allowancesStr = tokens[20];
            if (!allowancesStr.empty()) {
                std::stringstream allowss(allowancesStr);
                std::string allowItem;
                while (std::getline(allowss, allowItem, '|')) {
                    std::stringstream itemss(allowItem);
                    std::string name, amount;
                    std::getline(itemss, name, ':');
                    std::getline(itemss, amount, ':');
                    if (!name.empty() && !amount.empty()) {
                        emp.addAllowance({name, std::stod(amount)});
                    }
                }
            }

            std::string deductionsStr = tokens[21];
            if (!deductionsStr.empty()) {
                std::stringstream dedss(deductionsStr);
                std::string dedItem;
                while (std::getline(dedss, dedItem, '|')) {
                    std::stringstream itemss(dedItem);
                    std::string name, amount, isPct, isPreTax;
                    std::getline(itemss, name, ':');
                    std::getline(itemss, amount, ':');
                    std::getline(itemss, isPct, ':');
                    std::getline(itemss, isPreTax, ':');
                    if (!name.empty() && !amount.empty() && !isPct.empty() && !isPreTax.empty()) {
                        emp.addDeduction({name, std::stod(amount), (bool)std::stoi(isPct), (bool)std::stoi(isPreTax)});
                    }
                }
            }

            employees.push_back(emp);
        } catch (const std::invalid_argument& e) {
            std::cerr << "Error parsing line: " << line << std::endl;
            std::cerr << "Exception: " << e.what() << std::endl;
        }
    }
    inFile.close();
    updateNextEmployeeID();
}

void PayrollSystem::populateWithMockData() {
    employees.clear(); // Clear existing employees
    for (int i = 0; i < 30; ++i) {
        Employee emp;
        emp.setEmployeeID(i + 1);
        emp.setName("Employee " + std::to_string(i + 1));
        emp.setEmail("employee" + std::to_string(i + 1) + "@work.com");
        emp.setContactNumber("123-456-789" + std::to_string(i));
        emp.setDepartment("Department " + std::to_string(i % 5));
        emp.setDateOfBirth({1990 + i % 10, 1 + i % 12, 1 + i % 28});
        emp.setDateOfEmployment({2020, 1 + i % 12, 1 + i % 28});
        emp.setEmployeeType(i % 2 == 0 ? EmployeeType::Salaried : EmployeeType::Hourly);
        emp.setPayFrequency(PayFrequency::Monthly);
        if (emp.getEmployeeType() == EmployeeType::Salaried) {
            emp.setSalary(50000 + i * 1000);
            emp.setHourlyRate(0);
        } else {
            emp.setSalary(0);
            emp.setHourlyRate(25 + i);
        }
        emp.setBankName("Bank of Example");
        emp.setAccountNumber("123456789");
        emp.setOvertimeHours(i % 10);
        emp.setLeaveDays(i % 5);
        emp.setLateAbsences(i % 3);
        emp.addAllowance({"Transport", 100.0});
        emp.addDeduction({"Pension", 200.0, false, true});
        employees.push_back(emp);
    }
    saveToFile();
    updateNextEmployeeID();
}

#include "hpdf.h"

bool PayrollSystem::exportPayslipToPDF(const Payslip& payslip, const std::string& filePath) {
    HPDF_Doc pdf;
    HPDF_Page page;
    HPDF_Font font;

    pdf = HPDF_New(nullptr, nullptr);
    if (!pdf) {
        std::cerr << "Error: Cannot create PDF document." << std::endl;
        return false;
    }

    try {
        // Add a page to the document
        page = HPDF_AddPage(pdf);
        HPDF_Page_SetSize(page, HPDF_PAGE_SIZE_A4, HPDF_PAGE_PORTRAIT);

        // Set font
        font = HPDF_GetFont(pdf, "Helvetica", nullptr);
        HPDF_Page_SetFontAndSize(page, font, 12);

        // --- Content ---
        float yPos = 780;
        float xPos = 50;

        HPDF_Page_BeginText(page);

        // Header
        HPDF_Page_SetFontAndSize(page, font, 18);
        HPDF_Page_TextOut(page, xPos, yPos, "Payslip");
        yPos -= 30;

        // Employee Info
        HPDF_Page_SetFontAndSize(page, font, 12);
        HPDF_Page_TextOut(page, xPos, yPos, ("Employee: " + payslip.employeeName).c_str());
        HPDF_Page_TextOut(page, xPos + 300, yPos, ("ID: " + std::to_string(payslip.employeeID)).c_str());
        yPos -= 20;
        HPDF_Page_TextOut(page, xPos, yPos, ("Pay Period: " + payslip.payPeriod).c_str());
        yPos -= 40;

        // Earnings
        HPDF_Page_SetFontAndSize(page, font, 14);
        HPDF_Page_TextOut(page, xPos, yPos, "Earnings");
        yPos -= 25;
        HPDF_Page_SetFontAndSize(page, font, 12);
        HPDF_Page_TextOut(page, xPos, yPos, "Gross Salary:");
        HPDF_Page_TextOut(page, xPos + 400, yPos, ("Ksh" + std::to_string(payslip.grossSalary)).c_str());
        yPos -= 20;
        HPDF_Page_TextOut(page, xPos, yPos, "Overtime Pay:");
        HPDF_Page_TextOut(page, xPos + 400, yPos, ("+Ksh" + std::to_string(payslip.overtimePay)).c_str());
        yPos -= 20;

        for (const auto& allowance : payslip.allowances) {
            HPDF_Page_TextOut(page, xPos + 20, yPos, allowance.name.c_str());
            HPDF_Page_TextOut(page, xPos + 400, yPos, ("+Ksh" + std::to_string(allowance.amount)).c_str());
            yPos -= 20;
        }
        HPDF_Page_TextOut(page, xPos, yPos, "Total Allowances:");
        HPDF_Page_TextOut(page, xPos + 400, yPos, ("+Ksh" + std::to_string(payslip.totalAllowances)).c_str());
        yPos -= 40;

        // Deductions
        HPDF_Page_SetFontAndSize(page, font, 14);
        HPDF_Page_TextOut(page, xPos, yPos, "Deductions");
        yPos -= 25;
        HPDF_Page_SetFontAndSize(page, font, 12);
        for (const auto& deduction : payslip.deductions) {
            HPDF_Page_TextOut(page, xPos + 20, yPos, deduction.name.c_str());
            HPDF_Page_TextOut(page, xPos + 400, yPos, ("-Ksh" + std::to_string(deduction.amount)).c_str());
            yPos -= 20;
        }
        HPDF_Page_TextOut(page, xPos, yPos, "Total Deductions:");
        HPDF_Page_TextOut(page, xPos + 400, yPos, ("-Ksh" + std::to_string(payslip.totalDeductions)).c_str());
        yPos -= 40;

        // Summary
        HPDF_Page_SetFontAndSize(page, font, 14);
        HPDF_Page_TextOut(page, xPos, yPos, "Summary");
        yPos -= 25;
        HPDF_Page_SetFontAndSize(page, font, 12);
        HPDF_Page_TextOut(page, xPos, yPos, "Gross Pay:");
        HPDF_Page_TextOut(page, xPos + 400, yPos, ("Ksh" + std::to_string(payslip.grossSalary + payslip.overtimePay + payslip.totalAllowances)).c_str());
        yPos -= 20;
        HPDF_Page_TextOut(page, xPos, yPos, "Net Pay:");
        HPDF_Page_TextOut(page, xPos + 400, yPos, ("Ksh" + std::to_string(payslip.netSalary)).c_str());

        // Finish
        HPDF_Page_EndText(page);
        HPDF_SaveToFile(pdf, filePath.c_str());

    } catch (...) {
        HPDF_Free(pdf);
        return false;
    }

    HPDF_Free(pdf);
    return true;
}
