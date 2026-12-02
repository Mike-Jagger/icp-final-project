// File: src/models/Registration.h
// Folder: src/models/

#ifndef REGISTRATION_H
#define REGISTRATION_H

#include <string>

class Registration {
private:
    int registrationId;
    std::string studentId;
    int offeringId;
    std::string registrationDate;
    std::string status; // e.g., "ENROLLED", "DROPPED"

public:
    Registration();
    Registration(int regId, const std::string& studId, int offId, const std::string& regDate, const std::string& regStatus = "ENROLLED");

    int getRegistrationId() const;
    std::string getStudentId() const;
    int getOfferingId() const;
    std::string getRegistrationDate() const;
    std::string getStatus() const;

    bool isRegistrationOpen(const std::string& regOpenDate, const std::string& regCloseDate, const std::string& currentDate) const;
    bool registerCourse(const std::string& regDate);
    bool dropCourse();

    void displayDetails() const;
};

#endif