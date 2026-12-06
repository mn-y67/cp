// test_faryal.cpp - Day 1 test for Dijkstra shortestRoute on a hand-built City.
#include "common.h"
#include <iostream>

static int passed = 0, failed = 0;

static void check(bool ok, const string& name)
{
    cout << "  [" << (ok ? "PASS" : "FAIL") << "] " << name << "\n";
    if (ok) passed++; else failed++;
}

int main()
{
    City c;
    resetCity(c);
    c.rows = 2; c.cols = 2; c.nodeCount = 4;
    c.nodes[0].name = "A0"; c.nodes[1].name = "A1";
    c.nodes[2].name = "B0"; c.nodes[3].name = "B1";

    c.roadCount = 4;
    // A0-A1 (5), A0-B0 (2), A1-B1 (4), B0-B1 (3)
    int pairs[4][4] = { {0,1,5,10}, {0,2,2,10}, {1,3,4,10}, {2,3,3,10} };
    for (int i = 0; i < 4; i++)
    {
        int u = pairs[i][0], v = pairs[i][1];
        c.roads[i].a = u; c.roads[i].b = v;
        c.roads[i].length = pairs[i][2]; c.roads[i].repairCost = pairs[i][3];
        c.roadAt[u][v] = c.roadAt[v][u] = i;
    }

    int path[MAX_NODES], len = 0;
    check(shortestRoute(c, 0, 3, path, len) == 5 && len == 3, "A0 -> B1 via B0 = 5 km");
    c.roads[1].blocked = true; // block A0-B0
    check(shortestRoute(c, 0, 3, path, len) == 9 && len == 3, "blocked road avoided: A0 -> A1 -> B1 = 9 km");
    cout << "\n" << passed << " passed, " << failed << " failed\n";
    return failed == 0 ? 0 : 1;
}
