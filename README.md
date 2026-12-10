# City Disaster Response and Analysis System

A C++ console decision-support program that analyzes a city's road network after a flood or earthquake.

## Team and who built what

| Member | Role | Files |
|---|---|---|
| **Faryal** | Path & network algorithms | `src/routes.cpp`, `src/prim.cpp`, `tests/test_faryal.cpp` |
| **Manahil** | City model & graph analysis | `src/common.h`, `src/city.cpp`, `src/analysis.cpp`, `tests/test_manahil.cpp` |
| **Soha** | Interface, files, testing & docs | `src/main.cpp`, `src/ui.cpp`, `src/input.cpp`, `src/fileio.cpp`, `data/default_city.txt`, `Makefile`, `.gitignore`, `README.md` |

## Build and run

Using `make` (requires `g++`):

```
make          # builds ./disaster
./disaster    # run from the project folder so data/default_city.txt is found
make clean    # removes object files and executable
```

On Windows with MinGW (without `make`):

```
g++ -std=c++11 -Wall -Wextra -o disaster.exe src/*.cpp
disaster.exe
```

Run the test drivers manually:

```
g++ -std=c++11 -Isrc tests/test_faryal.cpp src/city.cpp src/routes.cpp src/prim.cpp src/fileio.cpp -o test_faryal
g++ -std=c++11 -Isrc tests/test_manahil.cpp src/city.cpp src/analysis.cpp -o test_manahil
```

## Project layout

```
├── Makefile
├── README.md
├── data/
│   └── default_city.txt   12-node, 17-road sample city (3 x 4 grid)
├── src/
│   ├── common.h           Node, Road, City structs, constants and prototypes
│   ├── city.cpp           grid builder, road/node blocking, iterative connected parts
│   ├── analysis.cpp       multi-source BFS coverage, iterative Tarjan critical nodes
│   ├── routes.cpp         Dijkstra shortest travel route and sorted nearest hospitals
│   ├── prim.cpp           Prim's MST (baseline and reroute)
│   ├── fileio.cpp         save and load with full validation
│   ├── input.cpp          safe integer, node-name and line input helpers
│   ├── ui.cpp             city map, manual build screens, 12-option menu
│   └── main.cpp           start-up menu and entry point
└── tests/
    ├── test_faryal.cpp
    └── test_manahil.cpp
```

## Algorithms and assumptions

- **Multi-source BFS (`communicationCheck`):** Starts from all non-hazard stations at distance 0 using `<queue>`. Assumes each relay adds roughly a fixed delay per hop; ties go to the lower station index.
- **Iterative DFS (`countParts`, `findCriticalNodes`):** Uses `<stack>` and explicit loops (zero recursion) to count connected parts and find articulation points (`disc[]`/`low[]`) along with cut-off node lists and hospital/station access warnings.
- **Dijkstra (`shortestRoute`, `nearestHospitals`):** Finds shortest routes in km over usable roads (non-blocked roads with non-hazard endpoints) and sorts reachable hospitals by distance using `std::sort`.
- **Prim's MST (`primBaseline`, `primReroute`):** Uses `repairCost` with ties broken by lower road index. `primBaseline` finds the cheapest spanning network over all roads from `A0`; `primReroute` rebuilds the cheapest usable network starting from the first working hospital (or the largest usable part if no hospital is working).
