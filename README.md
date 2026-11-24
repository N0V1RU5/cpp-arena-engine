# C++ Arena Engine

A headless auto-battler simulation in C++17 that runs 10,000 vs 10,000 units on a single thread.
It started as an object-oriented sandbox and was rewritten in a data-oriented style
(Struct of Arrays + systems) with spatial partitioning to see how much memory layout matters.

![C++17](https://img.shields.io/badge/C%2B%2B-17-00599C?logo=cplusplus&logoColor=white)
![Single file](https://img.shields.io/badge/build-single%20file-informational)

## Highlights

- **Data-oriented core** – units are indices into contiguous arrays (`hps`, `states`, `teamIds`, `xs`, `ys`, `baseStats`) held in a `Registry`.
- **Systems, not objects** – `BattleSystem`, `MovementSystem` and `CleanupDeadUnits` each iterate only over the data they need.
- **Uniform grid** – a 1000 × 1000 arena split into 20 × 20 cells (50 units each); a unit only looks for targets in its own cell and the 8 neighbouring ones instead of scanning every entity (O(N²) → roughly O(N)).
- **Swap & pop removal** – dead units are removed in O(1) by swapping with the last element, keeping arrays dense for the next frame.
- **Data-driven units** – HP, speed, damage, crit chance, dodge chance and attack range are loaded from `units.csv`.
- **Finite state machine** – `IDLE → ATTACK → VICTORY / DEAD`; units that won their fight wander and look for new targets.
- **Per-frame profiling** with `std::chrono`, RNG with `std::mt19937`.

## Performance

Single thread, 20,000 units, 10 rounds. Measured with MinGW-w64 g++ 15.2 on Windows.

| Build | Heaviest round | Round 10 |
|---|---|---|
| `g++ -std=c++17` (no optimisation) | ~10 ms | ~5 ms |
| `g++ -std=c++17 -O2` | ~3 ms | ~1.5 ms |

Round 1 only switches units from `IDLE` to `ATTACK`; the combat cost starts in round 2 and drops
as dead units are removed and the arrays shrink. Each unit attacks at most once per round.

<details>
<summary>Sample output (-O2)</summary>

```text
--- ROUND 1 ---
Round 1 was 0.2312 ms.
--- ROUND 2 ---
Round 2 was 2.9493 ms.
--- ROUND 3 ---
Round 3 was 2.9914 ms.
...
--- ROUND 10 ---
Round 10 was 1.4289 ms.
TEAM TWO WON!!! 4785 : 3576
```
</details>

**Stress test – 1,000,000 vs 1,000,000 units** (earlier version, unoptimised build). With the
spawn count raised in `main()`, the engine allocated all 2 million entities and finished the
simulation. The first full combat round took ~137 s and dropped to ~0.75 s by round 10. At that
density every grid cell holds thousands of units, so the fixed 50-unit cell size becomes the
bottleneck – the next step would be a cell size that scales with unit density.

## How it evolved

1. **OOP (Array of Structs).** Each unit was an `ArenaUnit` object with HP, state and a pointer to its base stats. Fine for small fights, but at 20,000 units the brute-force O(N²) target search and scattered memory access made each frame far too slow.
2. **Data-oriented refactor (Struct of Arrays).** Unit data moved into parallel arrays inside a `Registry`, and per-unit `Update()` methods were replaced by systems that loop over those arrays.
3. **Spatial partitioning.** A uniform grid limits target search to nearby cells, which removed most of the distance checks.

## Build & run

Requires a C++17 compiler. Run it from the repository folder so it can find `units.csv`.

```bash
g++ -std=c++17 -O2 -o arena auto_battler_core.cpp
./arena
```

MSVC: `cl /std:c++17 /O2 /EHsc auto_battler_core.cpp`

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
auto_battler_core.cpp   engine: registry, grid, systems, main loop and benchmark
units.csv               unit definitions
```

## Next steps

- Visualise the simulation (raylib) to watch the fight in real time.
- Multithread the battle system (per-cell jobs).
- Configurable unit counts and team compositions from the command line.

## Notes

I used AI as a sounding board for architecture ideas; the implementation, debugging and
benchmarking are my own.
