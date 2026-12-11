// Console display screens, manual city creation, and the main menu loop.
#include "common.h"
#include <iostream>
#include <iomanip>
#include <sstream>

// Formats a district cell label such as [A0:S] or [C3:H+S].
static string nodeTag(const Node& nd)
{
    string s = nd.name;
    if (nd.hazard)
        s += ":X";
    else if (nd.hospital && nd.station)
        s += ":H+S";
    else if (nd.hospital)
        s += ":H";
    else if (nd.station)
        s += ":S";
    return "[" + s + "]";
}

// Displays the city grid with row letters, column numbers, and status legend.
void printMap(const City& c)
{
    cout << "\nCity Map\n";
    cout << "      ";
    for (int col = 0; col < c.cols; col++)
        cout << left << setw(9) << col;
    cout << "\n";

    for (int r = 0; r < c.rows; r++)
    {
        cout << "  " << static_cast<char>('A' + r) << "   ";
        for (int col = 0; col < c.cols; col++)
        {
            int idx = r * c.cols + col;
            if (idx < c.nodeCount)
                cout << left << setw(9) << nodeTag(c.nodes[idx]);
        }
        cout << "\n";
    }
    cout << right << "\n  H = hospital   S = communication station   X = hazard\n";
}

// Prompts the user for district count, hospitals, and communication stations.
bool buildCityManually(City& c)
{
    cout << "\nBuild a City\n";
    int n = 0;
    if (!readInt("How many nodes? (4 to 49): ", 4, max_nodes, n))
        return false;

    buildGridCity(c, n);
    cout << "City layout: " << c.rows << " rows x " << c.cols
         << " columns (A0 to " << c.nodes[c.nodeCount - 1].name << ")\n\n";

    int hCount = 0;
    ostringstream hp;
    hp << "How many hospitals? (1 to " << n << "): ";
    if (!readInt(hp.str(), 1, n, hCount))
        return false;

    for (int i = 1; i <= hCount; i++)
    {
        while (true)
        {
            int idx = -1;
            ostringstream p;
            p << "Hospital " << i << " location: ";
            if (!readNode(c, p.str(), idx))
                return false;
            if (c.nodes[idx].hospital)
            {
                cout << "  Already a hospital. Choose another node.\n";
                continue;
            }
            c.nodes[idx].hospital = true;
            break;
        }
    }

    int sCount = 0;
    ostringstream sp;
    sp << "\nHow many communication stations? (1 to " << n << "): ";
    if (!readInt(sp.str(), 1, n, sCount))
        return false;

    for (int i = 1; i <= sCount; i++)
    {
        while (true)
        {
            int idx = -1;
            ostringstream p;
            p << "Station " << i << " location: ";
            if (!readNode(c, p.str(), idx))
                return false;
            if (c.nodes[idx].station)
            {
                cout << "  Already a station. Choose another node.\n";
                continue;
            }
            c.nodes[idx].station = true;
            if (c.nodes[idx].hospital)
                cout << "  (" << c.nodes[idx].name << " will be both a hospital and a station.)\n";
            break;
        }
    }

    cout << "\nCity created: " << c.nodeCount << " nodes, " << c.roadCount << " roads.\n";
    return true;
}

// Prints each node's road connections and the cheapest baseline spanning tree.
void printPrimAnalysis(const City& c)
{
    cout << "\nPrim's Analysis\n";
    cout << "Connections from each node (length km / repair cost):\n\n";
    for (int u = 0; u < c.nodeCount; u++)
    {
        cout << c.nodes[u].name << " is connected to: ";
        bool first = true;
        for (int v = 0; v < c.nodeCount; v++)
        {
            int rIdx = c.roadAt[u][v];
            if (rIdx != -1)
            {
                if (!first) cout << ", ";
                cout << c.nodes[v].name << " (" << c.roads[rIdx].length
                     << " km / " << c.roads[rIdx].repairCost << ")";
                first = false;
            }
        }
        cout << "\n";
    }

    int edges[max_nodes], edgeCount = 0;
    int total = primBaseline(c, edges, edgeCount);
    cout << "\nCheapest network that connects the whole city (starting at " << c.nodes[0].name << "):\n";
    for (int i = 0; i < edgeCount; i++)
    {
        const Road& rd = c.roads[edges[i]];
        cout << " " << setw(2) << (i + 1) << ". " << c.nodes[rd.a].name << " - "
             << c.nodes[rd.b].name << "   cost " << rd.repairCost << "\n";
    }
    cout << "Total cost: " << total << " (" << edgeCount << " of " << c.roadCount << " roads)\n";
}

