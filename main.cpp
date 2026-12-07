// Startup menu wired to manual city building and map display.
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
        if (choice == 2)
        {
            if (buildCityManually(c))
                printMap(c);
        }
        else
            cout << "File loading is not available yet.\n";
    }
}
