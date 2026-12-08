// Startup menu with default city loading, manual creation, and file loading.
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

        bool loaded = false;
        if (choice == 1)
        {
            loaded = loadCity(c, "data/default_city.txt");
            if (!loaded) cout << "Could not load file.\n";
        }
        else if (choice == 2)
            loaded = buildCityManually(c);
        else if (choice == 3)
        {
            string fname;
            if (readStringLine("Load filename: ", fname))
            {
                loaded = loadCity(c, fname);
                if (!loaded) cout << "Could not load file.\n";
            }
        }
        if (loaded)
            printMap(c);
    }
}
