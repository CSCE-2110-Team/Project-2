#include <iostream>
#include <vector>
#include <string>
#include <cctype>
#include "Facility.h"
#include "HashTable.h"
#include "CampusGraph.h"
#include "department.h"
using namespace std;

int main(int argc, char* argv[]) {
  int selection = -1;
  string directory = "data/";
  if (argc >= 2) directory = argv[1];
  if (not directory.empty() and directory.back() != '/') directory += '/'; //Guard against a / not being included. 

  CampusGraph graph;
  graph.loadBuildings(directory);
  graph.loadConnections(directory);
  HashTable hashTable(19);
    vector<Facility> facilities;
    loadFacilities(directory + "facilities.txt", hashTable, facilities, graph);

  DepartmentTree departmentTree;
  departmentTree.loadDepartments(directory + "departments.txt"); //fixed
    
  while (selection != 18) {
    cout << "===== Smart Campus Navigation and Facility Analytics System =====" << endl;
    cout << endl;
    cout << "1. View all Facilities" << endl;
    cout << "2. Search facility by ID" << endl;
    cout << "3. Search facility by name" << endl;
    cout << "4. Search facility by category" << endl;
    cout << "5. View campus graph" << endl;
    cout << "6. Display graph counts and degrees" << endl;
    cout << "7. Find reachable buildings (BFS)" << endl;
    cout << "8. Find shortest path (BFS)" << endl;
    cout << "9. Add department" << endl;
    cout << "10. Search department" << endl;
    cout << "11. Display department hierarchy" << endl;
    cout << "12. Preorder traversal" << endl;
    cout << "13. Postorder Traversal" << endl;
    cout << "14. Level-order Traversal" << endl;
    cout << "15. Department statistics" << endl;
    cout << "16. Facilty category report" << endl;
    cout << "17. Graph connectivity report" << endl;
    cout << "18. Exit" << endl;

    cout << "Enter choice: ";
    
    string line;
    if (not getline(cin, line)) break;
    try {selection = stoi(line);}
    catch(...) {selection = -1;}
    
    cout << endl;
    if (selection == 1) {
      if (facilities.empty()) {
        cout << "Please load facilities" << endl;
      } 
      else {
        for (const Facility& facility : facilities) {
          cout << facility.id << " | " << facility.name << " | " << facility.building << " | " << facility.category << endl;
        }
              cout << "Total facilities: " << facilities.size() << endl;
      }
    }
    else if (selection == 2) {
      cout << "Enter facility ID: ";
      string id;
      getline(cin, id);

      Facility match;
      if (searchByID(hashTable, id, match)) {
        cout << "Found: " << match.name << " | " << match.building << " | " << match.category << endl;
      }
    }
    else if (selection == 3) {
      cout << "Enter facility name: ";
      string searchName;
      getline(cin, searchName);

      vector<Facility> matches = searchByName(facilities, searchName);

      if (matches.empty()) {
        cout << "No facilities found with name: " << trimWhitespace(searchName) << endl;
      } else {
        for (const Facility& match : matches) {
          cout << match.id << " | " << match.name << " | " << match.building << " | " << match.category << endl;
        }
        cout << "Total matches: " << matches.size() << endl;
      }
    }
    else if (selection == 4) {
      cout << "Enter facility category: ";
      string searchCategory;
      getline(cin, searchCategory);

      vector<Facility> matches = searchByCategory(facilities, searchCategory);

      if (matches.empty()) {
        cout << "No facilities found with category: " << trimWhitespace(searchCategory) << endl;
      } else {
        for (const Facility& match : matches) {
          cout << match.id << " | " << match.name << " | " << match.building << " | " << match.category << endl;
        }
        cout << "Total matches: " << matches.size() << endl;
      }
    }
    else if (selection == 5) {
      graph.displayGraph();
    }
    else if (selection == 6) {
      graph.displayCounts();
    }
    else if (selection == 7) {
      graph.displayReachable();
    }
    else if (selection == 8) {
      graph.shortestPath();
    }
    else if (selection == 9) {
      string parent, department;

      cout << "Enter parent department: ";
      getline(cin, parent);

      cout << "Enter new department name: ";
      getline(cin, department);

      departmentTree.addDepartment(parent, department);
    }

    else if (selection == 10) {
      string name;

      cout << "Enter department name to search: ";
      getline(cin, name);

      departmentTree.searchDepartment(name);
    }

    else if (selection == 11) {
      departmentTree.displayHierarchy();
    }

    else if (selection == 12) {
      departmentTree.preorderTraversal();
    }
    else if (selection == 13) {
      departmentTree.postorderTraversal();
    }
    else if (selection == 14) {
      departmentTree.levelOrderTraversal();
    }
    else if (selection == 15) {
      departmentTree.displayStatistics();
    }
    else if (selection == 16) {
      generateCategoryReport(facilities);
    }
    else if (selection == 17) {
      graph.ConnectivityReport();
    }
    else if (selection == 18) {
      cout << "Exiting... " << endl;
    }
    else {
      cout << "Please make a valid selection" << endl;
    }
  }
  
  return 0;
}
