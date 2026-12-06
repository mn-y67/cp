// routes.cpp - Dijkstra shortest route and nearest hospital search.  Owner: Faryal.
#include "common.h"
#include <algorithm>
#include <utility>

static void dijkstraFrom(const City& c, int start, int dist[], int prev[])
{
    bool visited[MAX_NODES];
    for (int i = 0; i < c.nodeCount; i++)
    {
        dist[i] = INF;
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
            if (!visited[i] && dist[i] < INF && (u == -1 || dist[i] < dist[u]))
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

    int dist[MAX_NODES], prev[MAX_NODES];
    dijkstraFrom(c, from, dist, prev);
    if (dist[to] >= INF)
        return -1;

    for (int v = to; v != -1; v = prev[v])
        path[pathLen++] = v;
    reverse(path, path + pathLen);
    return dist[to];
}
