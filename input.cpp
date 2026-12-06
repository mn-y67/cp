// Validated console input helpers for numbers, district names, and filenames.
#include "common.h"
#include <iostream>
#include <sstream>

// Reads an integer in [lo, hi], rejecting letters or extra characters.
// Returns false if the input stream ends.
bool readInt(const string& prompt, int lo, int hi, int& outVal)
{
    string line;
    while (true)
    {
        cout << prompt;
        if (!getline(cin, line))
            return false;

        istringstream iss(line);
        long long val = 0;
        string extra;
        if ((iss >> val) && !(iss >> extra))
        {
            if (val >= lo && val <= hi)
            {
                outVal = static_cast<int>(val);
                return true;
            }
            if (lo == 0 && val < 0)
                cout << "  Value must be 0 or more.\n";
            else
                cout << "  Please enter a number from " << lo << " to " << hi << ".\n";
        }
        else
        {
            cout << "  Invalid input. Enter a whole number (" << lo << " to " << hi << ").\n";
        }
    }
}

// Reads a valid district name (case-insensitive) and stores its node index.
bool readNode(const City& c, const string& prompt, int& outIdx)
{
    string line;
    while (true)
    {
        cout << prompt;
        if (!getline(cin, line))
            return false;

        int idx = nameToIndex(c, line);
        if (idx != -1)
        {
            outIdx = idx;
            return true;
        }
        string last = (c.nodeCount > 0) ? c.nodes[c.nodeCount - 1].name : "A0";
        cout << "  Node not found. Valid range: A0 to " << last << ".\n";
    }
}

// Reads a single non-empty word or filename from the console.
bool readStringLine(const string& prompt, string& outStr)
{
    string line;
    while (true)
    {
        cout << prompt;
        if (!getline(cin, line))
            return false;

        istringstream iss(line);
        if (iss >> outStr)
            return true;
        cout << "  Please enter a non-empty value.\n";
    }
}
