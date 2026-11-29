// FacilityDatabase.cpp
// Purpose: Implementation of the facility database (file loading with
//          validation, display, and ID search through the hash table).
// Author: Bobby Oliver

#include "FacilityDatabase.h"
#include "Utils.h"
#include <iostream>
#include <fstream>
#include <sstream>

using namespace std;

// Looks for a building name (ignoring case) in the accepted building list.
// Returns the spelling from the list, or "" if it is not there.
static string findBuilding(const vector<string>& buildings, const string& name) {
    for (size_t i = 0; i < buildings.size(); i++) {
        if (equalsIgnoreCase(buildings[i], name)) {
            return buildings[i];
        }
    }
    return "";
}

FacilityDatabase::FacilityDatabase() {
    // table and vector start out empty
}

// Reads facilities.txt line by line, checks each record, and fills the
// vector and the hash table with the good ones.
void FacilityDatabase::loadFromFile(const string& dataDir, const string& fileName,
                                    const vector<string>& buildings) {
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

            // ignore a UTF-8 byte order mark if the file starts with one
            if (lineNumber == 1 && line.size() >= 3 &&
                line.compare(0, 3, "\xEF\xBB\xBF") == 0) {
                line = line.substr(3);
            }

            if (isBlankOrComment(line)) {
                continue;   // not a record, so not accepted or rejected
            }

            vector<string> fields = splitFields(line);
            string reason = "";
            Facility f;

            if (fields.size() != 4) {
                ostringstream msg;
                msg << "wrong number of fields (expected 4, found "
                    << fields.size() << ")";
                reason = msg.str();
            } else {
                string id = toUpper(trim(fields[0]));   // normalize first
                string name = trim(fields[1]);
                string buildingName = trim(fields[2]);
                string category = trim(fields[3]);

                if (id.empty() || name.empty() || buildingName.empty() || category.empty()) {
                    reason = "empty field";
                } else if (!isValidFacilityId(id)) {
                    reason = "invalid facility ID '" + id +
                             "' (must be F plus exactly three digits)";
                } else {
                    string realBuilding = findBuilding(buildings, buildingName);
                    if (realBuilding.empty()) {
                        reason = "unknown building '" + buildingName + "'";
                    } else {
                        f = Facility(id, name, realBuilding, category);
                        // insert fails if the ID is already in the table
                        if (!table.insert(f)) {
                            reason = "duplicate facility ID " + id +
                                     " (keeping the first record)";
                        }
                    }
                }
            }

            if (reason.empty()) {
                facilities.push_back(f);
                accepted++;
            } else {
                cout << "Warning: " << fileName << " line " << lineNumber
                     << ": " << reason << endl;
                rejected++;
            }
        }
    }

    cout << fileName << ": " << accepted << " accepted, "
         << rejected << " rejected (" << table.diagnostic() << ")" << endl;
}

// Shows all facilities in the order they were loaded.
void FacilityDatabase::displayAll() const {
    if (facilities.empty()) {
        cout << "No facilities are loaded." << endl;
        return;
    }
    for (size_t i = 0; i < facilities.size(); i++) {
        cout << facilities[i].toString() << endl;
    }
    cout << "Total facilities: " << facilities.size() << endl;
}

// Searches by ID using only the hash table.
void FacilityDatabase::searchById(const string& typedId) const {
    string id = toUpper(trim(typedId));   // normalize before anything else

    if (!isValidFacilityId(id)) {
        cout << "Invalid format: an ID is F followed by exactly three digits." << endl;
        return;
    }

    Facility found;
    if (table.find(id, found)) {
        cout << "Found: " << found.name << " | " << found.building
             << " | " << found.category << endl;
    } else {
        cout << "Not found: no facility with ID " << id << endl;
    }
}

// Searches by name. Names are not unique, so every matching record is
// printed in file order. Matching ignores capitalization.
void FacilityDatabase::searchByName(const std::string& typedName) const {
    string name = trim(typedName);

    if (name.empty()) {
        cout << "Invalid input: please enter a facility name." << endl;
        return;
    }

    int matches = 0;
    for (size_t i = 0; i < facilities.size(); i++) {
        if (equalsIgnoreCase(facilities[i].name, name)) {
            cout << facilities[i].toString() << endl;
            matches++;
        }
    }

    if (matches == 0) {
        cout << "No facilities found with name: " << name << endl;
    } else if (matches == 1) {
        cout << "1 facility found with name: " << name << endl;
    } else {
        cout << matches << " facilities found with name: " << name << endl;
    }
}

// Searches by category. Every facility in that category is printed in file
// order. Matching ignores capitalization and surrounding whitespace.
void FacilityDatabase::searchByCategory(const std::string& typedCategory) const {
    string category = trim(typedCategory);

    if (category.empty()) {
        cout << "Invalid input: please enter a facility category." << endl;
        return;
    }

    int matches = 0;
    for (size_t i = 0; i < facilities.size(); i++) {
        if (equalsIgnoreCase(facilities[i].category, category)) {
            cout << facilities[i].toString() << endl;
            matches++;
        }
    }

    if (matches == 0) {
        cout << "No facilities found in category: " << category << endl;
    } else if (matches == 1) {
        cout << "1 facility found in category: " << category << endl;
    } else {
        cout << matches << " facilities found in category: " << category << endl;
    }
}

// Groups the accepted facilities by category (ignoring capitalization and
// keeping the spelling of the first accepted record), then prints each
// category with its count and its percentage of all accepted facilities,
// followed by the total. An empty database reports zero without dividing.
void FacilityDatabase::categoryReport() const {
    cout << "Facility Category Report" << endl;

    if (facilities.empty()) {
        cout << "No facilities are loaded." << endl;
        cout << "Total facilities: 0" << endl;
        return;
    }

    // parallel lists: one category spelling and one count per group, in the
    // order each category first appears in the facility file
    vector<string> categories;
    vector<int> counts;

    for (size_t i = 0; i < facilities.size(); i++) {
        size_t slot = categories.size();
        for (size_t j = 0; j < categories.size(); j++) {
            if (equalsIgnoreCase(categories[j], facilities[i].category)) {
                slot = j;
                break;
            }
        }

        if (slot == categories.size()) {
            categories.push_back(facilities[i].category);
            counts.push_back(1);
        } else {
            counts[slot]++;
        }
    }

    for (size_t i = 0; i < categories.size(); i++) {
        ostringstream percent;
        percent.setf(ios::fixed);
        percent.precision(1);
        percent << (100.0 * counts[i] / facilities.size());

        cout << categories[i] << ": " << counts[i]
             << " (" << percent.str() << "%)" << endl;
    }

    cout << "Total facilities: " << facilities.size() << endl;
}

int FacilityDatabase::getCount() const {
    return (int)facilities.size();
}
