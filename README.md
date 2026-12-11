# Project Proposal Document

---

## 1. Project Title

### **City Disaster Response and Analysis System**
*A Modular C++ Console Decision-Support Simulator for Post-Disaster Urban Graph Analysis, Emergency Routing, and Network Recovery*

| Project Attribute | Specification |
|---|---|
| **Language & Standard** | C++11 (`g++ -std=c++11 -Wall -Wextra`) |
| **Architecture** | 9 modular source files (`common.h` + 8 `.cpp` modules) |
| **Core Algorithms** | Multi-Source BFS, Iterative Tarjan DFS, Dijkstra's Algorithm, Prim's MST |
| **Interface Type** | Validated Console Interface (12-option interactive menu + startup workflow) |
| **Team Members** | Faryal Khalid (`09-131262-025`), Manahil Nayab (`09-131262-041`), Suha Ali Khan (`09-131262-087`) |

---

## 2. Problem Statement

### What Specific Problem Are We Solving?
Modern cities rely on tightly coupled road networks for ambulance dispatch, hospital access, supply transport, and emergency communication relays. When a major disaster—such as an earthquake, urban flood, or hazardous industrial spill—strikes a city, the road network degrades in two fundamentally different ways:

1. **Localized Road Failures (`blocked` edges):** Individual road segments collapse, flood, or become blocked by debris. Traffic can still pass through surrounding districts if alternate detours exist.
2. **District-Wide Hazards (`hazard` nodes):** Entire neighborhoods become unsafe due to structural collapse, chemical leaks, or downed power lines. Every road touching a hazardous district becomes immediately unusable, often severing vital corridors and isolating hospitals or communication relays.

Because a single blocked intersection or road can trigger cascading isolation across the city, emergency planners cannot rely on static pre-disaster maps. Immediately after any shock, responders need reliable, automated answers to four urgent operational questions:

1. **Communication Coverage:** Which surviving districts can still receive emergency signals from operational communication stations, how many relay hops away are they, and which districts have lost all signal?
2. **Structural Bottlenecks:** Which surviving districts are single points of failure (articulation points) whose loss would split the city into disconnected islands—especially severing hospital or station access?
3. **Emergency Travel & Medical Triage:** What is the shortest safe route in kilometers between two districts avoiding all blocked roads and hazard zones, and which working hospital is closest?
4. **Backbone Connectivity & Rerouting:** What is the lowest-cost spanning network connecting the entire city under normal conditions, and if the city splits during a disaster, how can the surviving districts be reconnected around a working hospital?

### Who Faces This Problem?
| Stakeholder Group | Operational Challenge After a Disaster |
|---|---|
| **Emergency Medical Dispatchers & Ambulance Crews** | Must route ambulances to the nearest reachable working hospital without entering hazardous zones or dead-end blocked streets. |
| **Civil Defense & Municipal Crisis Teams** | Must identify fragile connector districts early so engineering teams can reinforce or monitor them before secondary failures split the city. |
| **Emergency Telecommunications Coordinators** | Must detect signal blind spots and decide where to deploy mobile communication relays for maximum impact. |
| **Infrastructure & Recovery Planners** | Must maintain an optimal backbone spanning tree over surviving roads when major corridors fail. |

### Why Is Solving This Problem Important?
In disaster response, **fragmented information costs lives**. Sending an ambulance along a road that looks short on paper but passes through a collapsed bridge or chemical hazard wastes critical minutes. Failing to notice that one bridge connects an entire quadrant to the city's only working hospital leaves thousands vulnerable to complete isolation. Building a deterministic, graph-driven C++ system turns raw failure reports into immediate, actionable routing, coverage, bottleneck, and recovery decisions.

---

## 3. Project Description & Features

The **City Disaster Response and Analysis System** is a decision-support tool (not a game) that models an urban area as an undirected, dual-weighted graph arranged on a structured grid. Users can load the pre-configured 12-district sample city (`data/default_city.txt`), construct a custom city of any size from `4` to `49` districts, or save and reload scenarios from plain-text files.

### 3.1 City Grid Model & Naming Convention
- **Grid Sizing:** Given `n` districts (`4 <= n <= 49`, constant `max_nodes = 49`), the grid automatically computes:
  - `cols = ceil(sqrt(n))`
  - `rows = (n + cols - 1) / cols` (accommodating partially filled final rows, e.g., `n = 10` yields `3` rows x `4` columns ending at `C1`).
