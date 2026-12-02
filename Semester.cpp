// File: src/models/Semester.cpp
// Folder: src/models/

#include "Semester.h"
#include <iostream>

Semester::Semester() : semesterId(0), name(""), academicYear(""),startDate(""), endDate(""), regOpenDate(""), regCloseDate(""), isCurrent(false) {}

Semester::Semester(int id, const std::string& semName, const std::string& acadYear, const std::string& start, const std::string& end, const std::string& regOpen, const std::string& regClose, bool current) : semesterId(id), name(semName), academicYear(acadYear), startDate(start), endDate(end), regOpenDate(regOpen), regCloseDate(regClose), isCurrent(current) {}

int Semester::getSemesterId() const { return semesterId; }
std::string Semester::getName() const { return name; }
std::string Semester::getAcademicYear() const { return academicYear; }
std::string Semester::getStartDate() const { return startDate; }
std::string Semester::getEndDate() const { return endDate; }
std::string Semester::getRegOpenDate() const { return regOpenDate; }
std::string Semester::getRegCloseDate() const { return regCloseDate; }
bool Semester::getIsCurrent() const { return isCurrent; }

void Semester::setCurrent(bool current) { isCurrent = current; }

void Semester::setRegistrationWindow(const std::string& regOpen, const std::string& regClose) {
    regOpenDate = regOpen;
    regCloseDate = regClose;
}

bool Semester::isRegistrationOpen(const std::string& currentDate) const {
    if (regOpenDate.empty() || regCloseDate.empty() || currentDate.empty()) {
        return false;
    }
    return (currentDate >= regOpenDate && currentDate <= regCloseDate);
}

void Semester::displayDetails() const {
    std::cout << "Semester #" << semesterId << ": " << name
              << " (" << academicYear << ")"
              << " | Reg Window: " << regOpenDate << " to " << regCloseDate
              << " | Current: " << (isCurrent ? "Yes" : "No") << "\n";
}