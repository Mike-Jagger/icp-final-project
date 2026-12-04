#include "Department.h"
#include <iostream>
using namespace std;

Department::Department(string id, string name, string location) {
    departmentId = id;
    departmentName = name;
    officeLocation = location;
}

void Department::updateDepartment(string name, string location) {
    departmentName = name;
    officeLocation = location;
}

void Department::displayDepartment() const {
    cout << "\n===== DEPARTMENT =====\n";
    cout << "ID: " << departmentId << endl;
    cout << "Name: " << departmentName << endl;
    cout << "Location: " << officeLocation << endl;
}