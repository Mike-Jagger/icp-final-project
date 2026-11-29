#include "Student.h"
#include <iostream>

Student::Student(
    std::string personID,
    std::string firstName,
    std::string lastName,
    std::string email,
    std::string phoneNumber,
    std::string studentId,
    int programmeId,
    int admissionYear,
    bool financialStatus
)
    : Person(personID, firstName, lastName, email, phoneNumber) {

    this->studentId = studentId;
    this->programmeId = programmeId;
    this->admissionYear = admissionYear;
    this->financialStatus = financialStatus;
}

void Student::displayDetails() const {

    std::cout << "\n========== STUDENT DETAILS ==========\n";

    Person::displayDetails();

    std::cout << "Student ID: " << studentId << '\n';
    std::cout << "Programme ID: " << programmeId << '\n';
    std::cout << "Admission Year: " << admissionYear << '\n';

    std::cout << "Financial Status: "
              << (financialStatus ? "Cleared" : "Not Cleared")
              << '\n';
}

std::string Student::getStudentId() const {
    return studentId;
}

int Student::getProgrammeId() const {
    return programmeId;
}

bool Student::checkFinancialStatus() const {
    return financialStatus;
}