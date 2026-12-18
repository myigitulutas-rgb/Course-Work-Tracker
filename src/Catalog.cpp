#include "Catalog.h"
#include "Course.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>


// private function
int Catalog::findCourseIndex(const string& code) const {
	for (int i = 0; i < int(courses.size()); ++i) {
		if (courses[i].getCode() == code) {
			return i;
		}
	}
	return -1;
}

// public functions
Catalog::Catalog() {}


bool Catalog::loadFromFile(const string& coursesFile, const string& prereqsFile)
{
	ifstream coursesStream;
	ifstream prereqsStream;

	coursesStream.open(coursesFile.c_str());
	if (coursesStream.fail())
	{
		cout << "Error : Unable to open file " << coursesFile << endl;
		return false;
	}

	prereqsStream.open(prereqsFile.c_str());
	if (prereqsStream.fail())
	{
		cout << "Error : Unable to open file " << prereqsFile << endl;
		return false;
	}

	string line;

	while (getline(coursesStream, line))
	{
		if (line.empty() || line[0] == '#') {
			continue;
		}

		else {
			istringstream iss(line);
			string code, name;
			int credits;

			iss >> code >> name >> credits;
			addCourse(code, name, credits);
		}
	}

	while (getline(prereqsStream, line))
	{
		if (line.empty() || line[0] == '#') {
			continue;
		}
		else {
			istringstream iss(line);
			string prereqCode, courseCode;
			iss >> prereqCode >> courseCode;
			setPrerequisite(prereqCode, courseCode);
		}
	}
	
	return true; 
		
}

void Catalog::addCourse(string code, string name, int credits) {

	if (findCourseIndex(code) != -1) {
		cout << "Course " << code << " already exists." << endl;
		return;
	}
	
	Course newCourse(code, name, credits);
	courses.push_back(newCourse);

}


// This  function works after evey course is added to courses vector so that we can find the index of both courses at least in the loadFromFile function. 
bool Catalog::setPrerequisite(string prereqCode, string courseCode) {
	int prereqIndex = findCourseIndex(prereqCode);
	int courseIndex = findCourseIndex(courseCode);
	if (prereqIndex == -1 || courseIndex == -1) {
		if (prereqIndex == -1) {
			cout << "Course not found: " << prereqCode << endl;
		}
		if (courseIndex == -1) {
			cout << "Course not found: " << courseCode << endl;
		}

		return false;
	}

	vector <string> prereqs = courses[courseIndex].getPrerequisites();
	vector <string> unlocked = courses[courseIndex].getUnlockedCourses();
	

	
	bool createsCycle = false;
	if (prereqCode == courseCode) {
		createsCycle = true;
	}
	else {
		
		vector<vector<string>> allUnlocked = findUnlockedCourses(courseCode, courses.size());
		
		for (int i = 0; i < int(allUnlocked.size()); ++i) {

			for (int j = 0; j < int(allUnlocked[i].size()); ++j) {
				if (allUnlocked[i][j] == prereqCode) {
					createsCycle = true;
					break;
				}
			}

			if (createsCycle) 
				break;
		}
	}

	if (createsCycle ) {
		cout << "Adding this relationship would create a cycle." << endl;
		return false;
	}

	bool alreadyPrereq = false;

	for (int i = 0; i < int(prereqs.size()); ++i) {
		if (prereqs[i] == prereqCode) {
			alreadyPrereq = true;
			break;
		}
	}

	if (alreadyPrereq) {
		cout << "Relationship already exists." << endl;
		return false;
	}

	
	courses[courseIndex].addPrerequisite(prereqCode);
	courses[prereqIndex].addUnlockedCourse(courseCode);
	return true;
}


vector<vector<string>> Catalog::findPrerequisites(const string& code, int levels) const {
	vector<vector<string>> result(levels);
	int courseIndex = findCourseIndex(code);
	if (courseIndex == -1) {
		return result;
	 }
	else if (levels <=  0)
	{
		vector<vector<string>> empty(1);
		return empty;
	}
	result[0] = courses[courseIndex].getPrerequisites();
	if (levels == 1)
	{
		return result;
	}
	else {
		vector<vector<string>> temp;
		int len = int(result[0].size());
		for (int i = 0; i < len; ++i) {
			temp = findPrerequisites(result[0][i], levels - 1);
				for (int j = 0; j < int(temp.size()); ++j) {
					if( j + 1  < levels )
						result[j + 1].insert(result[j + 1].end(), temp[j].begin(), temp[j].end());
				}

		}

	}

	return result;

}

	
	


