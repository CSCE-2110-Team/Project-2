

#include "department.h"

#include <fstream>
#include <sstream>
#include <algorithm>
#include <cctype>

// Remove whitespace from the beginning and end of a string.
string trim(string text) {
    size_t start = text.find_first_not_of(" \t\r\n");

    if (start == string::npos) {
        return "";
    }

    size_t end = text.find_last_not_of(" \t\r\n");

    return text.substr(start, end - start + 1);
}

// Convert a string to lowercase for case-insensitive comparison.
string toLower(string text) {
    transform(
        text.begin(),
        text.end(),
        text.begin(),
        [](unsigned char c) {
            return static_cast<char>(tolower(c));
        }
    );

    return text;
}

// Constructor
DepartmentTree::DepartmentTree() {
    root = nullptr;
}

// Destructor
DepartmentTree::~DepartmentTree() {
    destroyHelper(root);
}

// Delete every node in the tree.
void DepartmentTree::destroyHelper(DepartmentNode* current) {
    if (current == nullptr) {
        return;
    }

    for (DepartmentNode* child : current->children) {
        destroyHelper(child);
    }

    delete current;
}

// Check whether the tree is empty.
bool DepartmentTree::isEmpty() const {
    return root == nullptr;
}

// Search recursively through the tree.
DepartmentNode* DepartmentTree::searchHelper(
    DepartmentNode* current,
    string name
) {
    if (current == nullptr) {
        return nullptr;
    }

    if (toLower(current->name) == toLower(name)) {
        return current;
    }

    for (DepartmentNode* child : current->children) {
        DepartmentNode* result = searchHelper(child, name);

        if (result != nullptr) {
            return result;
        }
    }

    return nullptr;
}

// Load departments from a text file.
void DepartmentTree::loadDepartments(string filename) {
    ifstream file(filename);

    if (!file.is_open()) {
        cout << "Warning: Could not open " << filename << endl;
        return;
    }

    string line;
    int lineNumber = 0;
    int accepted = 0;
    int rejected = 0;
    
    while (getline(file, line)) {
        lineNumber++;

        // Remove leading and trailing whitespace.
        line = trim(line);

        // Skip blank lines.
        if (line.empty()) {
            continue;
        }

        // Skip comment lines.
        if (line[0] == '#') {
            continue;
        }

        // Find the separator.
        size_t separator = line.find('|');

        // Reject missing or extra separators.
        if (separator == string::npos ||
            line.find('|', separator + 1) != string::npos) {

            cout << "Warning: " << filename
                 << ":" << lineNumber
                 << " - Invalid format. Expected DepartmentName|ParentName."
                 << endl;

            rejected++;
            continue;
        }

        // Read department name and parent name.
        string departmentName = trim(line.substr(0, separator));
        string parentName = trim(line.substr(separator + 1));

        // Reject empty fields.
        if (departmentName.empty() || parentName.empty()) {
            cout << "Warning: " << filename
                 << ":" << lineNumber
                 << " - Department name or parent name is empty."
                 << endl;

            rejected++;
            continue;
        }

        // Reject duplicate department names.
        if (searchHelper(root, departmentName) != nullptr) {
            cout << "Warning: " << filename
                 << ":" << lineNumber
                 << " - Duplicate department name: "
                 << departmentName << endl;

            rejected++;
            continue;
        }

        // The first accepted department must be the root.
        if (root == nullptr) {

            if (toLower(parentName) != "none") {
                cout << "Warning: " << filename
                     << ":" << lineNumber
                     << " - The first department must have NONE as its parent."
                     << endl;

                rejected++;
                continue;
            }

            root = new DepartmentNode(departmentName);
            accepted++;
            
            cout << "Loaded root department: "
                 << departmentName << endl;

            continue;
        }

        // Find the existing parent.
        DepartmentNode* parent =
            searchHelper(root, parentName);

        // Parent must already exist.
        if (parent == nullptr) {
            cout << "Warning: " << filename
                 << ":" << lineNumber
                 << " - Parent department not found: "
                 << parentName << endl;

            rejected++;
            continue;
        }

        // Create and attach the new department.
        DepartmentNode* newDepartment =
            new DepartmentNode(departmentName);

        newDepartment->parent = parent;

        parent->children.push_back(newDepartment);
        accepted++;

        cout << "Loaded department: "
             << departmentName << endl;
    }

    file.close();

    cout << filename << " loaded. Accepted: " << accepted
         << ", rejected: " << rejected << "." << endl;
}

// Add a department to the tree.
void DepartmentTree::addDepartment(
    string parentName,
    string departmentName
) {
    departmentName = trim(departmentName);
    parentName = trim(parentName);

    // Reject an empty department name.
    if (departmentName.empty()) {
        cout << "Department name cannot be empty." << endl;
        return;
    }

    // Reject duplicate names.
    if (searchHelper(root, departmentName) != nullptr) {
        cout << "Department already exists: "
             << departmentName << endl;

        return;
    }

    // If the tree is empty, create the root.
    if (root == nullptr) {
        root = new DepartmentNode(departmentName);

        cout << "Root department added: "
             << departmentName << endl;

        return;
    }

    // Find the requested parent.
    DepartmentNode* parent =
        searchHelper(root, parentName);

    // Reject an unknown parent.
    if (parent == nullptr) {
        cout << "Parent department not found: "
             << parentName << endl;

        return;
    }

    // Create the new department.
    DepartmentNode* newDepartment =
        new DepartmentNode(departmentName);

    newDepartment->parent = parent;

    parent->children.push_back(newDepartment);

    cout << "Department added successfully: "
         << departmentName << endl;
}

