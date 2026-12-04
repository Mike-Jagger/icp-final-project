#ifndef COURSE_H
#define COURSE_H
//header file contains just definitions, implementations not present yet. 
#include <string>
#include <vector>

//the course class 
class Course {
  //members are courseCode, title description, creditHours, level, departmentid, isactive and prerequisites. 
private:
    std::string courseCode;
    std::string title;
    std::string description;
    int creditHours;
    int level;
    std::string departmentId;
    bool isActive;
    std::vector<std::string> prerequisites;

public:
    Course();  
    //constructors use references for more efficiency. 
    Course(const std::string& code, const std::string& courseTitle, const std::string& desc, int credits, int courseLevel, const std::string& deptId, bool active = true);

           //setters and getters made const so changing is not possible. 
    std::string getCourseCode() const;
    std::string getTitle() const;
    std::string getDescription() const;
    int getCreditHours() const;
    int getLevel() const;
    std::string getDepartmentId() const;
    bool getIsActive() const;

    void setTitle(const std::string& newTitle);
    void setDescription(const std::string& newDesc);
    void setCreditHours(int credits);
    void setLevel(int newLevel);
    void setActive(bool active);

    void addPrerequisite(const std::string& prereqCode);
    bool hasPrerequisite() const;
    const std::vector<std::string>& getPrerequisites() const;
    bool isPrerequisiteMet(const std::vector<std::string>& completedCourseCodes) const;

    void displayDetails() const;
};

#endif