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
