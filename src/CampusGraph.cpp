/*

@file CampusGraph.cpp
@brief Source file for the CampusGraph class. Handles Buildings, their connections, and searching through them.
@author Wesley Jackson

 */

#include "CampusGraph.h"
#include <iostream>
#include <fstream>
#include <queue>
#include <cctype>
#include <algorithm>

//Destructor, prevents memory leaks from pointers not being eradicated properly.
CampusGraph::~CampusGraph() {
    //Loop through all buildingNodes and delete them.
    for (BuildingNode* b : CampusBuildings) delete b;
}

//helper functions to normalize strings.
std::string trimstr(const std::string& str) {
    //Get the first and last chars that aren't whitespace.
    std::size_t firstChar = str.find_first_not_of(" \t\n\r\f\v");
    std::size_t lastChar = str.find_last_not_of(" \t\n\r\f\v");

    //If either doesn't return a position, return an empty string.
    if (firstChar == std::string::npos or lastChar == std::string::npos) return "";    
    
    std::size_t length = lastChar-firstChar+1; //(difference in position, +1 to include last char.)
    
    //return substring of length, starting at firstChar
    return str.substr(firstChar, length);
}

//(See above)
std::string lowerstr(std::string str) {
    //Loop through characters
    for (char &c : str){
        c = std::tolower(static_cast<unsigned char>(c));
    }

    //String is lowercase; return it.
    return str;
}

//Searches the existing buildings for one with the provided name and returns it. If it can't find it, then it returns a nullptr.
BuildingNode* CampusGraph::getBuilding(const std::string& buildingName) const {
    //normalize name.
    const std::string normalizedName = trimstr(lowerstr(buildingName));
    //loop through all buildingNodes.
    for (BuildingNode* b : CampusBuildings) {
        //We found it; return it.
        if (lowerstr(b->buildingName) == normalizedName) return b;
    }
    //We didn't find it; return nullptr.
    return nullptr;
}

//This function was mostly copied from the one above, however it uses a pointer and if it finds the same node it returns true. Otherwise it returns false.
bool CampusGraph::hasBuilding(const BuildingNode* nodeInQuestion) const {
    //loop through all buildingNodes directly in the vector.
    for (BuildingNode* b : CampusBuildings) {
        //We found it; return true.
        if (b == nodeInQuestion) return true;
    }
    //We didn't find it; return false.
    return false;
}

//Cleans up the provided name and adds it to the buildings graph. Refuses to add duplicates.
bool CampusGraph::addBuilding(const std::string& buildingName) {
    //trim name.
    const std::string trimmedName = trimstr(buildingName);
    
    //if it's a blank string; return false.
    if (trimmedName.empty()) return false;
    
    //if it already exists, don't add it again. failed addition; return false.
    //Note: this causes a double trimming of the name. Which doesn't cause problems but is unneccessary.
    if (getBuilding(buildingName) != nullptr) return false;
    
    //create new buildingNode from name.
    BuildingNode* newBuilding = new BuildingNode;
    newBuilding->buildingName = trimmedName;
    
    //push into vector. successful addition; return true.
    CampusBuildings.push_back(newBuilding);
    return true;
}

//Adds a path between the two provided nodes, giving pointers to eachother in their neighbor sections. Refuses self references, connection to nodes that don't exist on the graph, and duplicate paths.
bool CampusGraph::addPath(BuildingNode* from, BuildingNode* to) {
    //Stop if they're the same node; return false.
    if (from == to) return false;
    
    //if either doesn't exist in the graph, don't add a path to either; return false.
    if (not (hasBuilding(from) and hasBuilding(to))) return false;
    
    //Make sure 'to' isn't already a neighbor of 'from'
    //NOTE: if I were being thorough, i'd also check 'from' isn't a neighbor of 'to'. But that shouldn't happen anyway.
    for(BuildingNode* b : from->neighbors){
        if (b == to) return false;
    }
    
    //Make 'from' and 'to' neighbors.
    from->neighbors.push_back(to);
    to->neighbors.push_back(from);
    
    //Successful; return true.
    return true;
}