// Search for a department and display its information.
bool DepartmentTree::searchDepartment(string name) {
    name = trim(name);

    if (name.empty()) {
        cout << "Please enter a department name." << endl;
        return false;
    }

    DepartmentNode* result = searchHelper(root, name);

    if (result == nullptr) {
        cout << "Department not found: "
             << name << endl;

        return false;
    }

    cout << "Department found!" << endl;

    cout << "Name: "
         << result->name << endl;

    if (result->parent == nullptr) {
        cout << "Parent: None" << endl;
    }
    else {
        cout << "Parent: "
             << result->parent->name << endl;
    }

    cout << "Direct children: "
         << result->children.size() << endl;

    // Calculate depth using parent pointers.
    int depth = 0;

    DepartmentNode* current = result;

    while (current->parent != nullptr) {
        depth++;
        current = current->parent;
    }

    cout << "Depth: "
         << depth << endl;

    return true;
}

// Display the tree with four spaces per level.
void DepartmentTree::displayHelper(
    DepartmentNode* current,
    int level
) {
    if (current == nullptr) {
        return;
    }

    for (int i = 0; i < level; i++) {
        cout << "    ";
    }

    cout << current->name << endl;

    for (DepartmentNode* child : current->children) {
        displayHelper(child, level + 1);
    }
}

// Display the complete hierarchy.
void DepartmentTree::displayHierarchy() {
    if (root == nullptr) {
        cout << "The department tree is empty." << endl;
        return;
    }

    cout << "Department Hierarchy:" << endl;

    displayHelper(root, 0);
}

// Preorder traversal: parent before children.
void DepartmentTree::preorderHelper(
    DepartmentNode* current
) {
    if (current == nullptr) {
        return;
    }

    cout << current->name << endl;

    for (DepartmentNode* child : current->children) {
        preorderHelper(child);
    }
}

// Run preorder traversal.
void DepartmentTree::preorderTraversal() {
    if (root == nullptr) {
        cout << "The department tree is empty." << endl;
        return;
    }

    cout << "Preorder Traversal:" << endl;

    preorderHelper(root);
}

// Postorder traversal: children before parent.
void DepartmentTree::postorderHelper(
    DepartmentNode* current
) {
    if (current == nullptr) {
        return;
    }

    for (DepartmentNode* child : current->children) {
        postorderHelper(child);
    }

    cout << current->name << endl;
}

// Run postorder traversal.
void DepartmentTree::postorderTraversal() {
    if (root == nullptr) {
        cout << "The department tree is empty." << endl;
        return;
    }

    cout << "Postorder Traversal:" << endl;

    postorderHelper(root);
}

// Level-order traversal using a queue.
void DepartmentTree::levelOrderTraversal() {
    if (root == nullptr) {
        cout << "The department tree is empty." << endl;
        return;
    }

    cout << "Level-order Traversal:" << endl;

    queue<DepartmentNode*> departmentQueue;

    departmentQueue.push(root);

    while (!departmentQueue.empty()) {

        DepartmentNode* current = departmentQueue.front();

        departmentQueue.pop();

        cout << current->name << endl;

        for (DepartmentNode* child : current->children) {
            departmentQueue.push(child);
        }
    }
}

// Count all departments in the tree.
int DepartmentTree::countDepartments(
    DepartmentNode* current
) {
    if (current == nullptr) {
        return 0;
    }

    int count = 1;

    for (DepartmentNode* child : current->children) {
        count += countDepartments(child);
    }

    return count;
}

// Count departments that have no children.
int DepartmentTree::countLeaves(
    DepartmentNode* current
) {
    if (current == nullptr) {
        return 0;
    }

    if (current->children.empty()) {
        return 1;
    }

    int count = 0;

    for (DepartmentNode* child : current->children) {
        count += countLeaves(child);
    }

    return count;
}

// Calculate tree height.
// A leaf has height 0.
int DepartmentTree::treeHeight(
    DepartmentNode* current
) {
    if (current == nullptr) {
        return -1;
    }

    int maximumHeight = -1;

    for (DepartmentNode* child : current->children) {
        int childHeight = treeHeight(child);

        if (childHeight > maximumHeight) {
            maximumHeight = childHeight;
        }
    }

    return maximumHeight + 1;
}

// Display department statistics.
void DepartmentTree::displayStatistics() {
    if (root == nullptr) {
        cout << "Department Statistics:" << endl;
        cout << "Total departments: 0" << endl;
        cout << "Leaf departments: 0" << endl;
        cout << "Tree height: N/A" << endl;

        return;
    }

    cout << "Department Statistics:" << endl;

    cout << "Total departments: "
         << countDepartments(root) << endl;

    cout << "Leaf departments: "
         << countLeaves(root) << endl;

    cout << "Tree height: "
         << treeHeight(root) << endl;
}