vector<vector<string>> Catalog::findUnlockedCourses(const string& code, int levels) const
{
	vector<vector<string>> result(levels);
	int courseIndex = findCourseIndex(code);
	if (courseIndex == -1) {
		return result;
	}
	else if (levels <= 0)
	{
		vector<vector<string>> empty(1);
		return empty;
	}
	result[0] = courses[courseIndex].getUnlockedCourses();
	if (levels == 1)
	{
			return result;
	}
	else {
			vector<vector<string>> temp;
			int len = int(result[0].size());
			for (int i = 0; i < len; ++i) {
				temp = findUnlockedCourses(result[0][i], levels - 1);
				for (int j = 0; j < int(temp.size()); ++j) {
					if (j + 1 < levels)
						result[j + 1].insert(result[j + 1].end(), temp[j].begin(), temp[j].end());
				}
			}
		}
	return result;
}



void Catalog::displayCourse(const string& code) const {

	int courseIndex = findCourseIndex(code);
	if (courseIndex == -1) {
		cout << "Course not found: " << code << endl;
		return;
	}
	else
	{
		cout << "Code: " << courses[courseIndex].getCode() << endl;
		cout << "Name: " << courses[courseIndex].getName() << endl;
		cout << "Credits: " << courses[courseIndex].getCredits() << endl;
		cout << "Prerequisites: "; 
		int len = int(courses[courseIndex].getPrerequisites().size());
		if (len > 0) {
			vector<string> prereqs = courses[courseIndex].getPrerequisites();
			for (int i = 0; i < len ; ++i) {
				if (i == int(prereqs.size()) - 1 ) {
					cout << prereqs[i] << endl;
				}
				else {
					cout << prereqs[i] << ", ";
				}
			}
		}
		else {
			cout << "None" << endl;
		}

		cout << "Unlocked Courses: ";

		len = int(courses[courseIndex].getUnlockedCourses().size());

		if (len == 0) {
			cout << "None" << endl;
		}
		else 
		{
			vector<string> unlocked = courses[courseIndex].getUnlockedCourses();
			for (int i = 0; i < len; ++i) {
				if (i == int(unlocked.size()) - 1) {
					cout << unlocked[i] << endl;
				}
				else {
					cout << unlocked[i] << ", ";
				}
			}
		}
	}
}

void Catalog::printPrerequisites(const string& code, int levels) const {
	vector<vector<string>> prereqs = findPrerequisites(code, levels);
	
	cout << "Prerequisites of " << code << " (up to " << levels << " levels):" << endl;

	bool hasPrereqs = false;
	for (int j = 0; j < int(prereqs.size()); j++) {
		if (!prereqs[j].empty()) {
			hasPrereqs = true;
			break;
		}
	}

	if (prereqs.empty()) {
		cout << "No prerequisites for " << code << "." << endl;
	}
	else if (!hasPrereqs) {
		cout << "No prerequisites for " << code << "." << endl;
	}
	else {
		for (int i = 0; i < int(prereqs.size()); ++i) {
			cout << "Level " << i + 1 << ": ";
			if (prereqs[i].empty()) {
				cout << "None" << endl;
			}
			else {
				for (int j = 0; j < int(prereqs[i].size()); ++j) {
					if (j == int(prereqs[i].size()) - 1) {
						cout << prereqs[i][j] << endl;
					}
					else {
						cout << prereqs[i][j] << ", ";
					}
				}
			}
		}
	}
}

void Catalog::printUnlockedCourses(const string& code, int levels) const {
	vector<vector<string>> unlocked = findUnlockedCourses(code, levels);

	cout << "Courses unlocked by " << code << " (up to " << levels << " levels):" << endl;

	
	bool hasUnlocked = false;
	for (int j = 0; j < int(unlocked.size()); j++) {

		if (!unlocked[j].empty()) {
			hasUnlocked = true;
			break;
		}
	}

	if (unlocked.empty()) {
		cout << "No courses unlocked by " << code << "." << endl;
	}
	else if (!hasUnlocked) {
		cout << "No courses unlocked by " << code << "." << endl;
	}
	else {

		for (int i = 0; i < int(unlocked.size()); ++i) {
			cout << "Level " << i + 1 << ": ";
			if (unlocked[i].empty()) {
				cout << "None" << endl;
			}
			else {
				for (int j = 0; j < int(unlocked[i].size()); ++j) {
					if (j == int(unlocked[i].size()) - 1) {
						cout << unlocked[i][j] << endl;
					}
					else {
						cout << unlocked[i][j] << ", ";
					}
				}
			}
		}
	}
}
