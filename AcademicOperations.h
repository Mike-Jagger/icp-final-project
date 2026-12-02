

#ifndef ACADEMIC_OPERATIONS_H
#define ACADEMIC_OPERATIONS_H

#include "../models/Course.h"
#include "../models/Semester.h"
#include "../models/Registration.h"
#include "../models/Grade.h"
#include <string>
#include <vector>

struct OfferingRecord {
    int offeringId;
    std::string courseCode;
    int semesterId;
    std::string facultyId;
    int capacity;
    int enrolledCount;
};

class AcademicOperations {
private:
    std::vector<Course> courses;
    std::vector<Semester> semesters;
    std::vector<OfferingRecord> offerings;
    std::vector<Registration> registrations;
    std::vector<Grade> grades;
    int nextRegistrationId;
    int nextGradeId;

    int findCourseIndex(const std::string& courseCode) const;
    int findSemesterIndex(int semesterId) const;
    int findOfferingIndex(int offeringId) const;
    int findRegistrationIndex(int registrationId) const;
    int findGradeIndexByRegistration(int registrationId) const;

public:
    AcademicOperations();

    // Course management: allows addition of course, adding prerequisite courses and listing the available courses
    bool addCourse(const Course& course);
    bool addPrerequisiteToCourse(const std::string& courseCode, const std::string& prereqCode);
    void listCourses() const;

    // Semester & offering setup for testing/integration
    bool addSemester(const Semester& semester);
    bool addOffering(const OfferingRecord& offering);

    // Course registration & drop
    bool registerStudentForCourse(const std::string& studentId, int offeringId, const std::string& currentDate, bool hasFinancialClearance, const std::vector<std::string>& completedCourses, std::string& messageOut);

    bool dropStudentCourse(int registrationId, const std::string& currentDate,  std::string& messageOut);

    // Grade assignment & update
    bool assignOrUpdateGrade(int registrationId, double score, const std::string& facultyId, const std::string& dateEntered,  std::string& messageOut);

    void listRegistrationsForStudent(const std::string& studentId) const;
    void listGrades() const;
};

#endif