- **Row-Major Labeling:** Rows are named with uppercase letters (`A, B, C, ...`) and columns with digits (`0, 1, 2, ...`), producing district names `A0, A1, ..., C3` mapped to array indices `0..n-1`.
- **District Flags (`Node`):** Every district tracks three independent flags:
  - `hospital` (`H`): medical center used by Dijkstra's nearest-hospital search and Prim's rerouting anchor.
  - `station` (`S`): communication relay used as a simultaneous source in multi-source BFS.
  - `hazard` (`X`): marks the district unsafe; all roads connected to it become unusable without deleting them from memory.
  - A district can act as both a hospital and a station (`H+S`, e.g., hospitals equipped with backup emergency radios).

### 3.2 Road Network, Dual Edge Weights & Usability Rule
- **Automatic Road Generation:** Users never enter edges manually. In row-major order, every node links to its **right** neighbor (`col + 1`) and **lower** neighbor (`row + 1`) if they exist (up to `max_roads = 120` edges; a full `7 x 7` grid has `84` roads).
- **Two Independent Edge Weights:**
  - `length` (`2–9` km): physical travel distance used by **Dijkstra's algorithm**.
  - `repairCost` (`10–50`, multiples of `5`): structural cost used by **Prim's MST**.
  - Keeping these separate models real-world infrastructure accurately: a short `2 km` bridge may be expensive to maintain/repair, while a longer `7 km` surface road may be inexpensive.
- **Strict Usability Rule (`roadUsable`):** A road `r` between `a` and `b` is usable **if and only if** `!r.blocked && !nodes[a].hazard && !nodes[b].hazard`. All disaster analyses operate strictly over usable roads and non-hazard nodes.

### 3.3 The Four Graph Algorithms & Why Each Is Required

| Algorithm | Module & Function | How It Works in This System | Why Another Algorithm Cannot Replace It |
|---|---|---|---|
| **Multi-Source BFS** | `analysis.cpp` (`communicationCheck`) | Enqueues all non-hazard stations at `0` hops in ascending index order (`queue<int>`). Expands level-by-level across usable roads to assign every reachable district its minimum relay hop count and nearest station (ties go to lower station index). Reports farthest covered nodes, `no signal` districts, and a recommended placement for a new station. | Radio relays introduce roughly constant delay per hop regardless of physical kilometers; Dijkstra would optimize distance instead of hop count and only starts from one source by default. |
| **Iterative Tarjan DFS** | `analysis.cpp` (`findCriticalNodes`, `getCutOffNodes`, `isSplit`) | Uses explicit `stack<int>` loops (zero recursion) to compute discovery times (`disc[]`) and low-link ancestors (`low[]`) across every usable component. Flags articulation points (`parent == -1 && childCount >= 2` or `low[u] >= disc[p]`), then flood-fills without each critical node to list exact cut-off districts and emit `Critical (hospital access)` / `Critical (station)` warnings. | Finding every articulation point via repeated BFS calls requires $O(V(V+E))$ work; Tarjan's DFS detects all weak points across every component in a single $O(V+E)$ pass. |
| **Dijkstra's Algorithm** | `routes.cpp` (`shortestRoute`, `nearestHospitals`) | Runs $O(V^2)$ shortest-path relaxation over usable roads weighted by `length` (km). `shortestRoute` reconstructs and reverses the optimal path (`reverse()`). `nearestHospitals` computes distances to all nodes, filters reachable non-hazard hospitals, and sorts them by `(distance, nodeIndex)` using `std::sort`. | BFS counts road segments rather than kilometers—a 2-road `15 km` path would wrongly beat a 3-road `9 km` path. Dijkstra guarantees minimum physical travel distance. |
| **Prim's MST** | `prim.cpp` (`primBaseline`, `primReroute`) | `primBaseline` builds the minimum-cost spanning tree over **all** roads from `A0` ignoring damage (breaking equal-cost ties by lower road index). `primReroute` rebuilds the cheapest spanning tree over **usable** roads only, anchored at the first working hospital (or the largest usable component if all hospitals are hazards), and flags unreachable surviving nodes. | Dijkstra optimizes point-to-point distance from one origin, not minimum total network cost across all districts. |

