#include "AcademicStanding.h"

AcademicStanding::AcademicStanding()
    : standingId(0), studentId(""), semesterId(0), semesterGPA(0.0), cumulativeGPA(0.0),
    deanListStatus(false), probationStatus(false) {}

AcademicStanding::AcademicStanding(const std::string& student, int semester)
    : standingId(0), studentId(student), semesterId(semester), semesterGPA(0.0), cumulativeGPA(0.0),
    deanListStatus(false), probationStatus(false) {}

std::string AcademicStanding::getStudentId() const { return studentId; }
int AcademicStanding::getSemesterId() const { return semesterId; }
double AcademicStanding::getSemesterGPA() const { return semesterGPA; }
double AcademicStanding::getCumulativeGPA() const { return cumulativeGPA; }

double AcademicStanding::calculateGPA(const std::vector<CourseResult>& results) {
    double qualityPoints = 0.0;
    int credits = 0;
    for (const CourseResult& r : results) {
        qualityPoints += r.gradePoint * r.creditHours;
        credits += r.creditHours;
    }
    if (credits == 0) return 0.0;
    return qualityPoints / credits;
}

int AcademicStanding::creditsEarned(const std::vector<CourseResult>& results) {
    int credits = 0;
    for (const CourseResult& r : results) {
        if (r.gradePoint > 0.0) credits += r.creditHours;
    }
    return credits;
}

int AcademicStanding::creditsAttempted(const std::vector<CourseResult>& results) {
    int credits = 0;
    for (const CourseResult& r : results) credits += r.creditHours;
    return credits;
}

void AcademicStanding::evaluate(const std::vector<CourseResult>& semesterResults,
    const std::vector<CourseResult>& cumulativeResults,
    const StandingRules& rules) {
    semesterGPA = calculateGPA(semesterResults);
    cumulativeGPA = calculateGPA(cumulativeResults);
    deanListStatus = !semesterResults.empty() && semesterGPA >= rules.deansListMinGpa;
    probationStatus = !cumulativeResults.empty() && cumulativeGPA < rules.probationBelowCgpa;
}

bool AcademicStanding::checkDeanList() const { return deanListStatus; }
bool AcademicStanding::checkProbation() const { return probationStatus; }

std::string AcademicStanding::classifyDegree(double cgpa, const StandingRules& rules) {
    if (cgpa >= rules.firstClassMin)     return "First Class";
    if (cgpa >= rules.secondUpperMin)    return "Second Class (Upper Division)";
    if (cgpa >= rules.secondLowerMin)    return "Second Class (Lower Division)";
    if (cgpa >= rules.thirdClassMin)     return "Third Class";
    if (cgpa >= rules.graduationMinCgpa) return "Pass";
    return "Not eligible";
}
