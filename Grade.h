// File: src/models/Grade.h
// Folder: src/models/

#ifndef GRADE_H
#define GRADE_H

#include <string>

class Grade {
private:
    int gradeId;
    int registrationId;
    double score;
    std::string enteredBy;
    std::string dateEntered;

public:
    Grade();
    Grade(int id, int regId, double gradeScore, const std::string& facultyId, const std::string& date);

    int getGradeId() const;
    int getRegistrationId() const;
    double getScore() const;
    std::string getEnteredBy() const;
    std::string getDateEntered() const;

    std::string getLetterGrade() const;
    double getGradePoint() const;

    void assign(double newScore, const std::string& facultyId, const std::string& date);
    void update(double newScore, const std::string& facultyId, const std::string& date);

    void displayDetails() const;
};

#endif