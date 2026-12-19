# C++ Arena Engine

An auto-battler simulation in C++17 that runs 10,000 vs 10,000 units on a single thread, with a
headless benchmark and a real-time 2D visualizer built on [raylib](https://www.raylib.com/).
It started as an object-oriented sandbox and was rewritten in a data-oriented style
(Struct of Arrays + systems) with spatial partitioning to see how much memory layout matters.

![C++17](https://img.shields.io/badge/C%2B%2B-17-00599C?logo=cplusplus&logoColor=white)
![CMake](https://img.shields.io/badge/build-CMake-064F8C?logo=cmake&logoColor=white)
![raylib](https://img.shields.io/badge/raylib-6.0-black)

![10,000 archers (blue) vs 10,000 goblins (red) in arena_viz](docs/arena.gif)

*10,000 archers (blue) vs 10,000 goblins (red), 0.5 s per round.*

## Highlights

- **Data-oriented core** – units are indices into contiguous arrays (`hps`, `states`, `teamIds`, `xs`, `ys`, `typeIds`) held in a `Registry`.
- **Systems, not objects** – `BattleSystem`, `MovementSystem` and `CleanupDeadUnits` each iterate only over the data they need.
- **Uniform grid** – a 1000 × 1000 arena split into 20 × 20 cells (50 units each); a unit only looks for targets in its own cell and the neighbouring ones its attack range can reach (3 × 3 cells for range 50, 5 × 5 for range 100) instead of scanning every entity (O(N²) → roughly O(N)). It searches its own cell first, then ring by ring outwards, and stops at the first target.
- **Swap & pop removal** – dead units are removed in O(1) by swapping with the last element, keeping arrays dense for the next frame.
- **Engine as a library** – the simulation lives in `arena_core`, which knows nothing about rendering. Two executables link it: a headless benchmark and a raylib visualizer.
- **Fixed timestep** – the visualizer runs simulation rounds at a fixed rate with an accumulator, independent of the frame rate, and clamps the frame time to avoid the "spiral of death".
- **Interpolation** – previous positions are stored in the `Registry` (and swapped together on cleanup), so units glide smoothly between rounds instead of jumping.
- **Data-driven units** – HP, speed, damage, crit chance, dodge chance and attack range are loaded from `units.csv`.
- **Finite state machine** – `IDLE → ATTACK → VICTORY / DEAD`; units that won their fight wander and look for new targets.

## Performance

Single thread, Release build, MSVC (Visual Studio 2026) on a laptop, Windows 11.
Time of one simulation round (`arena_bench`, 10 rounds):

| Units | Heaviest round | Round 10 |
|---|---|---|
| 500 vs 500 | ~0.2 ms | ~0.09 ms |
| 10,000 vs 10,000 | ~2.2 ms | ~1.2 ms |
| 100,000 vs 100,000 | ~35 ms | ~11 ms |
| 1,000,000 vs 1,000,000 | ~2.6 s | ~0.6 s |

Round 1 only switches units from `IDLE` to `ATTACK`; the combat cost starts in round 2 and drops
as dead units are removed and the arrays shrink. Each unit attacks at most once per round.

What the measurements showed:

- **Debug vs Release** – the same code runs 3–6× faster with optimisations (10k: 11.6 ms → 3.1 ms per round, before the attack range fix). All numbers above are Release.
- **Rendering, not simulation, was the first bottleneck** – at 20k units the visualizer ran at ~16 FPS (Debug). Drawing the FPS counter once per frame instead of once per unit gave ~36 FPS, and replacing circles with small rectangles gave a steady 60 FPS. Uncapped, the Release build draws 20k units at ~1,000+ FPS.
- **Correct range costs time** – the search used to check only 3 × 3 cells, so archers (range 100) missed some targets they could reach. Checking every cell in range made the heaviest round ~1.8× slower at 10k and ~2.4× slower at 100k.
- **Search order matters** – cells used to be searched row by row from the top left corner, so units kept checking crowded cells they could not even reach. Starting from the own cell and going outwards ring by ring made the heaviest round ~4× faster at 10k and ~16× faster at 100k (569 ms → 35 ms).
- **Grid density** – at 2 million units every grid cell holds thousands of units and the heaviest round still takes ~2.6 s. That is ~74× more than at 200k units for 10× more units, so the fixed 50-unit cell size becomes the bottleneck. The next step would be a cell size that scales with unit density.

The search order also changed how the fight looks. Both screenshots are 100,000 vs 100,000 with a similar number of survivors:

| Before: row by row | After: rings from the own cell |
|---|---|
| ![Survivors form triangles in the top left of every cell](docs/before.png) | ![Survivors are spread evenly](docs/after.png) |
| Everyone attacked towards the top left first, so survivors formed triangles in every grid cell. | Survivors are spread evenly. |

The window is smaller and the UI has its own bar in the second one, because I changed that in the meantime.

Full tables are in [notes.md](notes.md).

## Build & run

Requires CMake 3.11+ and a C++17 compiler (tested with MSVC). raylib is downloaded
and built automatically by CMake on the first configure, so the first build takes a while.

```bash
cmake -B build
cmake --build build --config Release
```

Run from the repository folder so the programs can find `units.csv`:

```bash
# Visual Studio generator (multi-config)
./build/Release/arena_bench
./build/Release/arena_viz

# Single-config generators (MinGW Makefiles, Ninja)
./build/arena_bench
./build/arena_viz
```

Use the Release build for any measurements; the Debug build is for development and debugging.

### Visualizer controls

The visualizer starts paused.

| Key | Action |
|---|---|
| `P` | Pause / resume |
| `Space` | Step one round (while paused) |
| `A` / `D` | Slower / faster rounds (0.25–2 s per round) |
| `Esc` | Quit |

## Unit data

```csv
Name,Healthpoints,Speed,Damage,CritChance,DodgeChance,AttackRange
Archer,80,40,16,30,20,100
Goblin,100,65,10,10,50,50
Orc,300,25,40,40,0,60
```

Team one spawns the first unit type, team two the second. Chances are percentages; a critical hit deals double damage.

## Project structure

```text
arena.h          engine data and API: UnitData, State, Registry, Grid, systems
arena.cpp        engine implementation: systems, CSV loading, spawning, SimulateRound
bench.cpp        arena_bench – headless benchmark, prints the time of each round
test.cpp         arena_test – checks that an archer finds a target two cells away
main.cpp         arena_viz – raylib window, fixed-timestep loop, interpolation, UI
units.csv        unit definitions
notes.md         benchmark tables
CMakeLists.txt   build: arena_core library + the executables, fetches raylib
```

## How it evolved

1. **OOP (Array of Structs).** Each unit was an `ArenaUnit` object with HP, state and a pointer to its base stats. Fine for small fights, but at 20,000 units the brute-force O(N²) target search and scattered memory access made each frame far too slow.
2. **Data-oriented refactor (Struct of Arrays).** Unit data moved into parallel arrays inside a `Registry`, and per-unit `Update()` methods were replaced by systems that loop over those arrays.
3. **Spatial partitioning.** A uniform grid limits target search to nearby cells, which removed most of the distance checks.
4. **Engine library + visualizer.** The single source file was split into an engine library and two front ends, built with CMake. The raylib visualizer separates simulation (fixed rounds) from rendering (every frame) and interpolates positions between rounds.

## Known issues

- Units with a lower index attack first in a round, which gives one side a small advantage.
- The RNG has no fixed seed, so runs (and benchmarks) are not exactly repeatable.
- With very large unit counts a single round takes longer than a frame, so the window freezes while it runs.

## Next steps

- Fix the known issues above.
- Multithread the battle system (per-cell jobs), and run the simulation off the render thread.
- Configurable unit counts and team compositions from the command line.

## Notes

I used AI as a sounding board for architecture ideas; the implementation, debugging and
benchmarking are my own.
