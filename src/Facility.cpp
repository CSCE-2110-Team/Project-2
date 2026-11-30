/*
 *Manages facility records with validation, search operations by ID, name, and category, and category reporting. Uses custom hash table ID-based lookup.
 *Author- Robert Clark
 */
#include "Facility.h"
#include "HashTable.h"
#include "CampusGraph.h"
#include <cctype>
#include <fstream>
#include <iostream>
#include <iomanip>

using namespace std;

void loadFacilities(const string& path, HashTable& hashTable, vector<Facility>& facilities, const CampusGraph& graph) {
    ifstream inputFile(path);
    if (!inputFile.is_open()) {
        cout << "Error opening facilities file: " << path << endl;
        return;
    }

    int accepted = 0;
    int rejected = 0;
    int lineNumber = 0;
    string line;
    while (getline(inputFile, line)) {
        lineNumber++;
        int first = static_cast<int>(line.find_first_not_of(" \t\r\n"));
        string record = (first < 0) ? "" : line.substr(first, line.find_last_not_of(" \t\r\n") - first + 1);
        if (record.empty() || record[0] == '#') {//ignores blank lines
            continue;
        }

        vector<string> fields;
        int fieldStart = 0;
        while (true) {
            int delimiter = static_cast<int>(record.find('|', fieldStart));
            if (delimiter < 0) {
                fields.push_back(record.substr(fieldStart));
                break;
            }
            fields.push_back(record.substr(fieldStart, delimiter - fieldStart));
            fieldStart = delimiter + 1;
        }//each record is seperated by a | so by searching for those we can split each record

        if (fields.size() != 4) {
            cout << "Record does not contain the correct number of fields." << lineNumber << endl;
            rejected++;
            continue;
        }//if line is not formatted correctly it is rejected

        vector<string> values;
        for (const string& field : fields) {
            int fieldFirst = static_cast<int>(field.find_first_not_of(" \t\r\n"));
            values.push_back((fieldFirst < 0) ? "" : field.substr(fieldFirst, field.find_last_not_of(" \t\r\n") - fieldFirst + 1));
        }

        string id = values[0];
        for (char& ch : id) {
            ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
        }
        if (id.size() != 4 || id[0] != 'F' || !isdigit(static_cast<unsigned char>(id[1])) || !isdigit(static_cast<unsigned char>(id[2])) || !isdigit(static_cast<unsigned char>(id[3])) || values[1].empty() || values[2].empty() || values[3].empty()) {
            cout << "Invalid Facility ID " << lineNumber << endl;
            rejected++;
            continue;//verifies the facility record ID is formatted correctly
        }

        if (graph.getBuilding(values[2]) == nullptr) {
            cout << "Unknown building on line " << lineNumber << ": " << values[2] << endl;
            rejected++;
            continue;
        }
        
        Facility facility = {id, values[1], values[2], values[3]};
        if (!hashTable.insert(facility)) {
            cout << "Duplicate Facility ID." << lineNumber << endl;
            rejected++;
            continue;
        }

        facilities.push_back(facility);
        accepted++;
    }

    cout << path << ": " << accepted << " accepted, " << rejected << " rejected." << endl;
    cout << "Hash Table: capacity=" << hashTable.getCapacity() << ", entries=" << hashTable.getEntriesCount() << ", collisions=" << hashTable.getCollisionCount() << endl;
}

string trimWhitespace(const string& input) {
    int first = static_cast<int>(input.find_first_not_of(" \t\r\n"));
    if (first < 0) {
        return "";
    }
    return input.substr(first, input.find_last_not_of(" \t\r\n") - first + 1);
}

string toLowerCase(const string& input) {
    string result = input;
    for (char& ch : result) {
        ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
    }
    return result;
}

bool searchByID(const HashTable& hashTable, const string& id, Facility& foundFac) {
    string trimmedID = trimWhitespace(id);
    
    if (trimmedID.empty()) {
        cout << "Facility ID cannot be blank." << endl;
        return false;
    }
    
    string upperID = trimmedID;
    for (char& ch : upperID) {
        ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    }
    
    if (upperID.size() != 4 || upperID[0] != 'F' || !isdigit(static_cast<unsigned char>(upperID[1])) || 
        !isdigit(static_cast<unsigned char>(upperID[2])) || !isdigit(static_cast<unsigned char>(upperID[3]))) {
        cout << "Invalid ID." << endl;
        return false;
    }
    
    if (hashTable.lookup(upperID, foundFac)) {
        return true;
    } else {
        cout << "No facility found with ID " << upperID << ". Please try again." << endl;
        return false;
    }
}

vector<Facility> searchByName(const vector<Facility>& facilities, const string& name) {
    string trimmedName = trimWhitespace(name);
    
    if (trimmedName.empty()) {
        cout << "Facility name cannot be blank." << endl;
        return vector<Facility>();
    }
    
    string searchLower = toLowerCase(trimmedName);
    vector<Facility> matches;
    
    for (const Facility& fac : facilities) {
        if (toLowerCase(fac.name) == searchLower) {
            matches.push_back(fac);
        }
    }
    
    return matches;
}

vector<Facility> searchByCategory(const vector<Facility>& facilities, const string& category) {
    string trimmedCategory = trimWhitespace(category);
    
    if (trimmedCategory.empty()) {
        cout << "Category cannot be blank." << endl;
        return vector<Facility>();
    }
    
    string searchLower = toLowerCase(trimmedCategory);
    vector<Facility> matches;
    
    for (const Facility& fac : facilities) {
        if (toLowerCase(fac.category) == searchLower) {
            matches.push_back(fac);
        }
    }
    
    return matches;
}

void generateCategoryReport(const vector<Facility>& facilities) {
    if (facilities.empty()) {
        cout << "No facilities available. Total: 0" << endl;
        return;
    }

    struct CategoryInfo {
        string originalSpelling;
        string lowerCase;
        int count;
    };

    vector<CategoryInfo> categories;

    for (const Facility& fac : facilities) {
        string lowerCategory = toLowerCase(fac.category);

        bool found = false;
        for (auto& cat : categories) {
            if (cat.lowerCase == lowerCategory) {
                cat.count++;
                found = true;
                break;
            }
        }

        if (!found) {
            categories.push_back({fac.category, lowerCategory, 1});
        }
    }

    int totalFacilities = static_cast<int>(facilities.size());

    cout << "========== Facility Category Report ==========" << endl;
    for (const auto& cat : categories) {
        double percentage = (static_cast<double>(cat.count) / static_cast<double>(totalFacilities)) * 100.0;

        cout << fixed << setprecision(1);
        cout << cat.originalSpelling << ": " << cat.count << " (" << percentage << "%)" << endl;
    }

    cout << "\nTotal facilities: " << totalFacilities << endl;
}
