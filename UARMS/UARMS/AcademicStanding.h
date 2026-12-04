#pragma once
// UML class: AcademicStanding. Thresholds come from the `settings` table instead of being hard-coded.
#include <string>
#include <vector>

// One graded course: its credits and the grade point from Grade class.
struct CourseResult {
    int creditHours;
    double gradePoint;
};

// Thresholds loaded from the database `settings` table.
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

    // GPA = sum(gradePoint x credits) / sum(credits)
    static double calculateGPA(const std::vector<CourseResult>& results);
    
    // Credits with a passing grade (grade point above 0)
    static int creditsEarned(const std::vector<CourseResult>& results);
    static int creditsAttempted(const std::vector<CourseResult>& results);

    // Works out semester GPA, CGPA, Dean's List and probation in one call.
    void evaluate(const std::vector<CourseResult>& semesterResults,
        const std::vector<CourseResult>& cumulativeResults,
        const StandingRules& rules);

    bool checkDeanList() const;
    bool checkProbation() const;

    // First Class, Second Class (Upper Division), ... from the CGPA
    static std::string classifyDegree(double cgpa, const StandingRules& rules);
};
