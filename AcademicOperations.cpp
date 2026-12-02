// File: src/services/AcademicOperations.cpp
// Folder: src/services/

#include "AcademicOperations.h"
#include <iostream>

AcademicOperations::AcademicOperations() : nextRegistrationId(1), nextGradeId(1) {}

int AcademicOperations::findCourseIndex(const std::string& courseCode) const {
    for (size_t i = 0; i < courses.size(); i++) {
        if (courses[i].getCourseCode() == courseCode) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

int AcademicOperations::findSemesterIndex(int semesterId) const {
    for (size_t i = 0; i < semesters.size(); i++) {
        if (semesters[i].getSemesterId() == semesterId) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

int AcademicOperations::findOfferingIndex(int offeringId) const {
    for (size_t i = 0; i < offerings.size(); i++) {
        if (offerings[i].offeringId == offeringId) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

int AcademicOperations::findRegistrationIndex(int registrationId) const {
    for (size_t i = 0; i < registrations.size(); i++) {
        if (registrations[i].getRegistrationId() == registrationId) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

int AcademicOperations::findGradeIndexByRegistration(int registrationId) const {
    for (size_t i = 0; i < grades.size(); i++) {
        if (grades[i].getRegistrationId() == registrationId) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

bool AcademicOperations::addCourse(const Course& course) {
    if (course.getCourseCode().empty()) {
        return false;
    }
    if (findCourseIndex(course.getCourseCode()) != -1) {
        return false;
    }
    courses.push_back(course);
    return true;
}

bool AcademicOperations::addPrerequisiteToCourse(const std::string& courseCode, const std::string& prereqCode) {
    int idx = findCourseIndex(courseCode);
    if (idx == -1) {
        return false;
    }
    courses[idx].addPrerequisite(prereqCode);
    return true;
}

void AcademicOperations::listCourses() const {
    for (size_t i = 0; i < courses.size(); i++) {
        courses[i].displayDetails();
    }
}

bool AcademicOperations::addSemester(const Semester& semester) {
    if (findSemesterIndex(semester.getSemesterId()) != -1) {
        return false;
    }
    semesters.push_back(semester);
    return true;
}

bool AcademicOperations::addOffering(const OfferingRecord& offering) {
    if (findOfferingIndex(offering.offeringId) != -1) {
        return false;
    }
    if (findCourseIndex(offering.courseCode) == -1) {
        return false;
    }
    if (findSemesterIndex(offering.semesterId) == -1) {
        return false;
    }
    offerings.push_back(offering);
    return true;
}

bool AcademicOperations::registerStudentForCourse(
    const std::string& studentId,
    int offeringId,
    const std::string& currentDate,
    bool hasFinancialClearance,
    const std::vector<std::string>& completedCourses,
    std::string& messageOut) {

    if (!hasFinancialClearance) {
        messageOut = "Registration denied: financial clearance required.";
        return false;
    }

    int offIdx = findOfferingIndex(offeringId);
    if (offIdx == -1) {
        messageOut = "Registration denied: course offering not found.";
        return false;
    }

    OfferingRecord& off = offerings[offIdx];
    if (off.enrolledCount >= off.capacity) {
        messageOut = "Registration denied: course offering is full.";
        return false;
    }

    int semIdx = findSemesterIndex(off.semesterId);
    if (semIdx == -1 || !semesters[semIdx].isRegistrationOpen(currentDate)) {
        messageOut = "Registration denied: registration window is closed.";
        return false;
    }

    int courseIdx = findCourseIndex(off.courseCode);
    if (courseIdx == -1 || !courses[courseIdx].getIsActive()) {
        messageOut = "Registration denied: course is inactive or missing.";
        return false;
    }

    if (!courses[courseIdx].isPrerequisiteMet(completedCourses)) {
        messageOut = "Registration denied: prerequisites not satisfied.";
        return false;
    }

    for (size_t i = 0; i < registrations.size(); i++) {
        if (registrations[i].getStudentId() == studentId &&
            registrations[i].getOfferingId() == offeringId &&
            registrations[i].getStatus() == "ENROLLED") {
            messageOut = "Registration denied: already enrolled in this offering.";
            return false;
        }
    }

    Registration reg(nextRegistrationId++, studentId, offeringId, currentDate, "ENROLLED");
    registrations.push_back(reg);
    off.enrolledCount += 1;
    messageOut = "Registration successful.";
    return true;
}

bool AcademicOperations::dropStudentCourse(int registrationId,
                                           const std::string& currentDate,
                                           std::string& messageOut) {
    int regIdx = findRegistrationIndex(registrationId);
    if (regIdx == -1) {
        messageOut = "Drop failed: registration record not found.";
        return false;
    }

    Registration& reg = registrations[regIdx];
    int offIdx = findOfferingIndex(reg.getOfferingId());
    if (offIdx != -1) {
        int semIdx = findSemesterIndex(offerings[offIdx].semesterId);
        if (semIdx != -1 && !semesters[semIdx].isRegistrationOpen(currentDate)) {
            messageOut = "Drop failed: drop/add period is closed.";
            return false;
        }
    }

    if (!reg.dropCourse()) {
        messageOut = "Drop failed: registration is not currently enrolled.";
        return false;
    }

    if (offIdx != -1 && offerings[offIdx].enrolledCount > 0) {
        offerings[offIdx].enrolledCount -= 1;
    }

    messageOut = "Course dropped successfully.";
    return true;
}

bool AcademicOperations::assignOrUpdateGrade(int registrationId,
                                             double score,
                                             const std::string& facultyId,
                                             const std::string& dateEntered,
                                             std::string& messageOut) {
    if (score < 0.0 || score > 100.0) {
        messageOut = "Grade rejected: score must be between 0 and 100.";
        return false;
    }

    int regIdx = findRegistrationIndex(registrationId);
    if (regIdx == -1 || registrations[regIdx].getStatus() != "ENROLLED") {
        messageOut = "Grade rejected: valid enrolled registration not found.";
        return false;
    }

    int existingGradeIdx = findGradeIndexByRegistration(registrationId);
    if (existingGradeIdx != -1) {
        grades[existingGradeIdx].update(score, facultyId, dateEntered);
        messageOut = "Grade updated.";
        return true;
    }

    Grade newGrade(nextGradeId++, registrationId, score, facultyId, dateEntered);
    grades.push_back(newGrade);
    messageOut = "Grade assigned.";
    return true;
}

void AcademicOperations::listRegistrationsForStudent(const std::string& studentId) const {
    for (size_t i = 0; i < registrations.size(); i++) {
        if (registrations[i].getStudentId() == studentId) {
            registrations[i].displayDetails();
        }
    }
}

void AcademicOperations::listGrades() const {
    for (size_t i = 0; i < grades.size(); i++) {
        grades[i].displayDetails();
    }
}