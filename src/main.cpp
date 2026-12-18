#include "Catalog.h"
#include <iostream>
#include <string>
using namespace std;

int main() {
    Catalog catalog;

    string coursesFile, prereqsFile;
    cout << "Enter courses file name:" << endl;
    cin >> coursesFile;
    cout << "Enter prerequisites file name:" << endl;
    cin >> prereqsFile;

    if (!catalog.loadFromFile(coursesFile, prereqsFile)) {
        return 1;
    }
    cout << "Catalog loaded successfully!" << endl;

    int choice;
    string code, code2, name;
    int levels, credits;

    do {
        cout << "Menu:" << endl;
        cout << "1. Display course information" << endl;
        cout << "2. Find prerequisites of a course" << endl;
        cout << "3. Find courses unlocked by a course" << endl;
        cout << "4. Add a new course" << endl;
        cout << "5. Add a prerequisite relationship" << endl;
        cout << "6. Exit" << endl;
        cout << "Enter choice:" << endl;
        cin >> choice;

        if (choice == 1) {
            cout << "Enter course code:" << endl;
            cin >> code;
            catalog.displayCourse(code);
        }
        else if (choice == 2) {
            cout << "Enter course code:" << endl;
            cin >> code;
            cout << "Enter number of levels to search:" << endl;
            cin >> levels;
            catalog.printPrerequisites(code, levels);
        }
        else if (choice == 3) {
            cout << "Enter course code:" << endl;
            cin >> code;
            cout << "Enter number of levels to search:" << endl;
            cin >> levels;
            catalog.printUnlockedCourses(code, levels);
        }
        else if (choice == 4) {
            cout << "Enter course code:" << endl;
            cin >> code;
            cout << "Enter course name:" << endl;
            cin >> name;
            cout << "Enter credits:" << endl;
            cin >> credits;
            catalog.addCourse(code, name, credits);
        }
        else if (choice == 5) {
            cout << "Enter prerequisite course code:" << endl;
            cin >> code;
            cout << "Enter dependent course code:" << endl;
            cin >> code2;
            if (catalog.setPrerequisite(code, code2)) {
                cout << "Relationship added successfully." << endl;
            } else {
                cout << "Failed to add relationship." << endl;
            }
        }
        else if (choice == 6) {
            cout << "Goodbye!" << endl;
        }
        else {
            cout << "Invalid choice." << endl;
        }
    } while (choice != 6);

    return 0;
}
