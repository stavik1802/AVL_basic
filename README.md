## Olympics DS 

An implementation of an Olympics management system for Data Structures. It models countries, contestants, and teams using custom `AVLTree` and linked list structures, and exposes an `Olympics` API for operations such as adding/removing entities, uniting teams, updating strengths, and querying medals/strengths/austerity.

### Project Layout
- `Olympicsa1.h/.cpp`: Public API and implementation of the `Olympics` system.
- `Team.h/.cpp`: Team data structure and logic (group balancing, max strength, austerity, uniting teams).
- `Contestant.h`, `Country.h`: Entity models.
- `AVLTree.h`, `Node.h`: Generic AVL tree and list primitives used throughout.
- `IDandStrInTeam.h`: Bridges contestant IDs and strengths inside a team.

### Requirements
- C++17-compatible compiler (GCC, Clang, or MSVC).
- Header `wet1util.h` must be available on the include path (provided by the course skeleton). It defines types like `StatusType`, `output_t<T>`, and `Sport`.

### Build
From the project root:

- Windows (PowerShell, MinGW or similar GCC toolchain):
```bash
g++ -std=c++17 -O2 -Wall -Wextra -pedantic -o olympics.exe maina1.cpp Olympicsa1.cpp Team.cpp
```

- Linux/macOS:
```bash
g++ -std=c++17 -O2 -Wall -Wextra -pedantic -o olympics maina1.cpp Olympicsa1.cpp Team.cpp
```

- Include path (only if `wet1util.h` is not in the project root):
```bash
g++ -std=c++17 -I path/to/course/includes -O2 -Wall -Wextra -pedantic -o olympics maina1.cpp Olympicsa1.cpp Team.cpp
```

### Build with CMake
This repo includes a minimal `maina1.cpp` (or your own main) and `CMakeLists.txt` to build a runnable binary for sanity checks.

```bash
mkdir build && cd build
cmake -DCOURSE_INCLUDE_DIR=path/to/course/includes ..
cmake --build . --config Release
```
The executable `olympics` (or `olympics.exe` on Windows) will be generated. If your main file is named differently, update `CMakeLists.txt` to point to it (replace `main.cpp` with `maina1.cpp`).

### Usage (API)
The `Olympics` class in `Olympicsa1.h` exposes the public operations. Example:
```cpp
#include "Olympicsa1.h"

int main() {
    Olympics ol;
    // Add a country with id=1 and 3 medals
    ol.add_country(1, 3);
    // Create a team (id=10) for country 1 in some sport (e.g., Sport::BASKETBALL)
    ol.add_team(10, 1, Sport::BASKETBALL);
    // Add contestant 100 in same country/sport with strength 50
    ol.add_contestant(100, 1, Sport::BASKETBALL, 50);
    // Add contestant to team
    ol.add_contestant_to_team(10, 100);
    // Query
    int s = ol.get_team_strength(10).ans();
    int m = ol.get_medals(1).ans();
    (void)s; (void)m;
    return 0;
}
```

Key operations (non-exhaustive):
- `add_country`, `remove_country`
- `add_team`, `remove_team`, `unite_teams`, `get_team_strength`, `play_match`, `austerity_measures`
- `add_contestant`, `remove_contestant`, `add_contestant_to_team`, `remove_contestant_from_team`, `update_contestant_strength`, `get_strength`

Return values follow the exercise skeleton (`StatusType`, `output_t<T>`). Inputs are validated per spec (e.g., positive IDs, sport compatibility, team capacity rules as defined in the implementation).

### Notes on Implementation
- Trees: Generic `AVLTree<Key, Value>` with rotations, search by key or value, min/max/second/third order accessors, and inorder utilities.
- Teams maintain three balanced groups by contestant IDs, tracking per-group AVL trees for IDs and strengths to compute max team strength and austerity efficiently.
- Linked relations: Countries, teams, and contestants are connected via a lightweight intrusive `LinkedList` to keep cross-structure updates O(1).

### Testing
Compile this library with your course-provided tester or add your own `main` as shown above. Ensure the `Sport` enum and `StatusType`/`output_t` definitions in `wet1util.h` match the tester’s expectations.