//Menu function, according to specifications, it will list every campus building (unless there are none) and their connections (unless there are none).
void CampusGraph::displayGraph() const {
    //Make sure we actually have a graph to display.
    if (CampusBuildings.empty()) {
        std::cout << "(no buildings)" << std::endl;
        return;
    }
    
    for (BuildingNode* b : CampusBuildings) {
        std::cout << b->buildingName << std::endl;
        
        //Make sure the buildingNode has connections to display.
        if (b->neighbors.empty()) {
            std::cout << "- (no connections)" << std::endl;
            continue;
        }
        
        //Print every connected building.
        for (BuildingNode* n : b->neighbors) std::cout << "- " << n->buildingName << std::endl;
    }
}

//Menu function, according to specifications, it will print the total count of buildings (unless there are none), calculate the degree and sum of degrees for all nodes, provide the total connections (sum of degrees divided by two), and the degrees of each building.
void CampusGraph::displayCounts() const {
    //Make sure we actually have a graph to display.
    if (CampusBuildings.empty()) {
        std::cout << "(no buildings)" << std::endl;
        return;
    }
    
    //Print size of array with the buildings. Duh.
    std::cout << "Total Buildings: " << CampusBuildings.size() << std::endl; 
    
    //Get degree of every buildingNode and the sum at the same time.
    std::size_t degreeSum = 0;
    std::vector<std::pair<BuildingNode*, std::size_t>> buildingDegrees;
    for (BuildingNode* b : CampusBuildings) {
        std::size_t bDegree = b->neighbors.size();
        buildingDegrees.push_back({b, bDegree});
        degreeSum += bDegree;
    }
    
    //For any undirected graph, the amount of connections is the sum of all degrees divided by two.
    std::cout << "Total Connections: " << degreeSum/2 << std::endl;
    
    //Print all of the degrees we stored earilier while getting a sum. If we printed this first we wouldn't have to store it but this is prettier.
    for (const std::pair<BuildingNode*, std::size_t>& bd : buildingDegrees)
    {
        std::cout << bd.first->buildingName << " | Degree: " << bd.second << std::endl;
    }
}

//Uses graphBFS to get distances and using the returned results, reports all of its visited nodes and how far they were from the initial node.
void CampusGraph::displayReachable() const {
    //Get user input.
    std::cout << "Input starting building name: ";
    std::string name;
    std::getline(std::cin, name);
    name = trimstr(name);
    
    //Validating that the user isn't mute.
    if (name.empty()) {
        std::cout << "Invalid name (No name given)" << std::endl;
        return;
    }
    
    //Validating that the user isn't crazy and the node exists.
    BuildingNode* start = getBuilding(name);
    if (start == nullptr) {
        std::cout << "Invalid name (Building Name does not exist)" << std::endl;
        return;
    }

    //Does the BFS search. See graphBFS for more.
    std::vector<std::tuple<BuildingNode*, int, BuildingNode*>> results = graphBFS(start);
    
    //Report back to the user like the good script we are.
    std::cout << "Reachable buildings from " << start->buildingName << std::endl;
    for (const std::tuple<BuildingNode*, int, BuildingNode*>& bd : results) {
        std::cout << std::get<0>(bd)->buildingName << " (distance " << std::get<1>(bd) << ")" << std::endl;
    }
    std::cout << "Reachable: " << results.size() << " of " << CampusBuildings.size() << " buildings" << std::endl; 
}

//Helper function: gets the pointer to the tuple in results that contains a specified buildingNode.
std::tuple<BuildingNode*, int, BuildingNode*>* getResultPointer(std::vector<std::tuple<BuildingNode*, int, BuildingNode*>>& results, BuildingNode* building) {
    for (std::tuple<BuildingNode*, int, BuildingNode*>& bd : results) {
        if (std::get<0>(bd) == building) {
            return &bd;
        }
    }
    return nullptr;
}

