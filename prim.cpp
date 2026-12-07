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
