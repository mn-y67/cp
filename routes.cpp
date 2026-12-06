// Dijkstra shortest paths and sorted nearest-hospital search.
#include "common.h"
#include <algorithm>
#include <utility>

// Computes shortest distances in km and previous-node links from start over usable roads.
static void dijkstraFrom(const City& c, int start, int dist[], int prev[])
{
    bool visited[max_nodes];
    for (int i = 0; i < c.nodeCount; i++)
    {
        dist[i] = inf;
        prev[i] = -1;
        visited[i] = false;
    }
    if (start < 0 || start >= c.nodeCount || c.nodes[start].hazard)
        return;

    dist[start] = 0;
    for (int step = 0; step < c.nodeCount; step++)
    {
        int u = -1;
        for (int i = 0; i < c.nodeCount; i++)
            if (!visited[i] && dist[i] < inf && (u == -1 || dist[i] < dist[u]))
                u = i;
        if (u == -1)
            break;

        visited[u] = true;
        for (int v = 0; v < c.nodeCount; v++)
        {
            int rIdx = c.roadAt[u][v];
            if (rIdx != -1 && roadUsable(c, rIdx))
            {
                int nd = dist[u] + c.roads[rIdx].length;
                if (nd < dist[v])
                {
                    dist[v] = nd;
                    prev[v] = u;
                }
            }
        }
    }
}

// Finds the shortest route in km from one district to another, skipping hazards.
// Returns total distance, or -1 if unreachable or either endpoint is a hazard.
int shortestRoute(const City& c, int from, int to, int path[], int& pathLen)
{
    pathLen = 0;
    if (from < 0 || from >= c.nodeCount || to < 0 || to >= c.nodeCount)
        return -1;
    if (c.nodes[from].hazard || c.nodes[to].hazard)
        return -1;
    if (from == to)
    {
        path[0] = from;
        pathLen = 1;
        return 0;
    }

    int dist[max_nodes], prev[max_nodes];
    dijkstraFrom(c, from, dist, prev);
    if (dist[to] >= inf)
        return -1;

    for (int v = to; v != -1; v = prev[v])
        path[pathLen++] = v;
    reverse(path, path + pathLen);
    return dist[to];
}

// Finds all reachable non-hazard hospitals from start and sorts them nearest first.
int nearestHospitals(const City& c, int from, int order[], int dist[])
{
    if (from < 0 || from >= c.nodeCount || c.nodes[from].hazard)
        return 0;

    int allDist[max_nodes], prev[max_nodes];
    dijkstraFrom(c, from, allDist, prev);

    pair<int, int> items[max_nodes];
    int count = 0;
    for (int i = 0; i < c.nodeCount; i++)
    {
        if (c.nodes[i].hospital && !c.nodes[i].hazard && allDist[i] < inf)
            items[count++] = make_pair(allDist[i], i);
    }

    sort(items, items + count);
    for (int i = 0; i < count; i++)
    {
        dist[i] = items[i].first;
        order[i] = items[i].second;
    }
    return count;
}
