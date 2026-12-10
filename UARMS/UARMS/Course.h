#ifndef COURSE_H
#define COURSE_H
#include <string>
#include <vector>

class Course {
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
    Course(const std::string& code, const std::string& courseTitle, const std::string& desc, int credits, int courseLevel, const std::string& deptId, bool active = true);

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