// Checks if the city split after damage and offers to compute a rerouted tree.
static void handleReroutePrompt(const City& c, const string& actionSummary)
{
    int partOf[max_nodes];
    int parts = countParts(c, partOf);
    if (parts <= 1)
        return;

    cout << "\nWarning: " << actionSummary << " The city has split into " << parts << " parts.\n";
    cout << "  1. Reroute (rebuild the cheapest network from what is still usable)\n";
    cout << "  2. Continue without rerouting\n";
    int choice = 2;
    if (!readInt("Enter choice: ", 1, 2, choice) || choice == 2)
        return;

    int edges[max_nodes], edgeCount = 0;
    bool reachable[max_nodes];
    int total = primReroute(c, edges, edgeCount, reachable);

    cout << "\nRerouted Network\n";
    for (int i = 0; i < edgeCount; i++)
    {
        const Road& rd = c.roads[edges[i]];
        cout << " " << setw(2) << (i + 1) << ". " << c.nodes[rd.a].name << " - "
             << c.nodes[rd.b].name << "   cost " << rd.repairCost << "\n";
    }
    cout << "Rerouted network cost: " << total << "\n";

    bool anyUnreachable = false;
    for (int i = 0; i < c.nodeCount; i++)
        if (!c.nodes[i].hazard && !reachable[i])
        {
            if (!anyUnreachable)
            {
                cout << "Not reachable (still exists): ";
                anyUnreachable = true;
            }
            else
                cout << ", ";
            cout << c.nodes[i].name;
        }
    if (anyUnreachable) cout << "\n";
}

// Prints a sequence of node names separated by arrows.
static void printPath(const City& c, const int path[], int pathLen)
{
    for (int i = 0; i < pathLen; i++)
        cout << c.nodes[path[i]].name << (i + 1 < pathLen ? " -> " : "");
}

// Prompts for two nodes and displays the shortest travel path in km.
static void optionTravel(const City& c)
{
    int from = -1, to = -1;
    if (!readNode(c, "Start node: ", from)) return;
    if (!readNode(c, "End node: ", to)) return;

    if (c.nodes[from].hazard)
    {
        cout << c.nodes[from].name << " is a hazard. Cannot travel from or to it.\n";
        return;
    }
    if (c.nodes[to].hazard)
    {
        cout << c.nodes[to].name << " is a hazard. Cannot travel from or to it.\n";
        return;
    }
    if (from == to)
    {
        cout << "Distance 0. Already there.\n";
        return;
    }

    int path[max_nodes], pathLen = 0;
    int dist = shortestRoute(c, from, to, path, pathLen);
    if (dist < 0)
    {
        cout << "No route. " << c.nodes[to].name << " is cut off from " << c.nodes[from].name << ".\n";
        return;
    }
    cout << "\nRoute: ";
    printPath(c, path, pathLen);
    cout << "\nDistance: " << dist << " km\n";
}

