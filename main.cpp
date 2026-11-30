// main.cpp
// Purpose: Program entry point. Loads the data files, then runs the
//          repeating menu.
// Author: Bobby Oliver
//
// The facility check reads buildings.txt with its own loader, so that file
// is read twice at startup: once here for the facility building list and
// once by CampusGraph for the graph itself.

#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include "FacilityDatabase.h"
#include "DepartmentTree.h"
#include "Utils.h"
#include "CampusGraph.h"
using namespace std;

// Loads buildings.txt into a list of names so facilities can be checked
// against them. Rejects names containing '|' and duplicates (ignoring case),
// and prints warnings and one load summary.
void loadBuildingNames(const string& dataDir, vector<string>& names) {
    const string fileName = "buildings.txt";
    int accepted = 0;
    int rejected = 0;

    ifstream in(joinPath(dataDir, fileName).c_str());
    if (!in) {
        cout << "Error: could not open " << fileName
             << " - treating it as empty." << endl;
    } else {
        string line;
        int lineNumber = 0;
        while (getline(in, line)) {
            lineNumber++;
            if (lineNumber == 1 && line.size() >= 3 &&
                line.compare(0, 3, "\xEF\xBB\xBF") == 0) {
                line = line.substr(3);
            }
            if (isBlankOrComment(line)) {
                continue;
            }

            string name = trim(line);
            if (name.find('|') != string::npos) {
                cout << "Warning: " << fileName << " line " << lineNumber
                     << ": building name must not contain '|'" << endl;
                rejected++;
                continue;
            }

            bool duplicate = false;
            for (size_t i = 0; i < names.size(); i++) {
                if (equalsIgnoreCase(names[i], name)) {
                    duplicate = true;
                }
            }
            if (duplicate) {
                cout << "Warning: " << fileName << " line " << lineNumber
                     << ": duplicate building '" << name << "'" << endl;
                rejected++;
            } else {
                names.push_back(name);
                accepted++;
            }
        }
    }
    cout << fileName << ": " << accepted << " accepted, "
         << rejected << " rejected" << endl;
}

// Prints the menu. Options 1 to 11 keep the module numbering and the
// facility category report uses its Final menu number, 16. Exit is 0.
void printMenu() {
    cout << endl;
    cout << "===== Smart Campus Menu =====" << endl;
    cout << "1. View all facilities" << endl;
    cout << "2. Search facility by ID" << endl;
    cout << "3. Search facilities by name" << endl;
    cout << "4. Search facilities by category" << endl;
    cout << "5. View campus graph" << endl;
    cout << "6. Display graph counts and degrees" << endl;
    cout << "7. Find reachable buildings (BFS)" << endl;
    cout << "8. Find shortest path (BFS)" << endl;
    cout << "9. Add department" << endl;
    cout << "10. Search department" << endl;
    cout << "11. Display department hierarchy" << endl;
    cout << "12. Preorder traversal" << endl;
    cout << "13. Postorder traversal" << endl;
    cout << "14. Level-order traversal" << endl;
    cout << "15. Department statistics" << endl;
    cout << "16. Facility category report" << endl;
    cout << "17. Graph connectivity report" << endl;
    cout << "18. Exit" << endl;
    cout << "Enter choice: ";
}

// Reads one whole line and turns it into a menu number.
// Returns -1 for blank or non-numeric input, and 0 (exit) if the input
// stream has ended so we never loop forever.
int readMenuChoice() {
    string line;
    if (!getline(cin, line)) {
        return 18;
    }
    line = trim(line);
    if (line.empty() || line.size() > 3) {
        return -1;
    }
    int value = 0;
    for (size_t i = 0; i < line.size(); i++) {
        if (line[i] < '0' || line[i] > '9') {
            return -1;
        }
        value = value * 10 + (line[i] - '0');
    }
    return value;
}

int main(int argc, char* argv[]) {
    // optional command-line argument = data directory (default is the
    // current directory, where all the project files live)
    string dataDir = ".";
    if (argc > 1) {
        dataDir = argv[1];
    }

    // load in the required order: buildings, connections, facilities,
    // departments (buildings.txt is read once more for the facility check)
    vector<string> buildingNames;
    loadBuildingNames(dataDir, buildingNames);

    CampusGraph campusGraph;
    campusGraph.loadBuildings(joinPath(dataDir, "buildings.txt"));
    campusGraph.loadConnections(joinPath(dataDir, "connections.txt"));

    FacilityDatabase facilityDb;
    facilityDb.loadFromFile(dataDir, "facilities.txt", buildingNames);

    DepartmentTree departmentTree;
    departmentTree.loadFromFile(dataDir, "departments.txt");

    int choice = -1;
    while (choice != 18) {
        printMenu();
        choice = readMenuChoice();

        if (choice == 1) {
            facilityDb.displayAll();
        } else if (choice == 2) {
            cout << "Enter facility ID: ";
            string typed;
            getline(cin, typed);
            facilityDb.searchById(typed);
        } else if (choice == 3) {
            cout << "Enter facility name: ";
            string typed;
            getline(cin, typed);
            facilityDb.searchByName(typed);
        } else if (choice == 4) {
            cout << "Enter facility category: ";
            string typed;
            getline(cin, typed);
            facilityDb.searchByCategory(typed);
        } else if (choice == 5) {
            campusGraph.displayGraph();
        } else if (choice == 6) {
            campusGraph.displayCountsAndDegrees();
        } else if (choice == 7) {
            string startName;
            cout << "Enter starting building name: ";
            getline(cin, startName);
            campusGraph.findReachable(startName);
        } else if (choice == 9) {
            string name;
            string parentName;
            cout << "Enter department name: ";
            getline(cin, name);
            if(departmentTree.isEmpty())
            {
                departmentTree.addDepartment(name, "");
            }
            else
            {
                cout << "Enter parent department name: ";
                getline(cin, parentName);
                departmentTree.addDepartment(name, parentName);
            }
        } else if (choice == 10) {
            string name;
            cout << "Enter department name to search: ";
            getline(cin, name);
            departmentTree.searchDepartment(name);
        } else if (choice == 11) {
            departmentTree.displayHierarchy();
        } else if (choice == 12) {
            departmentTree.preorderTraversal();
        } else if (choice == 13) {
            departmentTree.postorderTraversal();
        } else if (choice == 14) {
            departmentTree.levelOrderTraversal();
        } else if (choice == 15) {
            departmentTree.displayStatistics();
        } else if (choice == 16) {
            facilityDb.categoryReport();
        } else if (choice == 18) {
            cout << "Goodbye." << endl;
        } else {
            cout << "Invalid choice. Please enter a number from the menu." << endl;
        }
    }

    return 0;
}
