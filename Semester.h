// File: src/models/Semester.h
// Folder: src/models/

#ifndef SEMESTER_H
#define SEMESTER_H

#include <string>

class Semester {
private:
  int semesterId;
  std::string name;
  std::string academicYear;
  std::string startDate;
  std::string endDate;
  std::string regOpenDate;
  std::string regCloseDate;
  bool isCurrent;

public:
    Semester();
    Semester(int id, const std::string& semName, const std::string& acadYear, const std::string& start, const std::string& end, const std::string& regOpen, const std::string& regClose, bool current = false);

    int getSemesterId() const;
    std::string getName() const;
    std::string getAcademicYear() const;
    std::string getStartDate() const;
    std::string getEndDate() const;
    std::string getRegOpenDate() const;
    std::string getRegCloseDate() const;
    bool getIsCurrent() const;

    void setCurrent(bool current);
    void setRegistrationWindow(const std::string& regOpen, const std::string& regClose);

    bool isRegistrationOpen(const std::string& currentDate) const;
    void displayDetails() const;
};

#endif