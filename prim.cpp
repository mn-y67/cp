// Prim's minimum spanning tree for the baseline network and disaster rerouting.
#include "common.h"

// Builds the cheapest spanning tree over all roads from A0, ignoring damage.
// Ties are broken by lower road index since roads are scanned in order.
int primBaseline(const City& c, int edges[], int& edgeCount)
{
    edgeCount = 0;
    if (c.nodeCount <= 0) return 0;

    bool inTree[max_nodes];
    for (int i = 0; i < c.nodeCount; i++)
        inTree[i] = false;
    inTree[0] = true;

    int totalCost = 0;
    for (int step = 0; step < c.nodeCount - 1; step++)
    {
        int bestRoad = -1;
        int bestCost = inf;
        for (int r = 0; r < c.roadCount; r++)
        {
            int u = c.roads[r].a;
            int v = c.roads[r].b;
            if (inTree[u] != inTree[v] && c.roads[r].repairCost < bestCost)
            {
                bestCost = c.roads[r].repairCost;
                bestRoad = r;
            }
        }
        if (bestRoad == -1) break;
        edges[edgeCount++] = bestRoad;
        totalCost += bestCost;
        inTree[c.roads[bestRoad].a] = true;
        inTree[c.roads[bestRoad].b] = true;
    }
    return totalCost;
}

// Picks the starting district for rerouting: first working hospital, or largest usable part.
static int primStartNode(const City& c)
{
    int start = firstWorkingHospital(c);
    if (start != -1) return start;
    for (int i = 0; i < c.nodeCount; i++)
        if (!c.nodes[i].hazard) return i;
    return -1;
}

// Rebuilds the cheapest network using only usable roads and marks reachable nodes.
int primReroute(const City& c, int edges[], int& edgeCount, bool reachable[])
{
    edgeCount = 0;
    for (int i = 0; i < c.nodeCount; i++)
        reachable[i] = false;

    int start = primStartNode(c);
    if (start == -1) return 0;

    reachable[start] = true;
    int totalCost = 0;

    for (int step = 0; step < c.nodeCount - 1; step++)
    {
        int bestRoad = -1;
        int bestCost = inf;
        for (int r = 0; r < c.roadCount; r++)
        {
            if (!roadUsable(c, r)) continue;
            int u = c.roads[r].a;
            int v = c.roads[r].b;
            if (reachable[u] != reachable[v] && c.roads[r].repairCost < bestCost)
            {
                bestCost = c.roads[r].repairCost;
                bestRoad = r;
            }
        }
        if (bestRoad == -1) break;
        edges[edgeCount++] = bestRoad;
        totalCost += bestCost;
        reachable[c.roads[bestRoad].a] = true;
        reachable[c.roads[bestRoad].b] = true;
    }
    return totalCost;
}
