// File: src/models/Grade.cpp
// Folder: src/models/

#include "Grade.h"
#include <iostream>

Grade::Grade()
    : gradeId(0), registrationId(0), score(0.0), enteredBy(""), dateEntered("") {}

Grade::Grade(int id, int regId,  double gradeScore,  const std::string& facultyId, const std::string& date) : gradeId(id), registrationId(regId), score(gradeScore), enteredBy(facultyId), dateEntered(date) {}

int Grade::getGradeId() const { return gradeId; }
int Grade::getRegistrationId() const { return registrationId; }
double Grade::getScore() const { return score; }
std::string Grade::getEnteredBy() const { return enteredBy; }
std::string Grade::getDateEntered() const { return dateEntered; }

std::string Grade::getLetterGrade() const {
    if (score >= 85.0) return "A+";
    if (score >= 80.0) return "A";
    if (score >= 75.0) return "B+";
    if (score >= 70.0) return "B";
    if (score >= 65.0) return "C+";
    if (score >= 60.0) return "C";
    if (score >= 55.0) return "D+";
    if (score >= 50.0) return "D";
    return "F";
}

double Grade::getGradePoint() const {
    if (score >= 85.0) return 4.0;
    if (score >= 80.0) return 4.0;
    if (score >= 75.0) return 3.5;
    if (score >= 70.0) return 3.0;
    if (score >= 65.0) return 2.5;
    if (score >= 60.0) return 2.0;
    if (score >= 55.0) return 1.5;
    if (score >= 50.0) return 1.0;
    return 0.0;
}

void Grade::assign(double newScore, const std::string& facultyId, const std::string& date) {
    if (newScore < 0.0 || newScore > 100.0) {
        return;
    }
    score = newScore;
    enteredBy = facultyId;
    dateEntered = date;
}

void Grade::update(double newScore, const std::string& facultyId, const std::string& date) {
    assign(newScore, facultyId, date);
}

void Grade::displayDetails() const {
    std::cout << "Grade #" << gradeId
              << " | Reg #" << registrationId
              << " | Score: " << score
              << " | Letter: " << getLetterGrade()
              << " | GP: " << getGradePoint()
              << " | By: " << enteredBy
              << " (" << dateEntered << ")\n";
}