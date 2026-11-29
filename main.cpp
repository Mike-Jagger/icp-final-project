#include <iostream>
#include <vector>

#include "Person.h"
#include "Student.h"
#include "Faculty.h"
#include "AdminStaff.h"
#include "Department.h"
#include "Programme.h"

using namespace std;

int main() {

    cout << "=====================================\n";
    cout << " UNIVERSITY ACADEMIC RECORD SYSTEM\n";
    cout << "=====================================\n";

    // Creating a Student object
    Student student(
        "P001", "Ama", "Mensah",
        "ama@example.com", "0200000000",
        "ASH1001", 101, 2025, true
    );

    // Creating a Faculty object
    Faculty faculty(
        "P002", "Kojo", "Owusu",
        "kojo@example.com", "0240000000",
        "FAC014", "CS", "Senior Lecturer"
    );

    // Creating an AdminStaff object
    AdminStaff admin(
        "P003", "Esi", "Boateng",
        "esi@example.com", "0260000000",
        "ADM008", "REG", "Records Officer"
    );

    // Creating a Department object
    Department department(
        "CS", "Computer Science", "Academic Block"
    );

    // Creating a Programme object
    Programme programme(
        101, "BSc Computer Science", "CS", 4
    );

    // Demonstrating polymorphism
    vector<Person*> people = {
        &student,
        &faculty,
        &admin
    };

    cout << "\n========== PEOPLE RECORDS ==========\n";

    for (Person* person : people) {

        person->displayDetails();

        cout << "-----------------------------------\n";
    }

    // Display department
    department.displayDepartment();

    // Display programme
    programme.displayProgramme();

    cout << "\n=====================================\n";
    cout << " SYSTEM TEST COMPLETED SUCCESSFULLY\n";
    cout << "=====================================\n";

    return 0;
}