// Lists every reachable non-hazard hospital from a starting node, nearest first.
static void optionNearestHospital(const City& c)
{
    int from = -1;
    if (!readNode(c, "Start node: ", from)) return;
    if (c.nodes[from].hazard)
    {
        cout << c.nodes[from].name << " is a hazard. Cannot travel from or to it.\n";
        return;
    }

    bool anyWorkingHospital = false;
    for (int i = 0; i < c.nodeCount; i++)
        if (c.nodes[i].hospital && !c.nodes[i].hazard)
            anyWorkingHospital = true;

    if (!anyWorkingHospital)
    {
        cout << "No hospital available.\n";
        return;
    }

    int order[max_nodes], dist[max_nodes];
    int count = nearestHospitals(c, from, order, dist);
    if (count == 0)
    {
        cout << "No hospital access. " << c.nodes[from].name << " is cut off from all hospitals.\n";
        return;
    }

    cout << "\nHospitals reachable (nearest first):\n";
    for (int i = 0; i < count; i++)
    {
        int path[max_nodes], pathLen = 0;
        shortestRoute(c, from, order[i], path, pathLen);
        cout << "  " << left << setw(4) << c.nodes[order[i]].name
             << right << setw(3) << dist[i] << " km    Route: ";
        printPath(c, path, pathLen);
        cout << "\n";
    }
}

// Displays hop counts from the nearest communication station and uncovered nodes.
static void optionCommunication(const City& c)
{
    bool anyStation = false;
    cout << "\nStations: ";
    for (int i = 0; i < c.nodeCount; i++)
        if (c.nodes[i].station && !c.nodes[i].hazard)
        {
            if (anyStation) cout << ", ";
            cout << c.nodes[i].name;
            anyStation = true;
        }
    if (!anyStation)
    {
        cout << "none\nNo communication coverage.\n";
        return;
    }
    cout << "\n\n";

    int nearest[max_nodes], hops[max_nodes];
    communicationCheck(c, nearest, hops);

    cout << left << setw(7) << "Node" << setw(18) << "Nearest station" << "Hops\n";
    int maxHops = -1, farthestNode = -1, firstUncovered = -1;
    string noSignalList;
    for (int i = 0; i < c.nodeCount; i++)
    {
        if (c.nodes[i].hazard)
        {
            cout << left << setw(7) << c.nodes[i].name << setw(18) << "Hazard" << "-\n";
            continue;
        }
        if (hops[i] == -1)
        {
            cout << left << setw(7) << c.nodes[i].name << setw(18) << "no signal" << "-\n";
            if (!noSignalList.empty()) noSignalList += ", ";
            noSignalList += c.nodes[i].name;
            if (firstUncovered == -1) firstUncovered = i;
        }
        else
        {
            cout << left << setw(7) << c.nodes[i].name
                 << setw(18) << c.nodes[nearest[i]].name << hops[i] << "\n";
            if (hops[i] > maxHops)
            {
                maxHops = hops[i];
                farthestNode = i;
            }
        }
    }
    cout << right;

    if (maxHops >= 0)
        cout << "\nFarthest covered nodes: " << maxHops << " hops\n";
    if (noSignalList.empty())
        cout << "Nodes with no signal: none\n";
    else
    {
        cout << "No signal: " << noSignalList << "\n";
        cout << "Suggestion: place a new station at " << c.nodes[firstUncovered].name << ".\n";
    }
    if (noSignalList.empty() && farthestNode != -1 && maxHops > 0)
        cout << "Suggestion: place a new station at " << c.nodes[farthestNode].name
             << " to reduce max hops.\n";
}