### 3.4 Default City Reference (`data/default_city.txt`)
The built-in scenario models a `3 x 4` grid (`12` districts `A0..C3`, `17` roads) with hospitals at `B1` and `C3` and stations at `A0` and `C3`:

| Idx | Road | Length (km) | Repair Cost | Idx | Road | Length (km) | Repair Cost |
|---|---|---|---|---|---|---|---|
| 0 | `A0 - A1` | 4 | 20 | 9 | `B1 - B2` | 7 | 25 |
| 1 | `A0 - B0` | 3 | 15 | 10 | `B1 - C1` | 3 | 15 |
| 2 | `A1 - A2` | 6 | 40 | 11 | `B2 - B3` | 4 | 20 |
| 3 | `A1 - B1` | 2 | 10 | 12 | `B2 - C2` | 4 | 20 |
| 4 | `A2 - A3` | 5 | 25 | 13 | `B3 - C3` | 7 | 20 |
| 5 | `A2 - B2` | 5 | 35 | 14 | `C0 - C1` | 5 | 25 |
| 6 | `A3 - B3` | 4 | 20 | 15 | `C1 - C2` | 2 | 10 |
| 7 | `B0 - B1` | 4 | 15 | 16 | `C2 - C3` | 6 | 45 |
| 8 | `B0 - C0` | 6 | 15 | | | | |

### 3.5 Interactive Capabilities & Edge-Case Protections
- **12-Option Main Menu:**
  - *Analysis:* `(1)` Node-to-node travel, `(2)` Nearest hospital, `(3)` Communication check, `(4)` Find critical nodes, `(5)` Cheapest network / Prim's analysis.
  - *Disaster Simulation:* `(6)` Block a node, `(7)` Block a road, `(8)` Clear a node, `(9)` Reopen a road.
  - *City Management:* `(10)` View map, `(11)` Save city, `(12)` Load city, `(0)` Exit.
- **Automatic Split Detection & Rerouting:** Blocking a node or road triggers `countParts()`; if `parts > 1`, the user is warned immediately and offered Prim's rerouting over surviving connections.
- **Built-In Edge-Case Safeguards:** Handles travel from/to hazards, same-node distance (`0`), isolated nodes, all-hospital or all-station loss, already-blocked/already-open toggles, non-neighbor road blocks, duplicate hospital/station input, out-of-range/non-numeric input (e.g., `12abc`), corrupt/missing save files (preserving current state), and `EOF` clean exit.

---

## 4. C++ Concepts Used

