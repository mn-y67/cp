// City grid construction, node lookup, road/node blocking, and connectivity checks.
#include "common.h"
#include <cmath>
#include <cstdlib>
#include <cctype>
#include <stack>
#include <sstream>

// Clears all city fields and marks every pair of nodes as having no road.
void resetCity(City& c)
{
    c = City();
    for (int i = 0; i < max_nodes; i++)
        for (int j = 0; j < max_nodes; j++)
            c.roadAt[i][j] = -1;
}

// Strips whitespace and converts a node label to uppercase for matching.
static string normalizeName(const string& s)
{
    string out;
    for (size_t i = 0; i < s.size(); i++)
    {
        if (!isspace(static_cast<unsigned char>(s[i])))
            out += static_cast<char>(toupper(static_cast<unsigned char>(s[i])));
    }
    return out;
}

// Returns the array index of a node name (case-insensitive), or -1 if missing.
int nameToIndex(const City& c, const string& name)
{
    string key = normalizeName(name);
    if (key.empty()) return -1;
    for (int i = 0; i < c.nodeCount; i++)
        if (c.nodes[i].name == key)
            return i;
    return -1;
}

// Returns true when a road is open and neither endpoint is marked as a hazard.
bool roadUsable(const City& c, int roadIndex)
{
    if (roadIndex < 0 || roadIndex >= c.roadCount) return false;
    const Road& r = c.roads[roadIndex];
    return !r.blocked && !c.nodes[r.a].hazard && !c.nodes[r.b].hazard;
}

// Appends a road between two nodes and updates the lookup table.
static void addGridRoad(City& c, int a, int b, int len, int cost)
{
    int idx = c.roadCount++;
    c.roads[idx].a = a;
    c.roads[idx].b = b;
    c.roads[idx].length = len;
    c.roads[idx].repairCost = cost;
    c.roads[idx].blocked = false;
    c.roadAt[a][b] = idx;
    c.roadAt[b][a] = idx;
}

// Places n districts on a grid and links each to its right and lower neighbor
// with random road lengths (2 to 9 km) and repair costs (10 to 50 in steps of 5).
void buildGridCity(City& c, int n)
{
    resetCity(c);
    if (n < 4) n = 4;
    if (n > max_nodes) n = max_nodes;

    c.nodeCount = n;
    c.cols = static_cast<int>(ceil(sqrt(static_cast<double>(n))));
    c.rows = (n + c.cols - 1) / c.cols;

    for (int i = 0; i < n; i++)
    {
        int r = i / c.cols;
        int col = i % c.cols;
        c.nodes[i].row = r;
        c.nodes[i].col = col;
        ostringstream oss;
        oss << static_cast<char>('A' + r) << col;
        c.nodes[i].name = oss.str();
    }

    for (int i = 0; i < n; i++)
    {
        int r = c.nodes[i].row;
        int col = c.nodes[i].col;
        if (col + 1 < c.cols && i + 1 < n)
        {
            int len = 2 + rand() % 8;
            int cost = (2 + rand() % 9) * 5;
            addGridRoad(c, i, i + 1, len, cost);
        }
        if (r + 1 < c.rows && i + c.cols < n)
        {
            int len = 2 + rand() % 8;
            int cost = (2 + rand() % 9) * 5;
            addGridRoad(c, i, i + c.cols, len, cost);
        }
    }
}

// Labels each usable connected component using an iterative stack-based DFS.
// Hazard nodes are given -1; returns the total number of separate usable parts.
int countParts(const City& c, int partOf[])
{
    for (int i = 0; i < c.nodeCount; i++)
        partOf[i] = -1;

    int parts = 0;
    for (int start = 0; start < c.nodeCount; start++)
    {
        if (c.nodes[start].hazard || partOf[start] != -1)
            continue;

        stack<int> st;
        st.push(start);
        partOf[start] = parts;

        while (!st.empty())
        {
            int u = st.top();
            st.pop();
            for (int v = 0; v < c.nodeCount; v++)
            {
                int rIdx = c.roadAt[u][v];
                if (rIdx != -1 && roadUsable(c, rIdx) && partOf[v] == -1)
                {
                    partOf[v] = parts;
                    st.push(v);
                }
            }
        }
        parts++;
    }
    return parts;
}