//Prompts the user for a start and target. Uses BFS to find the paths to all nodes from the start, then it follows the first path that connected to the user specified target node.
void CampusGraph::shortestPath() const {
    //Get user input.
    std::cout << "Input starting building name: ";
    std::string name;
    std::getline(std::cin, name);
    name = trimstr(name);
    
    //Validating that the user isn't mute.
    if (name.empty()) {
        std::cout << "Invalid name (No name given)" << std::endl;
        return;
    }
    
    //Validating that the user isn't crazy and the node exists.
    BuildingNode* start = getBuilding(name);
    if (start == nullptr) {
        std::cout << "Invalid name (Building Name does not exist)" << std::endl;
        return;
    }

    //Get user input. (again, probably could compartamentalize this into a function but I didn't feel like it.)
    std::cout << "Input target building name: ";
    std::getline(std::cin, name);
    name = trimstr(name);
    
    //Validating that the user isn't mute.
    if (name.empty()) {
        std::cout << "Invalid name (No name given)" << std::endl;
        return;
    }
    
    //Validating that the user isn't crazy and the node exists.
    BuildingNode* target = getBuilding(name);
    if (target == nullptr) {
        std::cout << "Invalid name (Building Name does not exist)" << std::endl;
        return;
    }

    //Does the BFS search. See graphBFS for more.
    std::vector<std::tuple<BuildingNode*, int, BuildingNode*>> results = graphBFS(start); //Searchies (╭ರv•)

    //Gets the tupled result for the target.
    std::tuple<BuildingNode*, int, BuildingNode*>* currentTuple = getResultPointer(results, target);

    //If the tupled result for the target isn't found, then there is NO path to it.
    if (currentTuple == nullptr) {
        std::cout << "No path found!" << std::endl;
        return;
    }

    //From the target, it follows the parent chain all the way back to the start node, building a path list (which happens to be backwards. Hence the reverse.)
    std::vector<BuildingNode*> shortestPath;
    while (currentTuple != nullptr) {
        shortestPath.push_back(std::get<0>(*currentTuple));
        currentTuple = getResultPointer(results, std::get<2>(*currentTuple));
    }
    std::reverse(shortestPath.begin(), shortestPath.end());

    //Reads the path list and couts the building and neighbor count one per line.
    std::cout << "Shortest path from " << start->buildingName << " to " << target->buildingName << ":" << std::endl;
    int counter = 0;
    for(BuildingNode* b : shortestPath) {
        counter++;
        std::cout << counter << " - " << b->buildingName << std::endl;
    }
    std::cout << "Total Connections: " << counter - 1 << std::endl;
}

