// FacilityDatabase.h
// Purpose: Holds all accepted facilities (in file order) plus the custom
//          ID hash table. Loads facilities.txt, displays facilities,
//          searches by ID, name and category, and builds the category
//          report.
// Author: Bobby Oliver

#ifndef FACILITYDATABASE_H
#define FACILITYDATABASE_H

#include <string>
#include <vector>
#include "Facility.h"
#include "HashTable.h"

class FacilityDatabase {
private:
    std::vector<Facility> facilities;   // accepted facilities in file order
    HashTable table;                    // custom hash table keyed by ID

public:
    FacilityDatabase();

    // Loads facilities.txt from dataDir. buildings is the list of accepted
    // building names (spelling from buildings.txt) used to check each
    // record's building. Prints warnings and one load summary line.
    void loadFromFile(const std::string& dataDir, const std::string& fileName,
                      const std::vector<std::string>& buildings);

    // Prints every facility in file order and the total.
    void displayAll() const;

    // Trims and uppercases the typed ID, then prints one of three results:
    // invalid format, valid but not found, or found.
    void searchById(const std::string& typedId) const;

    // Trims the typed name and prints every facility whose name matches
    // (ignoring case) in file order, plus how many matched. Names are not
    // unique, so more than one record can be printed.
    void searchByName(const std::string& typedName) const;

    // Trims the typed category and prints every facility in that category
    // (ignoring case) in file order, plus how many matched.
    void searchByCategory(const std::string& typedCategory) const;

    // Prints one line per distinct category, grouping names that differ
    // only in capitalization and keeping the spelling of the first accepted
    // record, with each count and its percentage of all accepted facilities.
    // Ends with the total count, and handles the empty case without dividing
    // by zero.
    void categoryReport() const;

    int getCount() const;
};

#endif
