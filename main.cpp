// Program entry point: loads or builds a city, shows analysis, and runs the menu.
#include "common.h"
#include <iostream>
#include <cstdlib>
#include <ctime>

int main()
{
    srand(static_cast<unsigned>(time(0)));
    City c;
    resetCity(c);

    while (true)
    {
        cout << "\nCity Disaster Response and Analysis System\n";
        cout << " 1. Load the default city\n";
        cout << " 2. Build a city manually\n";
        cout << " 3. Load a saved city\n";
        cout << " 0. Exit\n";

        int choice = 0;
        if (!readInt("Enter choice: ", 0, 3, choice) || choice == 0)
            return 0;

        bool ready = false;
        if (choice == 1)
        {
            ready = loadCity(c, "data/default_city.txt");
            if (!ready) cout << "Could not load file.\n";
        }
        else if (choice == 2)
        {
            ready = buildCityManually(c);
        }
        else if (choice == 3)
        {
            string fname;
            if (readStringLine("Load filename: ", fname))
            {
                ready = loadCity(c, fname);
                if (!ready) cout << "Could not load file.\n";
            }
        }

        if (ready)
        {
            printMap(c);
            printPrimAnalysis(c);
            runMainMenu(c);
            return 0;
        }
    }
}
