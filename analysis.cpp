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

// Finds articulation points (nodes whose loss splits the usable network) using
// iterative Tarjan DFS with discovery times and low-link values.
int findCriticalNodes(const City& c, bool critical[])
{
    int disc[max_nodes], low[max_nodes], parent[max_nodes], childCount[max_nodes], nextV[max_nodes];
    for (int i = 0; i < c.nodeCount; i++)
    {
        critical[i] = false;
        disc[i] = -1;
        low[i] = -1;
        parent[i] = -1;
        childCount[i] = 0;
        nextV[i] = 0;
    }

    int timer = 0;
    for (int root = 0; root < c.nodeCount; root++)
    {
        if (c.nodes[root].hazard || disc[root] != -1)
            continue;

        stack<int> st;
        disc[root] = low[root] = timer++;
        st.push(root);

        while (!st.empty())
        {
            int u = st.top();
            int v = -1;
            while (nextV[u] < c.nodeCount)
            {
                int cand = nextV[u]++;
                int rIdx = c.roadAt[u][cand];
                if (rIdx != -1 && roadUsable(c, rIdx))
                {
                    v = cand;
                    break;
                }
            }

            if (v != -1)
            {
                if (disc[v] == -1)
                {
                    parent[v] = u;
                    childCount[u]++;
                    disc[v] = low[v] = timer++;
                    st.push(v);
                }
                else if (v != parent[u])
                {
                    low[u] = min(low[u], disc[v]);
                }
            }
            else
            {
                st.pop();
                int p = parent[u];
                if (p != -1)
                {
                    low[p] = min(low[p], low[u]);
                    if (parent[p] == -1 && childCount[p] >= 2)
                        critical[p] = true;
                    if (parent[p] != -1 && low[u] >= disc[p])
                        critical[p] = true;
                }
            }
        }
    }

    int count = 0;
    for (int i = 0; i < c.nodeCount; i++)
        if (critical[i]) count++;
    return count;
}

// Flood-fills the component without removedNode and collects every node
// that gets separated from the largest remaining piece.
void getCutOffNodes(const City& c, int removedNode, int cutOff[], int& cutCount)
{
    cutCount = 0;
    if (removedNode < 0 || removedNode >= c.nodeCount || c.nodes[removedNode].hazard)
        return;

    int partOf[max_nodes];
    countParts(c, partOf);
    int targetPart = partOf[removedNode];

    int comp[max_nodes];
    for (int i = 0; i < c.nodeCount; i++) comp[i] = -1;

    int pieces = 0;
    int bestPiece = -1, bestSize = -1;
    for (int start = 0; start < c.nodeCount; start++)
    {
        if (start == removedNode || partOf[start] != targetPart || comp[start] != -1)
            continue;

        stack<int> st;
        st.push(start);
        comp[start] = pieces;
        int sz = 0;

        while (!st.empty())
        {
            int u = st.top();
            st.pop();
            sz++;
            for (int v = 0; v < c.nodeCount; v++)
            {
                if (v == removedNode) continue;
                int rIdx = c.roadAt[u][v];
                if (rIdx != -1 && roadUsable(c, rIdx) && comp[v] == -1)
                {
                    comp[v] = pieces;
                    st.push(v);
                }
            }
        }
        if (sz > bestSize)
        {
            bestSize = sz;
            bestPiece = pieces;
        }
        pieces++;
    }

    for (int i = 0; i < c.nodeCount; i++)
        if (comp[i] != -1 && comp[i] != bestPiece)
            cutOff[cutCount++] = i;
}

// Returns true if the usable network is broken into more than one part.
bool isSplit(const City& c)
{
    int partOf[max_nodes];
    return countParts(c, partOf) > 1;
}
