#ifndef CATALOG_H
#define CATALOG_H

#include "Course.h"
#include <string>
#include <vector>
using namespace std;

class Catalog {
private:
    vector<Course> courses;
    int findCourseIndex(const string& code) const;

public:
    Catalog();

    bool loadFromFile(const string& coursesFile, const string& prereqsFile);
    void addCourse(string code, string name, int credits);
    bool setPrerequisite(string prereqCode, string courseCode);

    vector<vector<string>> findPrerequisites(const string& code, int levels) const;
    vector<vector<string>> findUnlockedCourses(const string& code, int levels) const;

    void displayCourse(const string& code) const;
    void printPrerequisites(const string& code, int levels) const;
    void printUnlockedCourses(const string& code, int levels) const;
};

#endif
