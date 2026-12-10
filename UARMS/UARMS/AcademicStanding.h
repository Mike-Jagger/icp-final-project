#pragma once
// Calculates academic standing using thresholds from the settings table.
#include <string>
#include <vector>

// A graded course and the credits and grade point it contributes.
struct CourseResult {
    int creditHours;
    double gradePoint;
};

// Academic thresholds loaded from the database.
struct StandingRules {
    double deansListMinGpa = 3.50;
    double probationBelowCgpa = 2.00;
    double firstClassMin = 3.60;
    double secondUpperMin = 3.00;
    double secondLowerMin = 2.50;
    double thirdClassMin = 2.00;
    double graduationMinCgpa = 2.00;
};

class AcademicStanding {
private:
    int standingId;
    std::string studentId;
    int semesterId;
    double semesterGPA;
    double cumulativeGPA;
    bool deanListStatus;
    bool probationStatus;

public:
    AcademicStanding();
    AcademicStanding(const std::string& student, int semester);

    std::string getStudentId() const;
    int getSemesterId() const;
    double getSemesterGPA() const;
    double getCumulativeGPA() const;

    // Semester GPA: (sum of grade point times credits) / total credits.
    static double calculateGPA(const std::vector<CourseResult>& results);
    
    // Credits earned for courses with a grade point above 0.
    static int creditsEarned(const std::vector<CourseResult>& results);
    static int creditsAttempted(const std::vector<CourseResult>& results);

    // Calculates GPA, CGPA, Dean's List status and probation status.
    void evaluate(const std::vector<CourseResult>& semesterResults,
        const std::vector<CourseResult>& cumulativeResults,
        const StandingRules& rules);

    bool checkDeanList() const;
    bool checkProbation() const;

    // Class designation based on the student's CGPA.
    static std::string classifyDegree(double cgpa, const StandingRules& rules);
};
