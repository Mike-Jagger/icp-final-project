#pragma once
#include <string>
using namespace std;

class Person {
protected:
    string personID;
    string firstName;
    string lastName;
    string email;
    string phoneNumber;

public:
    Person(string id, string first, string last,
           string mail, string phone);

    virtual ~Person() = default;

    string getPersonID() const;
    string getFullName() const;
    string getEmail() const;

    void setEmail(string newEmail);
    void setPhoneNumber(string newPhone);

    virtual void displayDetails() const;
};