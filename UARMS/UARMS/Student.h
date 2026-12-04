#pragma once

#include "Person.h"
#include <string>

class Student : public Person {

private:
    std::string studentId;
    int programmeId;
    int admissionYear;
    bool financialStatus;

public:
    Student(
        std::string personID,
        std::string firstName,
        std::string lastName,
        std::string email,
        std::string phoneNumber,
        std::string studentId,
        int programmeId,
        int admissionYear,
        bool financialStatus
    );

    void displayDetails() const override;

    std::string getStudentId() const;
    int getProgrammeId() const;
    bool checkFinancialStatus() const;
};