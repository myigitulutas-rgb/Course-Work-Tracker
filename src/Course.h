#ifndef COURSE_H
#define COURSE_H

#include <string>
#include <vector>
using namespace std;

class Course {
private:
    string code;
    string name;
    int credits;
    vector<string> prerequisites;
    vector<string> unlockedCourses;

public:
    Course(string c, string n, int cr);

    string getCode() const;
    string getName() const;
    int getCredits() const;
    vector<string> getPrerequisites() const;
    vector<string> getUnlockedCourses() const;

    void addPrerequisite(const string& prereqCode);
    void addUnlockedCourse(const string& unlockedCode);
};

#endif
