// Shared data structures, limits, and function declarations for the city graph.
#ifndef common_h
#define common_h

#include <string>
using namespace std;

const int max_nodes = 49;
const int max_roads = 120;
const int inf       = 1000000;

// Represents a district on the grid along with its active status flags.
struct Node {
    string name;
    int  row = 0;
    int  col = 0;
    bool hospital = false;
    bool station  = false;
    bool hazard   = false;
};

// Represents an undirected road connecting two districts.
struct Road {
    int  a = 0;
    int  b = 0;
    int  length = 0;     // distance in km for shortest paths
    int  repairCost = 0; // cost weight for spanning tree
    bool blocked = false;
};

// Stores the grid dimensions, districts, roads, and lookup matrix.
struct City {
    int  rows = 0, cols = 0;
    int  nodeCount = 0;
    int  roadCount = 0;
    Node nodes[max_nodes];
    Road roads[max_roads];
    int  roadAt[max_nodes][max_nodes]; // road index between two nodes, or -1
};

// City setup, lookup, and disaster state updates
void resetCity(City& c);
int  nameToIndex(const City& c, const string& name);
bool roadUsable(const City& c, int roadIndex);
void buildGridCity(City& c, int n);
int  countParts(const City& c, int partOf[]);
int  firstWorkingHospital(const City& c);
int  largestUsablePartStart(const City& c);
string blockNode(City& c, int nodeIdx);
string clearNode(City& c, int nodeIdx);
string blockRoad(City& c, int u, int v);
string reopenRoad(City& c, int u, int v);

// Communication coverage and critical-node analysis
void communicationCheck(const City& c, int nearestStation[], int hops[]);
int  findCriticalNodes(const City& c, bool critical[]);
void getCutOffNodes(const City& c, int removedNode, int cutOff[], int& cutCount);
bool isSplit(const City& c);

// Shortest routes and hospital lookup
int  shortestRoute(const City& c, int from, int to, int path[], int& pathLen);
int  nearestHospitals(const City& c, int from, int order[], int dist[]);

// Minimum spanning tree for baseline and rerouting
int  primBaseline(const City& c, int edges[], int& edgeCount);
int  primReroute(const City& c, int edges[], int& edgeCount, bool reachable[]);

// File save and load
bool saveCity(const City& c, const string& filename);
bool loadCity(City& c, const string& filename);

// Validated console input
bool readInt(const string& prompt, int lo, int hi, int& outVal);
bool readNode(const City& c, const string& prompt, int& outIdx);
bool readStringLine(const string& prompt, string& outStr);

// Console screens and menu
void printMap(const City& c);
bool buildCityManually(City& c);
void printPrimAnalysis(const City& c);
void runMainMenu(City& c);

#endif
