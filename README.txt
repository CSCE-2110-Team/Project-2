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


cmds to run: 
g++ -o Project2Final -Iinclude src/main.cpp src/HashTable.cpp src/Facility.cpp src/department.cpp src/CampusGraph.cpp
./Project2Final.exe           (auto chooses data/ directory)
./Project2Final.exe testdata/ (uses input files in testdata/ directory)
