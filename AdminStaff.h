#pragma once
#include "Person.h"

class AdminStaff : public Person {
private:
    string staffId;
    string departmentId;
    string role;

public:
    AdminStaff(string id, string first, string last,
               string mail, string phone,
               string staffID, string department,
               string staffRole);

    void manageRecords() const;
    void displayDetails() const override;
};