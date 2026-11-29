#pragma once
#include "Person.h"

class Faculty : public Person {
private:
    string facultyId;
    string departmentId;
    string rank;

public:
    Faculty(string id, string first, string last,
            string mail, string phone,
            string facultyID, string department,
            string facultyRank);

    void viewAssignedCourses() const;
    void displayDetails() const override;
};