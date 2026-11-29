
#ifndef DEPARTMENT_H
#define DEPARTMENT_H

#include <iostream>
#include <vector>
#include <string>
#include <queue>

using namespace std;

// Each department is a node in the general tree.
struct DepartmentNode {
    string name;
    DepartmentNode* parent;
    vector<DepartmentNode*> children;

    DepartmentNode(string departmentName) {
        name = departmentName;
        parent = nullptr;
    }
};

class DepartmentTree {
private:
    DepartmentNode* root;

    // Searching helper
    DepartmentNode* searchHelper(
        DepartmentNode* current,
        string name
    );

    // Display hierarchy helper
    void displayHelper(
        DepartmentNode* current,
        int level
    );

    // Traversal helpers
    void preorderHelper(DepartmentNode* current);
    void postorderHelper(DepartmentNode* current);

    // Statistics helpers
    int countDepartments(DepartmentNode* current);
    int countLeaves(DepartmentNode* current);
    int treeHeight(DepartmentNode* current);

    // Memory cleanup helper
    void destroyHelper(DepartmentNode* current);

public:
    DepartmentTree();
    ~DepartmentTree();

    // Prevent copying of a tree containing owned pointers.
    DepartmentTree(const DepartmentTree&) = delete;
    DepartmentTree& operator=(const DepartmentTree&) = delete;

    bool isEmpty() const;

    void loadDepartments(string filename);

    void addDepartment(
        string parentName,
        string departmentName
    );

    bool searchDepartment(string name);

    void displayHierarchy();

    void preorderTraversal();
    void postorderTraversal();
    void levelOrderTraversal();

    void displayStatistics();
};

#endif
