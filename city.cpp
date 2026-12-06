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
