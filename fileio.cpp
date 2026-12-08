// Saves and loads the city layout, node flags, and road states with validation.
#include "common.h"
#include <fstream>
#include <sstream>

// Writes the current city grid, flags, and roads to a text file.
bool saveCity(const City& c, const string& filename)
{
    ofstream out(filename.c_str());
    if (!out)
        return false;

    out << "ROWS " << c.rows << "\n";
    out << "COLS " << c.cols << "\n";
    out << "NODES " << c.nodeCount << "\n";

    for (int i = 0; i < c.nodeCount; i++)
        if (c.nodes[i].hospital)
            out << "HOSPITAL " << c.nodes[i].name << "\n";
    for (int i = 0; i < c.nodeCount; i++)
        if (c.nodes[i].station)
            out << "STATION " << c.nodes[i].name << "\n";
    for (int i = 0; i < c.nodeCount; i++)
        if (c.nodes[i].hazard)
            out << "HAZARD " << c.nodes[i].name << "\n";

    for (int r = 0; r < c.roadCount; r++)
    {
        const Road& rd = c.roads[r];
        out << "ROAD " << c.nodes[rd.a].name << " " << c.nodes[rd.b].name << " "
            << rd.length << " " << rd.repairCost << " "
            << (rd.blocked ? "BLOCKED" : "OPEN") << "\n";
    }
    return static_cast<bool>(out);
}

// Validates grid dimensions and assigns row/column coordinates and names.
static bool initGridMeta(City& tmp, int rows, int cols, int nodes)
{
    if (rows <= 0 || cols <= 0 || nodes < 4 || nodes > max_nodes)
        return false;
    if (rows * cols < nodes || (rows - 1) * cols >= nodes)
        return false;

    tmp.rows = rows;
    tmp.cols = cols;
    tmp.nodeCount = nodes;
    for (int i = 0; i < nodes; i++)
    {
        int r = i / cols;
        int col = i % cols;
        tmp.nodes[i].row = r;
        tmp.nodes[i].col = col;
        ostringstream oss;
        oss << static_cast<char>('A' + r) << col;
        tmp.nodes[i].name = oss.str();
    }
    return true;
}

// Loads a city file into a temporary copy and replaces c only if everything is valid.
bool loadCity(City& c, const string& filename)
{
    ifstream in(filename.c_str());
    if (!in)
        return false;

    int rows = 0, cols = 0, nodes = 0;
    bool hasRows = false, hasCols = false, hasNodes = false;
    bool gridBuilt = false;

    City tmp;
    resetCity(tmp);

    string line;
    while (getline(in, line))
    {
        istringstream iss(line);
        string tag;
        if (!(iss >> tag))
            continue;
        if (tag[0] == '#')
            continue;

        if (tag == "ROWS")
        {
            if (gridBuilt || !(iss >> rows)) return false;
            hasRows = true;
        }
        else if (tag == "COLS")
        {
            if (gridBuilt || !(iss >> cols)) return false;
            hasCols = true;
        }
        else if (tag == "NODES")
        {
            if (gridBuilt || !(iss >> nodes)) return false;
            hasNodes = true;
        }
        else
        {
            if (!hasRows || !hasCols || !hasNodes) return false;
            if (!gridBuilt)
            {
                if (!initGridMeta(tmp, rows, cols, nodes)) return false;
                gridBuilt = true;
            }

            if (tag == "HOSPITAL")
            {
                string n;
                if (!(iss >> n)) return false;
                int idx = nameToIndex(tmp, n);
                if (idx == -1) return false;
                tmp.nodes[idx].hospital = true;
            }
            else if (tag == "STATION")
            {
                string n;
                if (!(iss >> n)) return false;
                int idx = nameToIndex(tmp, n);
                if (idx == -1) return false;
                tmp.nodes[idx].station = true;
            }
            else if (tag == "HAZARD")
            {
                string n;
                if (!(iss >> n)) return false;
                int idx = nameToIndex(tmp, n);
                if (idx == -1) return false;
                tmp.nodes[idx].hazard = true;
            }
            else if (tag == "ROAD")
            {
                string na, nb, status;
                int len = 0, cost = 0;
                if (!(iss >> na >> nb >> len >> cost >> status)) return false;
                int u = nameToIndex(tmp, na);
                int v = nameToIndex(tmp, nb);
                if (u == -1 || v == -1 || u == v || len <= 0 || cost < 0) return false;
                if (status != "OPEN" && status != "BLOCKED") return false;
                if (tmp.roadCount >= max_roads || tmp.roadAt[u][v] != -1) return false;

                int rIdx = tmp.roadCount++;
                tmp.roads[rIdx].a = u;
                tmp.roads[rIdx].b = v;
                tmp.roads[rIdx].length = len;
                tmp.roads[rIdx].repairCost = cost;
                tmp.roads[rIdx].blocked = (status == "BLOCKED");
                tmp.roadAt[u][v] = rIdx;
                tmp.roadAt[v][u] = rIdx;
            }
            else
            {
                return false;
            }
        }
        string extra;
        if (iss >> extra) return false;
    }

    if (!hasRows || !hasCols || !hasNodes)
        return false;
    if (!gridBuilt && !initGridMeta(tmp, rows, cols, nodes))
        return false;

    c = tmp;
    return true;
}
