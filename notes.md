# Benchmarks

All numbers below are **Release** builds (`cmake --build build --config Release`) unless stated otherwise.

- Machine: laptop, NVIDIA GeForce RTX 4070 Laptop GPU, Windows 11
- Compiler: MSVC (Visual Studio 2026), single thread
- RNG has no fixed seed yet (bug #5), so every run differs slightly
- headless = `arena_bench`, time of one `SimulateRound` in ms
- visual = `arena_viz`, FPS while the window is idle between rounds (rendering only)
- the tables per unit count were measured **before** the attack range fix, see the comparison below

## 500 vs 500
| Round | headless (ms) | visual (FPS) |
|---|---|---|
| 1. | 0.0464 | ~6,000 |
| 2. | 0.1032 | ~6,000 |
| 3. | 0.1077 | ~6,000 |
| 4. | 0.0995 | ~6,000 |
| 5. | 0.0935 | ~6,000 |
| 6. | 0.0980 | ~6,000 |
| 7. | 0.0887 | ~6,000 |
| 8. | 0.0749 | ~6,000 |
| 9. | 0.0714 | ~6,000 |
| 10. | 0.0661 | ~6,000 |

## 10,000 vs 10,000
| Round | headless (ms) | visual - rectangle (FPS) |
|---|---|---|
| 1. | 0.3353 | ~1080 |
| 2. | 2.8632 | ~1080 |
| 3. | 3.0359 | ~1130 |
| 4. | 3.0573 | ~1250 |
| 5. | 2.8824 | ~1300 |
| 6. | 2.6242 | ~1400 |
| 7. | 2.0757 | ~1630 |
| 8. | 2.3315 | ~1800 |
| 9. | 2.0705 | ~1970 |
| 10. | 1.7870 | ~2250 |

## 100,000 vs 100,000
| Round | headless (ms) | visual - rectangle (FPS) |
|---|---|---|
| 1. | 1.866 | ~112 |
| 2. | 172.028 | ~112 |
| 3. | 187.450 | ~130 |
| 4. | 103.008 | ~145 |
| 5. | 171.201 | ~160 |
| 6. | 153.427 | ~175 |
| 7. | 142.426 | ~193 |
| 8. | 124.869 | ~220 |
| 9. | 109.082 | ~240 |
| 10. | 95.836 | ~270 |

## 1,000,000 vs 1,000,000
| Round | headless (ms) | visual - rectangle (FPS) |
|---|---|---|
| 1. | 18.0182 | ~11 |
| 2. | 24,270.7 | ~12 |
| 3. | 25,382.5 | ~13 |
| 4. | 24,326.9 | ~15 |
| 5. | 21,990.7 | ~17 |
| 6. | 19,866.3 | ~18 |
| 7. | 18,143.9 | ~21 |
| 8. | 16,096.3 | ~22 |
| 9. | 14,001.9 | ~25 |
| 10. | 12,104.6 | ~30 |

## Attack range fix: 3x3 cells vs cells by attack range
Median of 3 runs, headless, old and new code measured right after each other.

| Units per team | heaviest round before (ms) | heaviest round after (ms) | round 10 before (ms) | round 10 after (ms) |
|---|---|---|---|---|
| 500 | 0.160 | 0.147 | 0.075 | 0.089 |
| 10,000 | 4.334 | 7.627 | 1.858 | 2.710 |
| 100,000 | 215.888 | 514.691 | 106.787 | 159.673 |

The 500 runs are too short and noisy to compare.

## Findings
- **Debug vs Release (headless, heaviest round):** 500 → 0.62 vs 0.11 ms (~6×), 10k → 11.6 vs 3.1 ms (~4×), 1M → 74.4 s vs 25.4 s (~3×).
- **Rendering was the bottleneck at 10k (Debug):** `DrawFPS` inside the per-unit loop → ~16 FPS; moved out → ~36 FPS (circles); circles → pixels/rectangles → 60 FPS.
- **1M:** a round takes ~25 s, the window freezes during it. Every grid cell holds thousands of units, so the fixed 50-unit cell size is the bottleneck (see README).

## Template
| Round | headless (ms) | visual (FPS) |
|---|---|---|
| 1. | XXX | XXX |