void CampusGraph::ConnectivityReport() const {
    //Get total buildings
    int buildingCount = CampusBuildings.size();
    if (buildingCount == 0) {
        std::cout << "(No Buildings)" << std::endl;
        return;
    }

    //Get the sum of all degrees, the highest degree (including all buildings tied for max), and all isolated buildings, and determine the component count! (This parts a real overachiever eh?)
    int degreeSum = 0;
    int maxDegree = 0;
    int componentCount = 0;
    std::vector<BuildingNode*> maxDegreers;
    std::vector<BuildingNode*> isolationists;
    std::vector<BuildingNode*> visited;
    for (BuildingNode* b : CampusBuildings) {
        int degree = b->neighbors.size();
        degreeSum += degree;

        //If degree is higher than max, push out all the loser buildings who thought they had the highest degree and put in the new champion.
        if (degree > maxDegree) {
            maxDegree = degree;
            maxDegreers.clear();
            maxDegreers.push_back(b);
        } //Else if you match the maxDegree record, just like, co-own that spot? Just scoot in.
        else if (degree == maxDegree) {
            maxDegreers.push_back(b);
        }

        //Also, if your degree is zero? You got no friends. Get isolationisted!
        if (degree == 0) isolationists.push_back(b);

        //Component detection section past here. If you were already discovered, sod off.
        if (std::find(visited.begin(), visited.end(), b) != visited.end()) continue;

        //Find all connected nodes.
        std::vector<std::tuple<BuildingNode*, int, BuildingNode*>> component = graphBFS(b);

        //Mark these all as a component visited.
        for (const std::tuple<BuildingNode*, int, BuildingNode*>& result : component) visited.push_back(std::get<0>(result));

        //'tis one component.
        componentCount++;
    }

    //Total Connections can be calculated (for undirected graphs) using the sum of all degrees divided by two. I'm pretty sure I already explained this somewhere else... But I don't care!
    int connectionCount = degreeSum/2;

    //Now to report to the user our brilliant report, which I'm sure they'll appreciate (not).
    std::cout << "Total Buildings: " << buildingCount << std::endl;
    std::cout << "Total Connections: " << connectionCount << std::endl;
    std::cout << "Highest Degree: " << maxDegree << ", held by:";
    for (BuildingNode* b : maxDegreers) std::cout << " " << b->buildingName;
    std::cout << std::endl << "Isolated Buildings:";
    for (BuildingNode* b : isolationists) std::cout << " " << b->buildingName;
    std::cout << std::endl << "Total Components: " << componentCount << std::endl;
}

//Does a BFS as according to specifications and what not. It keeps track of what nodes it 'sees' and 'visits', noting distances and from which 'parent' node that distance was recorded from.
std::vector<std::tuple<BuildingNode*, int, BuildingNode*>> CampusGraph::graphBFS(BuildingNode* start) const {
    //Build queue and visited. Tuple is node, distance, parent node.
    std::queue<std::tuple<BuildingNode*, int, BuildingNode*>> visitQueue;
    std::vector<std::tuple<BuildingNode*, int, BuildingNode*>> results;
    
    //Establish the first node in the queue.
    std::tuple<BuildingNode*, int, BuildingNode*> startTuple = {start,0,nullptr};
    results.push_back(startTuple);
    visitQueue.push(startTuple);
    
    //Go thorugh queue until it's empty.
    while (not visitQueue.empty()) {
        std::tuple<BuildingNode*, int, BuildingNode*>& currentTuple = visitQueue.front();
        
        //loop through all of the neighbors of the current node in question.
        for (BuildingNode* b : std::get<0>(currentTuple)->neighbors) {
            bool valid = true;
            
            //If it's already in the distance vector, it's already been seen, pass it over.
            for (std::tuple<BuildingNode*, int, BuildingNode*>& bd : results) {
                if (std::get<0>(bd) == b) {
                    valid = false;
                    break;
                }
            }
            if (not valid) continue;
            
            //This is a new node, add it to the queue, and record the distance.
            std::tuple<BuildingNode*, int, BuildingNode*> newQueue = {b,std::get<1>(currentTuple) + 1, std::get<0>(currentTuple)};
            results.push_back(newQueue);
            visitQueue.push(newQueue);
        }
        visitQueue.pop();
    }
    
    return results;
}

