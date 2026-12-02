#include "Course.h"
#include <iostream>

//initialization of the two constructors. 
Course::Course(): courseCode(""), title(""), description(""), creditHours(0), level(100), departmentId(""), isActive(true) {}

Course::Course(const std::string& code, const std::string& courseTitle, const std::string& desc, int credits, int courseLevel, const std::string& deptId, bool active): courseCode(code), title(courseTitle), description(desc), creditHours(credits), level(courseLevel), departmentId(deptId), isActive(active) {}

//implementation of the getters and setters. 
std::string Course::getCourseCode() const { return courseCode; }
std::string Course::getTitle() const { return title; }
std::string Course::getDescription() const { return description; }
int Course::getCreditHours() const { return creditHours; }
int Course::getLevel() const { return level; }
std::string Course::getDepartmentId() const { return departmentId; }
bool Course::getIsActive() const { return isActive; }

void Course::setTitle(const std::string& newTitle) { title = newTitle; }
void Course::setDescription(const std::string& newDesc) { description = newDesc; }
void Course::setCreditHours(int credits) {
    if (credits > 0) {
        creditHours = credits; //credithours are initialized once they are greater than 0.
    }
}


void Course::setLevel(int newLevel) {
    if (newLevel >= 100) {
        level = newLevel;
    } //newlevel is also initialized when it is beyond or equal to level 100. 
}


void Course::setActive(bool active) { isActive = active; }
//active state showing that the course is an active one. 


//adding preprequisites.  using a vector for the prerequisites. 
void Course::addPrerequisite(const std::string& prereqCode) {
    if (prereqCode.empty() || prereqCode == courseCode) {
        return;
    }
   for (const std::string& code : prerequisites) {
    if (code == prereqCode) {
        return; 
    }
}
    prerequisites.push_back(prereqCode);
}


//checking for if we have prerequisites 
bool Course::hasPrerequisite() const {
    return !prerequisites.empty();
}



const std::vector<std::string>& Course::getPrerequisites() const {
    return prerequisites;
}


bool Course::isPrerequisiteMet(const std::vector<std::string>& completedCourseCodes) const {
    for (const std::string& reqCode : prerequisites) {
        bool found = false;
        for (const std::string& doneCode : completedCourseCodes) {
            if (doneCode == reqCode) {
                found = true;
                break;
            }
        }
        if (!found) {
            return false;
        }
    }
    return true;
}
void Course::displayDetails() const {
    std::cout << "[" << courseCode << "] " << title
              << " | Credits: " << creditHours
              << " | Level: " << level
              << " | Dept: " << departmentId
              << " | Status: " << (isActive ? "Active" : "Inactive") << "\n";
}