// Returns the index of the first non-hazard hospital, or -1 if none are working.
int firstWorkingHospital(const City& c)
{
    for (int i = 0; i < c.nodeCount; i++)
        if (c.nodes[i].hospital && !c.nodes[i].hazard)
            return i;
    return -1;
}

// Returns the first node of the largest connected non-hazard component, or -1.
int largestUsablePartStart(const City& c)
{
    int partOf[max_nodes];
    int parts = countParts(c, partOf);
    if (parts == 0) return -1;

    int bestSize = -1, bestNode = -1;
    for (int p = 0; p < parts; p++)
    {
        int sz = 0, firstNode = -1;
        for (int i = 0; i < c.nodeCount; i++)
        {
            if (partOf[i] == p)
            {
                sz++;
                if (firstNode == -1) firstNode = i;
            }
        }
        if (sz > bestSize)
        {
            bestSize = sz;
            bestNode = firstNode;
        }
    }
    return bestNode;
}

// Marks a district as a hazard and returns a summary message.
string blockNode(City& c, int nodeIdx)
{
    if (nodeIdx < 0 || nodeIdx >= c.nodeCount) return "Node not found.";
    if (c.nodes[nodeIdx].hazard) return "Already blocked.";

    c.nodes[nodeIdx].hazard = true;
    int deg = 0;
    for (int v = 0; v < c.nodeCount; v++)
        if (c.roadAt[nodeIdx][v] != -1) deg++;

    ostringstream msg;
    msg << c.nodes[nodeIdx].name << " is now a hazard. Its " << deg << " road(s) are unusable.";
    if (c.nodes[nodeIdx].hospital) msg << "\nCritical: hospital lost at " << c.nodes[nodeIdx].name << ".";
    if (c.nodes[nodeIdx].station)  msg << "\nCritical: station lost at " << c.nodes[nodeIdx].name << ".";
    return msg.str();
}

// Removes the hazard flag from a district so it can be used again.
string clearNode(City& c, int nodeIdx)
{
    if (nodeIdx < 0 || nodeIdx >= c.nodeCount) return "Node not found.";
    if (!c.nodes[nodeIdx].hazard) return "Already open.";

    c.nodes[nodeIdx].hazard = false;
    return c.nodes[nodeIdx].name + " is cleared and usable again.";
}

// Marks the road between two adjacent districts as blocked.
string blockRoad(City& c, int u, int v)
{
    if (u < 0 || v < 0 || u >= c.nodeCount || v >= c.nodeCount) return "Node not found.";
    int rIdx = c.roadAt[u][v];
    if (rIdx == -1) return "No road between " + c.nodes[u].name + " and " + c.nodes[v].name + ".";
    if (c.roads[rIdx].blocked) return "Already blocked.";

    c.roads[rIdx].blocked = true;
    return "Road " + c.nodes[u].name + " - " + c.nodes[v].name + " is now blocked.";
}

// Reopens a blocked road between two adjacent districts.
string reopenRoad(City& c, int u, int v)
{
    if (u < 0 || v < 0 || u >= c.nodeCount || v >= c.nodeCount) return "Node not found.";
    int rIdx = c.roadAt[u][v];
    if (rIdx == -1) return "No road between " + c.nodes[u].name + " and " + c.nodes[v].name + ".";
    if (!c.roads[rIdx].blocked) return "Already open.";

    c.roads[rIdx].blocked = false;
    return "Road " + c.nodes[u].name + " - " + c.nodes[v].name + " is now open.";
}
