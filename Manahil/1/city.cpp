// city.cpp - Grid builder, road/node helpers, blocking and connected parts.  Owner: Manahil.
#include "common.h"
#include <cmath>
#include <cstdlib>
#include <cctype>
#include <stack>
#include <sstream>

void resetCity(City& c)
{
    c = City();
    for (int i = 0; i < MAX_NODES; i++)
        for (int j = 0; j < MAX_NODES; j++)
            c.roadAt[i][j] = -1;
}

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

int nameToIndex(const City& c, const string& name)
{
    string key = normalizeName(name);
    if (key.empty()) return -1;
    for (int i = 0; i < c.nodeCount; i++)
        if (c.nodes[i].name == key)
            return i;
    return -1;
}

bool roadUsable(const City& c, int roadIndex)
{
    if (roadIndex < 0 || roadIndex >= c.roadCount) return false;
    const Road& r = c.roads[roadIndex];
    return !r.blocked && !c.nodes[r.a].hazard && !c.nodes[r.b].hazard;
}