// Lists critical nodes along with the districts, hospitals, and stations they would isolate.
static void optionCriticalNodes(const City& c)
{
    bool critical[max_nodes];
    int count = findCriticalNodes(c, critical);
    if (count == 0)
    {
        cout << "\nNo critical nodes. Every node has a second way in.\n";
        return;
    }

    cout << "\nCritical nodes (their loss would split the city):\n\n";
    for (int u = 0; u < c.nodeCount; u++)
    {
        if (!critical[u]) continue;
        int cutOff[max_nodes], cutCount = 0;
        getCutOffNodes(c, u, cutOff, cutCount);

        cout << c.nodes[u].name << " -> would cut off: ";
        string hospCut, statCut;
        for (int k = 0; k < cutCount; k++)
        {
            int v = cutOff[k];
            if (k > 0) cout << ", ";
            cout << c.nodes[v].name;
            if (c.nodes[v].hospital)
            {
                if (!hospCut.empty()) hospCut += ", ";
                hospCut += c.nodes[v].name;
            }
            if (c.nodes[v].station)
            {
                if (!statCut.empty()) statCut += ", ";
                statCut += c.nodes[v].name;
            }
        }
        cout << "\n";
        if (!hospCut.empty())
            cout << "Critical (hospital access): " << c.nodes[u].name
                 << " is the only link to the hospital at " << hospCut << ".\n";
        if (!statCut.empty())
            cout << "Critical (station): " << c.nodes[u].name
                 << " is the only link to the station at " << statCut << ".\n";
    }
}

// Runs the interactive main menu until the user exits or closes input.
void runMainMenu(City& c)
{
    while (true)
    {
        cout << "\nMain Menu\n";
        cout << "Analysis:\n";
        cout << "  1. Node-to-node travel               (Dijkstra)\n";
        cout << "  2. Nearest hospital                  (Dijkstra)\n";
        cout << "  3. Communication check               (BFS)\n";
        cout << "  4. Find critical nodes               (DFS)\n";
        cout << "  5. Cheapest network, Prim's analysis (Prim's)\n";
        cout << "Disaster:\n";
        cout << "  6. Block a node\n";
        cout << "  7. Block a road\n";
        cout << "  8. Clear a node\n";
        cout << "  9. Reopen a road\n";
        cout << "City:\n";
        cout << " 10. View map\n";
        cout << " 11. Save city\n";
        cout << " 12. Load city\n";
        cout << "  0. Exit\n";

        int choice = 0;
        if (!readInt("Enter choice: ", 0, 12, choice) || choice == 0)
            return;

        if (choice == 1) optionTravel(c);
        else if (choice == 2) optionNearestHospital(c);
        else if (choice == 3) optionCommunication(c);
        else if (choice == 4) optionCriticalNodes(c);
        else if (choice == 5) printPrimAnalysis(c);
        else if (choice == 6)
        {
            int u = -1;
            if (readNode(c, "Enter node: ", u))
            {
                bool wasOpen = !c.nodes[u].hazard;
                cout << blockNode(c, u) << "\n";
                if (wasOpen)
                    handleReroutePrompt(c, c.nodes[u].name + " is now a hazard.");
            }
        }
        else if (choice == 7)
        {
            int u = -1, v = -1;
            if (readNode(c, "Enter first node: ", u) && readNode(c, "Enter second node: ", v))
            {
                int rIdx = c.roadAt[u][v];
                bool wasOpen = (rIdx != -1 && !c.roads[rIdx].blocked);
                cout << blockRoad(c, u, v) << "\n";
                if (wasOpen)
                    handleReroutePrompt(c, "Road " + c.nodes[u].name + " - " + c.nodes[v].name + " is blocked.");
            }
        }
        else if (choice == 8)
        {
            int u = -1;
            if (readNode(c, "Enter node to clear: ", u))
                cout << clearNode(c, u) << "\n";
        }
        else if (choice == 9)
        {
            int u = -1, v = -1;
            if (readNode(c, "Enter first node: ", u) && readNode(c, "Enter second node: ", v))
                cout << reopenRoad(c, u, v) << "\n";
        }
        else if (choice == 10) printMap(c);
        else if (choice == 11)
        {
            string fname;
            if (readStringLine("Save filename: ", fname))
                cout << (saveCity(c, fname) ? "City saved.\n" : "Could not save file.\n");
        }
        else if (choice == 12)
        {
            string fname;
            if (readStringLine("Load filename: ", fname))
            {
                if (loadCity(c, fname))
                {
                    cout << "City loaded.\n";
                    printMap(c);
                    printPrimAnalysis(c);
                }
                else
                    cout << "Could not load file.\n";
            }
        }
    }
}
