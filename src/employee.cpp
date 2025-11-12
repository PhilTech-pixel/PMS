#include "employee.hpp"

Employee::Employee()
    : employeeID(0),
      employeeType(EmployeeType::Salaried),
      payFrequency(PayFrequency::Monthly),
      salary(0.0),
      hourlyRate(0.0),
      overtimeHours(0.0),
      leaveDays(0),
      lateAbsences(0) {}

// --- Getters ---
const std::string& Employee::getName() const { return name; }
int Employee::getEmployeeID() const { return employeeID; }
const Date& Employee::getDateOfBirth() const { return dateOfBirth; }
const std::string& Employee::getEmail() const { return email; }
const std::string& Employee::getContactNumber() const { return contactNumber; }
const std::string& Employee::getDepartment() const { return department; }
const Date& Employee::getDateOfEmployment() const { return dateOfEmployment; }
EmployeeType Employee::getEmployeeType() const { return employeeType; }
PayFrequency Employee::getPayFrequency() const { return payFrequency; }
double Employee::getSalary() const { return salary; }
double Employee::getHourlyRate() const { return hourlyRate; }
const std::string& Employee::getBankName() const { return bankName; }
const std::string& Employee::getAccountNumber() const { return accountNumber; }
const std::vector<Deduction>& Employee::getDeductions() const { return deductions; }
const std::vector<Allowance>& Employee::getAllowances() const { return allowances; }
double Employee::getOvertimeHours() const { return overtimeHours; }
int Employee::getLeaveDays() const { return leaveDays; }
int Employee::getLateAbsences() const { return lateAbsences; }


// --- Setters ---
void Employee::setName(const std::string& newName) { name = newName; }
void Employee::setEmployeeID(int newId) { employeeID = newId; }
void Employee::setDateOfBirth(const Date& newDob) { dateOfBirth = newDob; }
void Employee::setEmail(const std::string& newEmail) { email = newEmail; }
void Employee::setContactNumber(const std::string& newContact) { contactNumber = newContact; }
void Employee::setDepartment(const std::string& newDept) { department = newDept; }
void Employee::setDateOfEmployment(const Date& newDoe) { dateOfEmployment = newDoe; }
void Employee::setEmployeeType(EmployeeType type) { employeeType = type; }
void Employee::setPayFrequency(PayFrequency frequency) { payFrequency = frequency; }
void Employee::setSalary(double newSalary) { salary = newSalary; }
void Employee::setHourlyRate(double rate) { hourlyRate = rate; }
void Employee::setBankName(const std::string& newBankName) { bankName = newBankName; }
void Employee::setAccountNumber(const std::string& newAccountNumber) { accountNumber = newAccountNumber; }
void Employee::setDeductions(const std::vector<Deduction>& newDeductions) { deductions = newDeductions; }
void Employee::addDeduction(const Deduction& deduction) { deductions.push_back(deduction); }
void Employee::setAllowances(const std::vector<Allowance>& newAllowances) { allowances = newAllowances; }
void Employee::addAllowance(const Allowance& allowance) { allowances.push_back(allowance); }
void Employee::setOvertimeHours(double hours) { overtimeHours = hours; }
void Employee::setLeaveDays(int days) { leaveDays = days; }
void Employee::setLateAbsences(int absences) { lateAbsences = absences; }

