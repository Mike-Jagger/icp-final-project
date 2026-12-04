#pragma once
// The logged-in user. Filled by frmLogin and passed to every form.

namespace UARMS {
    using namespace System;

    public ref class User {
    public:
        int id;
        String^ fName;
        String^ lName;
        String^ email;
        int roleNum;        // 1 = Admin staff, 2 = Faculty, 3 = Student
        String^ studentId;  // set only when roleNum == 3
        String^ facultyId;  // set only when roleNum == 2

        User() {
            id = 0; roleNum = 0;
            fName = ""; lName = ""; email = ""; studentId = ""; facultyId = "";
        }

        bool IsAdmin() { return roleNum == 1; }
        bool IsFaculty() { return roleNum == 2; }
        bool IsStudent() { return roleNum == 3; }
        String^ FullName() { return fName + " " + lName; }

        String^ RoleName() {
            if (roleNum == 1) return "Admin Staff";
            if (roleNum == 2) return "Faculty";
            if (roleNum == 3) return "Student";
            return "Unknown";
        }
    };
}