//File loading function, loads all of the buildings into the graph. Treats unopenable files as blank files like requested. Rejects lines that have bars (I mean these: | ), and duplicates. 
void CampusGraph::loadBuildings(const std::string& directory) {
    //Open the file.
    const std::string path = directory + "buildings.txt";
    std::ifstream file(path);
    
    //Are you sure it's open?
    bool fileloaded = file.is_open();
    if (not fileloaded) {
        std::cout << "Error: Couldn't open " << path << std::endl;
    }
    
    //Read through every line in the file, accepting or rejecting buildings.
    int accepted = 0;
    int rejected = 0;
    int lineNum = 0;
    std::string line;
    //Unloaded files are banished to the future.
    if (not fileloaded) goto afterWhile;
    while (std::getline(file, line)) {
        lineNum++;
        line = trimstr(line);
        
        //Skip blank lines and comments.
        if (line.empty() or line[0] == '#') continue;
        
        //Buildings should be a SINGLE entry. not something like Library|Gym
        if (line.find('|') != std::string::npos) {
            std::cout << "Warning: invalid field count from " << path << " on line " << lineNum << ". Offending line: \"" << line << "\"" << std::endl;
            rejected++;
            continue;
        }
        
        //addBuilding decides if its accepted or rejected here. Pretty much only rejects duplicates.
        if (addBuilding(line)) {
            accepted++;
        } else {
            rejected++;
            std::cout << "Warning: duplicate building from " << path << " on line " << lineNum << ". Duplicate building: \"" << line << "\"" << std::endl;
        }
    }
    //Rejoice, the future is here. Unloaded files are back.
    afterWhile:
    std::cout << path << " loaded. Accepted: " << accepted << ", rejected: " << rejected << "." << std::endl;
}

//File loading function, but for connections this time. Does most of the same but rejects having more or less than one bar. It will also reject nodes it can't find in the graph. Or connections that are self-referential. Or duplicate connections. 
void CampusGraph::loadConnections(const std::string& directory) {
    //Open the file.
    const std::string path = directory + "connections.txt";
    std::ifstream file(path);
    
    //Are you sure it's open?
    bool fileloaded = file.is_open();
    if (not fileloaded) {
        std::cout << "Error: Couldn't open " << path << std::endl;
    }
    
    //Read through every line in the file, accepting or rejecting buildings.
    int accepted = 0;
    int rejected = 0;
    int lineNum = 0;
    std::string line;
    //Unloaded files are banished to the future.
    if (not fileloaded) goto afterWhile;
    while (std::getline(file, line)) {
        lineNum++;
        line = trimstr(line);
        
        //Skip blank lines and comments.
        if (line.empty() or line[0] == '#') continue;
        
        //Get bar position
        std::size_t bar = line.find('|');
        
        //Connections should be a TWO entries. Something like Library|Gym.
        //If find and rfind don't agree, there's more than one bar. Kill it with hammers.
        if (bar == std::string::npos or bar != line.rfind('|')) {
            std::cout << "Warning: invalid field count from " << path << " on line " << lineNum << ". Offending line: \"" << line << "\"" << std::endl;
            rejected++;
            continue;
        }
        
        //split into two names.
        const std::string fromName = line.substr(0, bar);
        const std::string toName = line.substr(bar + 1);
        
        //get appropriate nodes
        BuildingNode* from = getBuilding(fromName);
        BuildingNode* to = getBuilding(toName);
        
        if (from == nullptr) {
            rejected++;
            std::cout << "Warning: Invalid 'from' building from " << path << " on line " << lineNum << ". Invalid building: \"" << fromName << "\"" << std::endl;
            continue;
        } else if (to == nullptr) {
            rejected++;
            std::cout << "Warning: Invalid 'to' building from " << path << " on line " << lineNum << ". Invalid building: \"" << toName << "\"" << std::endl;
            continue;
        } else if (from == to) {
            rejected++;
            std::cout << "Warning: self connection from " << path << " on line " << lineNum << ". Offending line: \"" << line << "\"" << std::endl;
            continue;
        }
        
        //addPath decides if its accepted or rejected here. Pretty much only rejects duplicates.
        if (addPath(from, to)) {
            accepted++;
        } else {
            rejected++;
            std::cout << "Warning: duplicate path from " << path << " on line " << lineNum << ". Duplicate path: \"" << line << "\"" << std::endl;
        }
    }
    //Rejoice, the future is here. Unloaded files are back.
    afterWhile:
    std::cout << path << " loaded. Accepted: " << accepted << ", rejected: " << rejected << "." << std::endl;
}
