#include "AdminStaff.h"
#include <iostream>
using namespace std;

AdminStaff::AdminStaff(string id, string first, string last,
                       string mail, string phone,
                       string staffID, string department,
                       string staffRole)
    : Person(id, first, last, mail, phone) {

    staffId = staffID;
    departmentId = department;
    role = staffRole;
}

void AdminStaff::manageRecords() const {
    cout << getFullName()
         << " is managing academic records." << endl;
}

void AdminStaff::displayDetails() const {
    cout << "\n===== ADMIN STAFF DETAILS =====\n";
    cout << "Staff ID: " << staffId << endl;
    cout << "Name: " << getFullName() << endl;
    cout << "Department: " << departmentId << endl;
    cout << "Role: " << role << endl;
}