#ifndef FACILITY_H
#define FACILITY_H

#include <string>
#include <vector>
using namespace std;
class HashTable;

struct Facility {
  string id;
  string name;
  string building;
  string category;
};

void loadFacilities(const string& path, HashTable& hashTable, vector<Facility>& facilities);
string trimWhitespace(const string& input);
string toLowerCase(const string& input);
bool searchByID(const HashTable& hashTable, const string& id, Facility& foundFac);
vector<Facility> searchByName(const vector<Facility>& facilities, const string& name);
vector<Facility> searchByCategory(const vector<Facility>& facilities, const string& category);
void generateCategoryReport(const vector<Facility>& facilities);

#endif
