// Communication coverage (BFS) and critical-node detection (iterative DFS).
#include "common.h"
#include <queue>
#include <stack>
#include <algorithm>

// Runs multi-source BFS from all active stations to find hop counts and nearest stations.
// Stations are queued in ascending index order so ties go to the lower station index.
void communicationCheck(const City& c, int nearestStation[], int hops[])
{
    queue<int> q;
    for (int i = 0; i < c.nodeCount; i++)
    {
        nearestStation[i] = -1;
        hops[i] = -1;
        if (c.nodes[i].station && !c.nodes[i].hazard)
        {
            nearestStation[i] = i;
            hops[i] = 0;
            q.push(i);
        }
    }

    while (!q.empty())
    {
        int u = q.front();
        q.pop();
        for (int v = 0; v < c.nodeCount; v++)
        {
            int rIdx = c.roadAt[u][v];
            if (rIdx != -1 && roadUsable(c, rIdx) && hops[v] == -1)
            {
                hops[v] = hops[u] + 1;
                nearestStation[v] = nearestStation[u];
                q.push(v);
            }
        }
    }
}
