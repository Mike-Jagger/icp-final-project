// File: src/models/Registration.cpp
// Folder: src/models/

#include "Registration.h"
#include <iostream>

Registration::Registration()
    : registrationId(0), studentId(""), offeringId(0),
      registrationDate(""), status("PENDING") {}

Registration::Registration(int regId, const std::string& studId, int offId, const std::string& regDate, const std::string& regStatus) : registrationId(regId), studentId(studId), offeringId(offId), registrationDate(regDate), status(regStatus) {}

int Registration::getRegistrationId() const { return registrationId; }
std::string Registration::getStudentId() const { return studentId; }
int Registration::getOfferingId() const { return offeringId; }
std::string Registration::getRegistrationDate() const { return registrationDate; }
std::string Registration::getStatus() const { return status; }

bool Registration::isRegistrationOpen(const std::string& regOpenDate, const std::string& regCloseDate,  const std::string& currentDate) const {
    if (regOpenDate.empty() || regCloseDate.empty() || currentDate.empty()) {
        return false;
    }
    return (currentDate >= regOpenDate && currentDate <= regCloseDate);
}

bool Registration::registerCourse(const std::string& regDate) {
    if (status == "ENROLLED") {
        return false;
    }
    registrationDate = regDate;
    status = "ENROLLED";
    return true;
}

bool Registration::dropCourse() {
    if (status != "ENROLLED") {
        return false;
    }
    status = "DROPPED";
    return true;
}

void Registration::displayDetails() const {
    std::cout << "Reg #" << registrationId
              << " | Student: " << studentId
              << " | Offering: " << offeringId
              << " | Date: " << registrationDate
              << " | Status: " << status << "\n";
}