The entire application is implemented in standard **C++11** (`using namespace std;`) with **zero recursion** and clean modular separation across [src/common.h](file:///c:/Users/dell/Desktop/cp/src/common.h) and 8 `.cpp` files.

### 4.1 Explicit Concept-to-Code Mapping

| Concept | How It Is Utilized in Code | Exact Files & Symbols |
|---|---|---|
| **Structures (`struct`)** | Three composite structs represent the domain model cleanly with inline default member initializers:<br>• `Node` groups `string name`, `int row`, `int col`, `bool hospital`, `bool station`, `bool hazard`.<br>• `Road` groups endpoints `int a`, `int b`, `int length`, `int repairCost`, `bool blocked`.<br>• `City` aggregates `rows`, `cols`, `nodeCount`, `roadCount`, `Node nodes[max_nodes]`, `Road roads[max_roads]`, and `int roadAt[max_nodes][max_nodes]`. | [common.h](file:///c:/Users/dell/Desktop/cp/src/common.h) (`Node`, `Road`, `City`) |
| **1D & 2D Arrays** | • **1D Object Arrays:** `nodes[49]` and `roads[120]` store all vertices and edges.<br>• **2D Adjacency Matrix:** `roadAt[49][49]` maps any pair `(u, v)` to its road index in $O(1)$ time (`-1` if not adjacent).<br>• **Algorithm State Arrays:** `dist[]`, `prev[]`, `visited[]`, `nearestStation[]`, `hops[]`, `partOf[]`, `disc[]`, `low[]`, `parent[]`, `childCount[]`, `nextV[]`, `critical[]`, `cutOff[]`, `inTree[]`, `edges[]`, `reachable[]`, `order[]`. | [common.h](file:///c:/Users/dell/Desktop/cp/src/common.h), [city.cpp](file:///c:/Users/dell/Desktop/cp/src/city.cpp), [analysis.cpp](file:///c:/Users/dell/Desktop/cp/src/analysis.cpp), [routes.cpp](file:///c:/Users/dell/Desktop/cp/src/routes.cpp), [prim.cpp](file:///c:/Users/dell/Desktop/cp/src/prim.cpp) |
| **Pointers & References** | • **Array-to-Pointer Decay:** Algorithm arrays (`int path[]`, `int dist[]`, `bool critical[]`, `int partOf[]`, `int edges[]`, `bool reachable[]`) decay to pointers when passed across functions so algorithms write results directly into caller-owned buffers.<br>• **`const char*` Interop:** `filename.c_str()` passes C-string pointers to `ifstream`/`ofstream` file constructors.<br>• **C++ References (`&` / `const &`):** Large structs and scalar outputs use `const City& c` (read-only zero-copy access), `City& c` (in-place modification by `resetCity`, `buildGridCity`, `blockNode`, `loadCity`), and `int&` out-parameters (`pathLen`, `edgeCount`, `cutCount`, `outVal`, `outIdx`) to eliminate raw pointer dereferencing bugs. | [common.h](file:///c:/Users/dell/Desktop/cp/src/common.h), [fileio.cpp](file:///c:/Users/dell/Desktop/cp/src/fileio.cpp), [input.cpp](file:///c:/Users/dell/Desktop/cp/src/input.cpp), [ui.cpp](file:///c:/Users/dell/Desktop/cp/src/ui.cpp) |
| **Loops (`for`, `while`)** | **100% Iterative Design (No Recursion):**<br>• Nested `for` loops initialize matrices, scan $O(V^2)$ Dijkstra vertices, and select minimum-cost crossing edges in Prim's.<br>• `while (!q.empty())` drives multi-source BFS.<br>• `while (!st.empty())` drives iterative component flood-fills (`countParts`, `getCutOffNodes`) and iterative Tarjan articulation-point DFS (`findCriticalNodes`).<br>• `while (true)` drives validated input re-prompting and the main menu loop; `while (getline(in, line))` streams save files line-by-line. | [city.cpp](file:///c:/Users/dell/Desktop/cp/src/city.cpp), [analysis.cpp](file:///c:/Users/dell/Desktop/cp/src/analysis.cpp), [routes.cpp](file:///c:/Users/dell/Desktop/cp/src/routes.cpp), [prim.cpp](file:///c:/Users/dell/Desktop/cp/src/prim.cpp), [input.cpp](file:///c:/Users/dell/Desktop/cp/src/input.cpp), [fileio.cpp](file:///c:/Users/dell/Desktop/cp/src/fileio.cpp), [ui.cpp](file:///c:/Users/dell/Desktop/cp/src/ui.cpp) |
| **Conditionals (`if`/`else`)** | Enforce graph usability, reject invalid/duplicate user choices, detect split networks (`parts > 1`), handle empty/unreachable edge cases (`from == to`, no active stations, no working hospitals), and route menu choices `0–12`. | [city.cpp](file:///c:/Users/dell/Desktop/cp/src/city.cpp), [ui.cpp](file:///c:/Users/dell/Desktop/cp/src/ui.cpp), [fileio.cpp](file:///c:/Users/dell/Desktop/cp/src/fileio.cpp) |
| **Modular Functions** | Public interface declared in `common.h`; internal helpers encapsulated with `static` (`normalizeName`, `addGridRoad`, `dijkstraFrom`, `primStartNode`, `initGridMeta`, `nodeTag`, `handleReroutePrompt`, `optionTravel`, `optionNearestHospital`, `optionCommunication`, `optionCriticalNodes`). | All `.cpp` modules in [src/](file:///c:/Users/dell/Desktop/cp/src) |
| **File Handling & Streams** | `<fstream>` (`ifstream`, `ofstream`) and `<sstream>` (`istringstream`, `ostringstream`) provide atomic loading (`loadCity` validates into a temporary `City tmp` and commits `c = tmp` only if every line succeeds). | [fileio.cpp](file:///c:/Users/dell/Desktop/cp/src/fileio.cpp), [input.cpp](file:///c:/Users/dell/Desktop/cp/src/input.cpp) |
| **Standard Library Headers** | `<stack>` (`stack<int>`), `<queue>` (`queue<int>`), `<algorithm>` (`min`, `reverse`, `sort`), `<utility>` (`pair`, `make_pair`), `<cmath>` (`ceil`, `sqrt`), `<cctype>` (`isspace`, `toupper`), `<cstdlib>`/`<ctime>` (`srand`, `rand`, `time`), `<iomanip>` (`setw`, `left`, `right`). | [CODE_EXPLANATION.md](file:///c:/Users/dell/Desktop/cp/CODE_EXPLANATION.md) |

### 4.2 How `City` and Arrays Connect in Memory

```text
City c
 ├── rows = 3, cols = 4, nodeCount = 12, roadCount = 17
 ├── nodes[0..11] :  [0]="A0"(S)  [5]="B1"(H)  [9]="C1"  [11]="C3"(H+S)
 ├── roads[0..16] :  [0]=(A0-A1, 4km, cost 20) ... [16]=(C2-C3, 6km, cost 45)
 └── roadAt[u][v] :  roadAt[0][1] = 0,  roadAt[1][0] = 0,  roadAt[0][11] = -1
```

Passing `const City& c` lets every analysis function inspect `nodes[]`, `roads[]`, and `roadAt[][]` in $O(1)$ without copying the `City` struct, while passing result arrays (`int path[]`, `bool critical[]`, `int edges[]`) allows functions to return multi-element answers cleanly.

---

## 5. Expected Output & Mockups

### 5.1 End-to-End Program Flow Diagram

```text
                       +----------------------------+
                       |        PROGRAM START       |
                       |  srand(time(0)), resetCity |
                       +-------------+--------------+
                                     |
                                     v
                       +----------------------------+
                       |        STARTUP MENU        |
                       | 1. Load default city       |
                       | 2. Build a city manually   |
                       | 3. Load a saved city       |
                       | 0. Exit                    |
                       +-------------+--------------+
                                     | (valid city loaded/built)
                                     v
                       +----------------------------+
                       |  printMap()                |
                       |  printPrimAnalysis()       |
                       +-------------+--------------+
                                     |
                                     v
+------------------------------------------------------------------------+
|                         MAIN MENU LOOP (0 - 12)                        |
|                                                                        |
|  [1] Travel (Dijkstra)       --> Route + total km / hazard refusal     |
|  [2] Nearest Hospital        --> Sorted list of reachable hospitals    |
|  [3] Communication Check     --> Hop table + blind spots + suggestion  |
|  [4] Critical Nodes (DFS)    --> Articulation points + cut-off alerts  |
|  [5] Prim's Analysis         --> Neighbors + full baseline MST         |
|  [6] Block a Node            --> Flag hazard + loss alert              |
|  [7] Block a Road            --> Flag blocked road                     |
|          |                                                             |
|          +---> isSplit()? --(YES)--> Reroute Prompt (Prim's usable)    |
|                                                                        |
|  [8] Clear a Node            --> Restore district & incident roads     |
|  [9] Reopen a Road           --> Restore single road                   |
|  [10] View Map   [11] Save City   [12] Load City   [0] Exit            |
+------------------------------------------------------------------------+
```

### 5.2 Startup, Map Grid & Full Prim's Baseline (`data/default_city.txt`)

```text
City Disaster Response and Analysis System
 1. Load the default city
 2. Build a city manually
 3. Load a saved city
 0. Exit
Enter choice: 1

City Map
      0        1        2        3        
  A   [A0:S]   [A1]     [A2]     [A3]     
  B   [B0]     [B1:H]   [B2]     [B3]     
  C   [C0]     [C1]     [C2]     [C3:H+S] 

  H = hospital   S = communication station   X = hazard

Prim's Analysis
Connections from each node (length km / repair cost):

A0 is connected to: A1 (4 km / 20), B0 (3 km / 15)
A1 is connected to: A0 (4 km / 20), A2 (6 km / 40), B1 (2 km / 10)
A2 is connected to: A1 (6 km / 40), A3 (5 km / 25), B2 (5 km / 35)
A3 is connected to: A2 (5 km / 25), B3 (4 km / 20)
B0 is connected to: A0 (3 km / 15), B1 (4 km / 15), C0 (6 km / 15)
B1 is connected to: A1 (2 km / 10), B0 (4 km / 15), B2 (7 km / 25), C1 (3 km / 15)
B2 is connected to: A2 (5 km / 35), B1 (7 km / 25), B3 (4 km / 20), C2 (4 km / 20)
B3 is connected to: A3 (4 km / 20), B2 (4 km / 20), C3 (7 km / 20)
C0 is connected to: B0 (6 km / 15), C1 (5 km / 25)
C1 is connected to: B1 (3 km / 15), C0 (5 km / 25), C2 (2 km / 10)
C2 is connected to: B2 (4 km / 20), C1 (2 km / 10), C3 (6 km / 45)
C3 is connected to: B3 (7 km / 20), C2 (6 km / 45)

Cheapest network that connects the whole city (starting at A0):
  1. A0 - B0   cost 15
  2. B0 - B1   cost 15
  3. A1 - B1   cost 10
  4. B0 - C0   cost 15
  5. B1 - C1   cost 15
  6. C1 - C2   cost 10
  7. B2 - C2   cost 20
  8. B2 - B3   cost 20
  9. A3 - B3   cost 20
 10. B3 - C3   cost 20
 11. A2 - A3   cost 25
Total cost: 185 (11 of 17 roads)
```

### 5.3 Manual City Builder with Error Refusal

```text
Build a City
How many nodes? (4 to 49): 3
  Please enter a number from 4 to 49.
How many nodes? (4 to 49): 12abc
  Invalid input. Enter a whole number (4 to 49).
How many nodes? (4 to 49): 10
City layout: 3 rows x 4 columns (A0 to C1)

How many hospitals? (1 to 10): 11
  Please enter a number from 1 to 10.
How many hospitals? (1 to 10): 2
Hospital 1 location: b1
Hospital 2 location: B1
  Already a hospital. Choose another node.
Hospital 2 location: C2
  Node not found. Valid range: A0 to C1.
Hospital 2 location: c1

How many communication stations? (1 to 10): 2
Station 1 location: A0
Station 2 location: C1
  (C1 will be both a hospital and a station.)

City created: 10 nodes, 13 roads.
```

### 5.4 Main Menu & Live Disaster Analysis Outputs

**1. Dijkstra Travel, Nearest Hospitals & Multi-Source BFS Coverage:**
```text
Main Menu
Analysis:
  1. Node-to-node travel               (Dijkstra)
  2. Nearest hospital                  (Dijkstra)
  3. Communication check               (BFS)
  4. Find critical nodes               (DFS)
  5. Cheapest network, Prim's analysis (Prim's)
Disaster:
  6. Block a node
  7. Block a road
  8. Clear a node
  9. Reopen a road
City:
 10. View map
 11. Save city
 12. Load city
  0. Exit
Enter choice: 1
Start node: A0
End node: C3

Route: A0 -> A1 -> B1 -> C1 -> C2 -> C3
Distance: 17 km

Enter choice: 2
Start node: A0

Hospitals reachable (nearest first):
  B1    6 km    Route: A0 -> A1 -> B1
  C3   17 km    Route: A0 -> A1 -> B1 -> C1 -> C2 -> C3

Enter choice: 3

Stations: A0, C3

Node   Nearest station   Hops
A0     A0                0
A1     A0                1
A2     A0                2
A3     C3                2
B0     A0                1
B1     A0                2
B2     C3                2
B3     C3                1
C0     A0                2
C1     C3                2
C2     C3                1
C3     C3                0

Farthest covered nodes: 2 hops
Nodes with no signal: none
Suggestion: place a new station at A2 to reduce max hops.
```

**2. Blocking a Node (`C1`), Hazard Detour (`23 km`), Critical Nodes & Split Reroute:**
```text
Enter choice: 6
Enter node: C1
C1 is now a hazard. Its 3 road(s) are unusable.

Enter choice: 1
Start node: A0
End node: C3

Route: A0 -> A1 -> B1 -> B2 -> C2 -> C3
Distance: 23 km

Enter choice: 1
Start node: A0
End node: C1
C1 is a hazard. Cannot travel from or to it.

Enter choice: 4

Critical nodes (their loss would split the city):

B0 -> would cut off: C0

Enter choice: 7
Enter first node: B1
Enter second node: B2
Road B1 - B2 is now blocked.
... (after also blocking A2 - B2 and B2 - C2) ...
Enter choice: 7
Enter first node: B2
Enter second node: B3
Road B2 - B3 is now blocked.

Warning: Road B2 - B3 is blocked. The city has split into 2 parts.
  1. Reroute (rebuild the cheapest network from what is still usable)
  2. Continue without rerouting
Enter choice: 1

Rerouted Network
  1. A1 - B1   cost 10
  2. B0 - B1   cost 15
  3. A0 - B0   cost 15
  4. B0 - C0   cost 15
  5. B1 - C1   cost 15
  6. C1 - C2   cost 10
  7. A1 - A2   cost 40
  8. A2 - A3   cost 25
  9. A3 - B3   cost 20
 10. B3 - C3   cost 20
Rerouted network cost: 185
Not reachable (still exists): B2
```

**3. Isolated Node Signal Loss & Save/Reload Verification:**
```text
Enter choice: 3
...
B2     no signal         -
...
No signal: B2
Suggestion: place a new station at B2.

Enter choice: 11
Save filename: scenario1.txt
City saved.
```

---

## 6. Real-World Usefulness

This program applies discrete graph theory directly to practical civil-emergency challenges:

1. **Dynamic Ambulance Dispatching:** When floods or collapsed buildings close corridors, dispatchers cannot rely on static shortest routes. Dijkstra's algorithm instantly recomputes safe detours (`17 km` → `23 km` around `C1`) and refuses routes terminating inside hazardous districts.
2. **Hospital Accessibility & Surge Triage:** `nearestHospitals` ranks every surviving medical facility by actual travel distance, automatically excluding hospitals located inside hazard zones or cut-off sectors so ambulances never arrive at an unreachable facility.
3. **Emergency Telecom Relay Planning:** Multi-source BFS identifies exactly which communities have zero radio signal after infrastructure damage and recommends the first uncovered district (`No signal: B2` → `Suggestion: place a new station at B2`) for mobile tower deployment.
4. **Preventive Infrastructure Hardening:** Iterative Tarjan articulation-point analysis identifies fragile bridge districts *before* they fail—highlighting when losing one district would isolate a hospital (`Critical (hospital access)`) or communication hub (`Critical (station)`).
5. **Rapid Contingency Backbone Reconfiguration:** When major links fail and fracture the city, Prim's rerouting computes the cheapest surviving spanning backbone anchored at an active hospital (or largest intact zone) while explicitly flagging stranded districts for airlift or rescue priority.
6. **Reproducible Disaster Training & Scenario Auditing:** Human-readable save/load files allow instructors, dispatch trainees, and municipal planners to archive crisis snapshots, test alternate recovery steps, and verify network resilience deterministically.

### Practical Assumptions & Future Extensions
- **Assumptions:** Each communication relay adds roughly fixed delay per hop (justifying hop-based BFS over distance-based Dijkstra for signal coverage); districts follow a structured up-to-`7 x 7` grid (`4–49` nodes) with undirected symmetric roads.
- **Possible Extensions:** Directional/one-way evacuation lanes, dynamic traffic congestion weights on roads, and graphical visualization on top of the modular `src/` engine.

---

## 7. Team Members & Role Distribution

Work is partitioned cleanly across separate source files so every member owns distinct algorithms and modules without merge conflicts.

| Member Name | Registration No. | Difficulty / Role | Owned Files | Specific Task Responsibilities |
|---|---|---|---|---|
| **Faryal Khalid** | `09-131262-025` | **Hardest** — Path & Network Algorithms | `src/routes.cpp`<br>`src/prim.cpp`<br>`tests/test_faryal.cpp` | • Implement $O(V^2)$ Dijkstra shortest travel path (`shortestRoute`) avoiding hazards/blocked roads (`routes.cpp`).<br>• Implement sorted nearest-hospital search (`nearestHospitals`) using `pair<int, int>` and `std::sort` (`routes.cpp`).<br>• Implement Prim's baseline MST (`primBaseline`) from `A0` with lower-road-index tie-breaking (`prim.cpp`).<br>• Implement Prim's usable-network rerouting (`primReroute`) anchored at first working hospital or largest usable part (`prim.cpp`).<br>• Author unit & edge-case tests covering hazard refusal, isolated nodes, equal-cost ties, and hospital fallback (`test_faryal.cpp`). |
| **Manahil Nayab** | `09-131262-041` | **Second Hardest** — City Model & Graph Analysis | `src/common.h`<br>`src/city.cpp`<br>`src/analysis.cpp`<br>`tests/test_manahil.cpp` | • Define shared `Node`, `Road`, `City` structs, lowercase constants (`max_nodes`, `max_roads`, `inf`), and prototypes (`common.h`).<br>• Implement `resetCity`, case-insensitive `nameToIndex`, `roadUsable`, row-major `buildGridCity`, and node/road block & clear operations (`city.cpp`).<br>• Implement iterative `stack<int>` flood fill (`countParts`) and anchor helpers (`firstWorkingHospital`, `largestUsablePartStart`) (`city.cpp`).<br>• Implement multi-source BFS (`communicationCheck`) and iterative Tarjan articulation-point DFS (`findCriticalNodes`, `getCutOffNodes`, `isSplit`) (`analysis.cpp`).<br>• Author unit & edge-case tests covering grid sizing (`4–49`), BFS tie-breaks, split-city DFS, and all-blocked graphs (`test_manahil.cpp`). |
| **Suha Ali Khan** | `09-131262-087` | **Easiest** — Interface, File I/O, Testing & Documentation | `src/main.cpp`<br>`src/ui.cpp`<br>`src/input.cpp`<br>`src/fileio.cpp`<br>`data/default_city.txt`<br>`Makefile`, `.gitignore`, `README.md` | • Initialize repository structure, `Makefile`, `.gitignore`, and the 12-node/17-road `data/default_city.txt`.<br>• Implement validated input helpers (`readInt`, `readNode`, `readStringLine`) rejecting malformed input and handling `EOF` cleanly (`input.cpp`).<br>• Implement atomic file persistence (`saveCity`, `loadCity`) rejecting corrupt/out-of-range files without altering active state (`fileio.cpp`).<br>• Build grid display (`printMap`), manual city wizard (`buildCityManually`), Prim's screen (`printPrimAnalysis`), split reroute prompts, and the 12-option `runMainMenu` (`ui.cpp`, `main.cpp`).<br>• Perform end-to-end integration testing and maintain project documentation. |

### 6-Day Integration Plan

| Day | Faryal Khalid (`09-131262-025`) | Manahil Nayab (`09-131262-041`) | Suha Ali Khan (`09-131262-087`) |
|---|---|---|---|
| **Day 1** | Dijkstra `shortestRoute` + initial tests (`routes.cpp`, `test_faryal.cpp`) | Core structs & prototypes + city lookup/usability helpers (`common.h`, `city.cpp`) | Repo layout, `Makefile`, `.gitignore`, `README.md`, `main.cpp` stub |
| **Day 2** | Sorted `nearestHospitals` search (`routes.cpp`) | Grid builder with auto-roads & random weights (`city.cpp`) | Safe input helpers (`input.cpp`) & startup menu (`main.cpp`) |
| **Day 3** | Prim's baseline MST from `A0` (`prim.cpp`) | Block/clear node & road + iterative `countParts` (`city.cpp`) | Grid map display & manual city builder (`ui.cpp`, `main.cpp`) |
| **Day 4** | Prim's usable-network rerouting (`prim.cpp`) | Multi-source BFS `communicationCheck` (`analysis.cpp`) | Atomic `saveCity`/`loadCity` (`fileio.cpp`) & `default_city.txt` |
| **Day 5** | Fallback to largest usable component in `primReroute` (`prim.cpp`) | Iterative Tarjan `findCriticalNodes`, `getCutOffNodes`, `isSplit` (`analysis.cpp`) | Complete 12-option menu & split reroute prompts (`ui.cpp`, `main.cpp`) |
| **Day 6** |Final documentation (`README.md`) & end-to-end verification |
