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
