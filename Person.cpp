#include "Person.h"
#include <iostream>
using namespace std;

Person::Person(string id, string first, string last,
               string mail, string phone) {
    personID = id;
    firstName = first;
    lastName = last;
    email = mail;
    phoneNumber = phone;
}

string Person::getPersonID() const {
    return personID;
}

string Person::getFullName() const {
    return firstName + " " + lastName;
}

string Person::getEmail() const {
    return email;
}

void Person::setEmail(string newEmail) {
    email = newEmail;
}

void Person::setPhoneNumber(string newPhone) {
    phoneNumber = newPhone;
}

void Person::displayDetails() const {
    cout << "Person ID: " << personID << endl;
    cout << "Name: " << getFullName() << endl;
    cout << "Email: " << email << endl;
    cout << "Phone: " << phoneNumber << endl;
}