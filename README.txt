Smart Campus Navigation and Facility Analytics System

Authors:
  Robert Clark
  Wesley Jackson
  Tia Davis

System to locate facilities, explore building connections, find routes, browse a department hierarchy, and view summary reports for a campus.

File and Directory Organization:
Project2Final/
    include/              >header files
        Facility.h
        HashTable.h
        CampusGraph.h
        department.h
    src/                  >source files
        main.cpp
        Facility.cpp
        HashTable.cpp
        CampusGraph.cpp
        department.cpp
    data/                 >provided input files
        buildings.txt
        connections.txt
        facilities.txt
        departments.txt
    testdata/             >test files and results
        buildings.txt
        connections.txt
        facilities.txt
        testresults.txt
    README.txt
    design_documents.txt
    CONTRIBUTIONS.txt
    .gitignore


cmd to compile: g++ -o Project2Final -Iinclude src/*.cpp
cmd to run: Project2Final [optional data/ directory]

ex. IN CELL SERVERS
g++ -o Project2Final -Iinclude src/*.cpp
./Project2Final           (auto chooses data/ directory)
./Project2Final testdata/ (uses input files in testdata/ directory)
