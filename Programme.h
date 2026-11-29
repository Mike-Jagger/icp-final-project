#pragma once
#include <string>
using namespace std;

class Programme {
private:
    int programmeId;
    string programmeName;
    string departmentId;
    int duration;

public:
    Programme(int id, string name, string department, int years);

    void updateProgramme(string name, int years);
    void displayProgramme() const;
};