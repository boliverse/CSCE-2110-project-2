# CSCE 2110 Project 2
Smart Campus Navigation and Facility Analytics System

Author: Bobby Oliver
Updated: November 29, 2026


## Purpose

This program loads campus data from plain text files and gives the user a menu
for working with it. At startup it reads buildings.txt, connections.txt,
facilities.txt and departments.txt, then lets the user list every facility,
look one up by ID, search by facility name or category, view a category
report, walk the campus graph, and inspect the department hierarchy.

Facilities are kept in a vector for listing and in a hand-written hash table
for ID lookup. The campus map is an undirected graph stored as adjacency
lists. The department hierarchy is a general tree, with one root department
and a list of children at each node.

No standard container from the map family is used anywhere. The hash table,
the graph and the tree are all written by the team.


## Module overview

main.cpp coordinates the program: it loads the four files in order and runs
the menu. FacilityDatabase keeps the accepted facilities in file order and
HashTable finds one by ID. CampusGraph stores the buildings and walkways as
adjacency lists, with one neighbour list per building and each connection
stored at both ends. DepartmentTree stores one node per department, each with
a parent pointer and a list of children. Utils holds the shared string
helpers.

The ID hash function starts at 0 and, for each character of the uppercased
ID, computes (index * 31 + c) % 11, so f004 and F004 always reach the same
bucket. The capacity 11 is one named constant. Collisions use separate
chaining, because a chain can keep growing and the table therefore has no
fixed maximum number of facilities. A collision is counted when an accepted
insertion lands in a bucket that already holds an entry; duplicate IDs are
detected before the count is taken, so a rejected duplicate never changes it.


## Build

Compile from the project directory with g++ using C++11:

    g++ -std=c++11 -Wall -Wextra -o campus.exe Utils.cpp HashTable.cpp FacilityDatabase.cpp CampusGraph.cpp DepartmentTree.cpp main.cpp

There is no makefile and no external library; only the standard C++ headers
are used. The build is expected to finish with no errors and no warnings.


## Run

With no arguments the program reads its data from the directory it is started
in:

    ./campus.exe

On Windows the same command is run as campus.exe from the project folder.

The program also accepts one optional argument naming the data directory. That
directory must hold the four data files and is resolved relative to the
working directory, so no absolute paths are required:

    ./campus.exe testdata/collision

If the argument is left out the current directory is used. A file that cannot
be opened is reported and treated as empty, and the program keeps running with
whatever data it did load.

The four instructor data files are buildings.txt, connections.txt,
facilities.txt and departments.txt. They sit in the project directory next to
the source code and are read in that order, because connections need the
building names and facilities are checked against them. buildings.txt is read
twice at startup, once for the facility building check and once for the graph.


## Menu

    1. View all facilities
    2. Search facility by ID
    3. Search facilities by name
    4. Search facilities by category
    5. View campus graph
    6. Display graph counts and degrees
    7. Find reachable buildings (BFS)
    8. Add department
    9. Search department
    10. Display department hierarchy
    11. Run preorder traversal
    16. Facility category report
    0. Exit

Every prompt reads a whole line, so names containing spaces work. Blank or
text input at the menu is reported and the menu is shown again. Facilities
must be typed exactly, ignoring capitalization only, so "Room 101" matches
and "room" does not. Building and department names are also matched ignoring
capitalization.

Options 1 to 11 keep the numbering used by the modules they call, and the
facility category report uses its Final menu number, 16, so it matches the
required Final menu. The Final options owned by the graph and tree work, the
shortest path, postorder, level-order, department statistics and the graph
connectivity report, are not in this build yet, so their numbers are skipped.


## Directory layout

Everything except the test data sits together in one directory:

    main.cpp              entry point, menu, dispatch, building loader
    Facility.h            facility record
    FacilityDatabase.h    facility storage, searches, category report
    FacilityDatabase.cpp  loading, listing, searching, reporting
    HashTable.h           custom ID hash table
    HashTable.cpp         hash function, insert, find, diagnostic
    CampusGraph.h         campus graph declarations
    CampusGraph.cpp       graph loading, display, counts, BFS
    DepartmentTree.h      department tree declarations
    DepartmentTree.cpp    tree loading, add, search, hierarchy, preorder
    Utils.h               string helper declarations
    Utils.cpp             trimming, case conversion, splitting, ID check
    buildings.txt         instructor data, read at startup
    connections.txt       instructor data, read at startup
    facilities.txt        instructor data, read at startup
    departments.txt       instructor data, read at startup
    design_document.txt   design write-up
    test_results.txt      recorded test runs
    CONTRIBUTIONS.txt     team member modules and reflections
    code_review.txt       review of the department tree module
    testdata/collision/   data set that produces a hash collision
    testdata/report/      data set for the category report

testdata/collision holds its own buildings.txt and facilities.txt, used to
show the collision diagnostic and the duplicate-ID rejection. It has no
connections.txt or departments.txt, so the program reports those two files as
missing and continues with an empty graph and an empty tree.

testdata/report holds three buildings and five facilities whose categories
differ only in capitalization, and empty comment-only connections and
departments files, so the category report can be checked for grouping and for
the first accepted spelling. Run either data set with the command shown above.
campus.exe is produced by the build command and is not part of the submission.
