#pragma once

#include <string>
#include <vector>
#include <iostream>

// A simple struct to represent a Date
struct Date {
    int year = 2000;
    int month = 1;
    int day = 1;

    // Helper to get a string representation
    std::string toString() const {
        return std::to_string(year) + "-" + std::to_string(month) + "-" + std::to_string(day);
    }
};

// Enum for Employee Type
enum class EmployeeType {
    Salaried,
    Hourly
};

// Enum for Pay Frequency
enum class PayFrequency {
    Weekly,
    BiWeekly,
    Monthly
};

// Struct for Deductions
struct Deduction {
    std::string name;
    double amount;
    bool isPercentage; // Is the amount a percentage of gross pay or a flat amount?
    bool isPreTax;
};

// Struct for Allowances
struct Allowance {
    std::string name;
    double amount;
};

class Employee {
private:
    // Personal Details
    std::string name;
    int employeeID;
    Date dateOfBirth;
    std::string email;
    std::string contactNumber;

    // Employment Details
    std::string department;
    Date dateOfEmployment;
    EmployeeType employeeType;
    PayFrequency payFrequency;
    double salary; // For salaried employees
    double hourlyRate; // For hourly employees

    // Financial Details
    std::string bankName;
    std::string accountNumber;
    std::vector<Deduction> deductions;
    std::vector<Allowance> allowances;

    // Time and Attendance
    double overtimeHours;
    int leaveDays;
    int lateAbsences;

public:
    // Default constructor
    Employee();

    // --- Getters ---
    const std::string& getName() const;
    int getEmployeeID() const;
    const Date& getDateOfBirth() const;
    const std::string& getEmail() const;
    const std::string& getContactNumber() const;
    const std::string& getDepartment() const;
    const Date& getDateOfEmployment() const;
    EmployeeType getEmployeeType() const;
    PayFrequency getPayFrequency() const;
    double getSalary() const;
    double getHourlyRate() const;
    const std::string& getBankName() const;
    const std::string& getAccountNumber() const;
    const std::vector<Deduction>& getDeductions() const;
    const std::vector<Allowance>& getAllowances() const;
    double getOvertimeHours() const;
    int getLeaveDays() const;
    int getLateAbsences() const;

    // --- Setters ---
    void setName(const std::string& newName);
    void setEmployeeID(int newId);
    void setDateOfBirth(const Date& newDob);
    void setEmail(const std::string& newEmail);
    void setContactNumber(const std::string& newContact);
    void setDepartment(const std::string& newDept);
    void setDateOfEmployment(const Date& newDoe);
    void setEmployeeType(EmployeeType type);
    void setPayFrequency(PayFrequency frequency);
    void setSalary(double newSalary);
    void setHourlyRate(double rate);
    void setBankName(const std::string& newBankName);
    void setAccountNumber(const std::string& newAccountNumber);
    void setDeductions(const std::vector<Deduction>& newDeductions);
    void addDeduction(const Deduction& deduction);
    void setAllowances(const std::vector<Allowance>& newAllowances);
    void addAllowance(const Allowance& allowance);
    void setOvertimeHours(double hours);
    void setLeaveDays(int days);
    void setLateAbsences(int absences);
};

