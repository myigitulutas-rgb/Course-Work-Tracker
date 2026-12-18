#include "Course.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>

Course::Course(string c, string n, int cr) : code(c), name(n), credits(cr) {}

string Course::getCode() const {
	return code;
}

string Course::getName() const {
	return name;
}

int Course::getCredits() const {
	return credits;
}

vector<string> Course::getPrerequisites() const {
	return prerequisites;
}

vector<string> Course::getUnlockedCourses() const {
	return unlockedCourses;
}

void Course::addPrerequisite(const string& prereqCode) {
	prerequisites.push_back(prereqCode);
}

void Course::addUnlockedCourse(const string& unlockedCode) {
	unlockedCourses.push_back(unlockedCode);
}
