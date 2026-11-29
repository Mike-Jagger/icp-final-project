#include "Faculty.h"
#include <iostream>
using namespace std;

Faculty::Faculty(string id, string first, string last,
                 string mail, string phone,
                 string facultyID, string department,
                 string facultyRank)
    : Person(id, first, last, mail, phone) {

    facultyId = facultyID;
    departmentId = department;
    rank = facultyRank;
}

void Faculty::viewAssignedCourses() const {
    cout << "Viewing assigned courses for "
         << getFullName() << endl;
}

void Faculty::displayDetails() const {
    cout << "\n===== FACULTY DETAILS =====\n";
    cout << "Faculty ID: " << facultyId << endl;
    cout << "Name: " << getFullName() << endl;
    cout << "Department: " << departmentId << endl;
    cout << "Rank: " << rank << endl;
}