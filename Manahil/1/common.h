// common.h - Shared structures, constants and function prototypes.
// Owner: Manahil.  Final after Day 1.
#ifndef COMMON_H
#define COMMON_H

#include <string>
using namespace std;

const int MAX_NODES = 49;
const int MAX_ROADS = 120;
const int INF       = 1000000;

struct Node {
    string name;     // "A0", "B3", ...
    int  row = 0;
    int  col = 0;
    bool hospital = false;
    bool station  = false;
    bool hazard   = false;
};

struct Road {
    int  a = 0;          // node index
    int  b = 0;          // node index
    int  length = 0;     // km, used by Dijkstra
    int  repairCost = 0; // repair cost, used by Prim's
    bool blocked = false;
};

struct City {
    int  rows = 0, cols = 0;
    int  nodeCount = 0;
    int  roadCount = 0;
    Node nodes[MAX_NODES];
    Road roads[MAX_ROADS];
    int  roadAt[MAX_NODES][MAX_NODES]; // road index between two nodes, or -1
};

// --- City helpers & operations (city.cpp) ---
void resetCity(City& c);
int  nameToIndex(const City& c, const string& name);   // -1 if not found
bool roadUsable(const City& c, int roadIndex);         // not blocked and no hazard end
void buildGridCity(City& c, int n);
int  countParts(const City& c, int partOf[]);          // iterative DFS flood fill
int  firstWorkingHospital(const City& c);
int  largestUsablePartStart(const City& c);
string blockNode(City& c, int nodeIdx);
string clearNode(City& c, int nodeIdx);
string blockRoad(City& c, int u, int v);
string reopenRoad(City& c, int u, int v);

// --- Network analysis (analysis.cpp) ---
void communicationCheck(const City& c, int nearestStation[], int hops[]); // -1 = no signal
int  findCriticalNodes(const City& c, bool critical[]);                   // count
void getCutOffNodes(const City& c, int removedNode, int cutOff[], int& cutCount);
bool isSplit(const City& c);

// --- Routes / Dijkstra (routes.cpp) ---
int  shortestRoute(const City& c, int from, int to, int path[], int& pathLen); // km, or -1
int  nearestHospitals(const City& c, int from, int order[], int dist[]);       // count, sorted

// --- Prim's MST (prim.cpp) ---
int  primBaseline(const City& c, int edges[], int& edgeCount);                 // total cost
int  primReroute(const City& c, int edges[], int& edgeCount, bool reachable[]);

// --- File I/O (fileio.cpp) ---
bool saveCity(const City& c, const string& filename);
bool loadCity(City& c, const string& filename);

// --- Input helpers (input.cpp) ---
bool readInt(const string& prompt, int lo, int hi, int& outVal);
bool readNode(const City& c, const string& prompt, int& outIdx);
bool readStringLine(const string& prompt, string& outStr);

// --- User interface (ui.cpp) ---
void printMap(const City& c);
bool buildCityManually(City& c);
void printPrimAnalysis(const City& c);
void runMainMenu(City& c);

#endif
