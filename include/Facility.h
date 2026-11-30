/*
 *Manages facility records with validation, search operations by ID, name, and category, and category reporting. Uses custom hash table ID-based lookup.
 *Author- Robert Clark
 */
#ifndef FACILITY_H
#define FACILITY_H

#include <string>
#include <vector>
using namespace std;
class HashTable;
class CampusGraph;

struct Facility {
  string id;
  string name;
  string building;
  string category;
};

void loadFacilities(const string& path, HashTable& hashTable, vector<Facility>& facilities, const CampusGraph& graph);//Loads and validates from facilities file
string trimWhitespace(const string& input);//removes whitespace from string. helper function
string toLowerCase(const string& input);//converts strings to lowercase for case insensitivity/ helperfunction
bool searchByID(const HashTable& hashTable, const string& id, Facility& foundFac);//searches for facility by ID
vector<Facility> searchByName(const vector<Facility>& facilities, const string& name);//searches for facility by name
vector<Facility> searchByCategory(const vector<Facility>& facilities, const string& category);//searches for facilities with matching categories
void generateCategoryReport(const vector<Facility>& facilities);//returns facility count for each category.

#endif
