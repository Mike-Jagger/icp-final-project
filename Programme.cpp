#include "Programme.h"
#include <iostream>
using namespace std;

Programme::Programme(int id, string name,
                     string department, int years) {
    programmeId = id;
    programmeName = name;
    departmentId = department;
    duration = years;
}

void Programme::updateProgramme(string name, int years) {
    if (years <= 0) {
        cout << "Duration must be greater than zero." << endl;
        return;
    }

    programmeName = name;
    duration = years;
}

void Programme::displayProgramme() const {
    cout << "\n===== PROGRAMME =====\n";
    cout << "ID: " << programmeId << endl;
    cout << "Name: " << programmeName << endl;
    cout << "Department: " << departmentId << endl;
    cout << "Duration: " << duration << " years" << endl;
}