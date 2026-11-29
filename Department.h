#pragma once
#include <string>
using namespace std;

class Department {
private:
    string departmentId;
    string departmentName;
    string officeLocation;

public:
    Department(string id, string name, string location);

    void updateDepartment(string name, string location);
    void displayDepartment() const;
};