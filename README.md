# 🖥️ Configurable CPU Cache Performance Simulator

A highly configurable, bitwise-exact CPU Cache Simulator written in C++11 with Python automation. This project simulates how memory accesses propagate through a processor's cache hierarchy, allowing you to analyze the performance bottlenecks of different workloads by tuning cache parameters.

Built with a focus on systems architecture simulation, hardware-software trade-offs, and micro-architectural analysis.

[![C++11](https://img.shields.io/badge/Language-C%2B%2B11-blue.svg)](https://en.cppreference.com/w/cpp/compiler_support/11)
[![CMake](https://img.shields.io/badge/Build-CMake-green.svg)](https://cmake.org/)
[![Python](https://img.shields.io/badge/Automation-Python--3-orange.svg)](https://www.python.org/)
[![Matplotlib](https://img.shields.io/badge/Plotting-Matplotlib-yellow.svg)](https://matplotlib.org/)

```
+-------------------------------------------------------------+
| 64-bit Memory Address Reference                             |
| +-------------------------+--------------------+----------+ |
| |          Tag            |       Index        |  Offset  | |
| +-------------------------+--------------------+----------+ |
+-------------------------------------------------------------+
                                     |
                                     v
                        +-------------------------+
                        |  Set Lookup (Index)     |
                        +------------+------------+
                                     |
                                     v
                        +-------------------------+
                        | Tag Match & Valid Check |
                        +------------+------------+
                                    / \
                              Hit  /   \  Miss
                                  /     \
                                 v       v
                            [Success]  [Evict & Load (LRU/FIFO)]
```

### 📊 Comparative Analysis Visualizations

This section showcases the generated charts comparing cache hit rates and estimated memory stalls under Write-Back/Write-Allocate (WB) and Write-Through/No-Write-Allocate (WT) policies.

#### 1. Sequential Workload
| Cache Hit Rate Curve | Estimated Memory Stall Cycles |
| :---: | :---: |
| ![Sequential Hit Rate](./results/sequential_hit_rate.png) | ![Sequential Memory Stalls](./results/sequential_stalls.png) |
| *Constant 93.75% hit rate for both WB and WT due to strict 64B block spatial locality (1 cache miss every 16 accesses).* | *Stalls remain flat across all cache sizes, showing that increasing cache size or associativity does not improve sequential scanning once block size is fixed.* |

#### 2. Random Workload (Pointer Chasing)
| Cache Hit Rate Curve | Estimated Memory Stall Cycles |
| :---: | :---: |
| ![Random Hit Rate](./results/random_hit_rate.png) | ![Random Memory Stalls](./results/random_stalls.png) |
| *Bounded under 5.65%. Increasing cache size has almost no effect because random jumps defeat both temporal and spatial reuse.* | *Counter-intuitively, Write-Through (WT) out-performs Write-Back (WB) by ~16% because WT/NWA avoids cache thrashing and dirty writebacks.* |

#### 3. Matrix Multiplication Workload
| Cache Hit Rate Curve | Estimated Memory Stall Cycles |
| :---: | :---: |
| ![Matrix Mult Hit Rate](./results/matrix_mult_hit_rate.png) | ![Matrix Mult Memory Stalls](./results/matrix_mult_stalls.png) |
| *Shows a sharp performance knee at 16KB, where the matrices fit in cache, jumping to over 99% hit rate.* | *Once the working set fits, Write-Back stalls drop to almost zero, whereas Write-Through stalls remain high due to memory write penalty on every update.* |

---

## Overview

This simulator provides a "Virtual Hardware Lab" to model CPU memory caches. It processes streams of memory operations (Read/Write) with 64-bit hex addresses to model hit/miss transitions, eviction policies, and cache-controller logic. 

It reports performance statistics including cache hits/misses split by access type, dirty evictions, and estimated memory stall cycles.

---

## Motivation

Modern CPUs are orders of magnitude faster than main memory (the "Memory Wall"). Program efficiency is heavily bottlenecked by CPU Cache utilization. 

This project explores the internal mechanics of memory hierarchies, demonstrating how cache size, block size, associativity, and write policies directly impact execution stalls under different workload behaviors.

---

## Features

- **Flexible Hardware Sizing:** Configure Cache Size, Block Size, and Associativity on the fly.
- **Exact Bitwise Math:** Integer-log2 tag/index address extraction preventing floating-point precision loss.
- **Eviction/Replacement Policies:**
  - **LRU (Least Recently Used):** Timestamps lines on accesses and evicts the coldest block.
  - **FIFO (First In, First Out):** Tracks strict block load times.
- **Dual Write Policies:**
  - **Write-Back / Write-Allocate (`WB`):** Modifies cache lines, deferring main memory updates until a dirty block is evicted (dirty evictions).
  - **Write-Through / No-Write-Allocate (`WT`):** Writes directly to main memory, keeping cache blocks clean and avoiding cache allocation on write misses.
- **Experimentation Suite:** Automation script running 40+ simulation sweeps with Matplotlib graph rendering.

---

## Address Translation Logic

Memory addresses are split into Tag, Index, and Block Offset. The bitwise widths are calculated as:

$$\text{Offset Bits} = \log_2(\text{Block Size})$$

$$\text{Num Sets} = \frac{\text{Cache Size}}{\text{Block Size} \times \text{Associativity}}$$

$$\text{Index Bits} = \log_2(\text{Num Sets})$$

$$\text{Tag Bits} = 64 - (\text{Index Bits} + \text{Offset Bits})$$

### Algorithmic Complexity

| Operation | Complexity | Rationale |
| :--- | :--- | :--- |
| **Address Decode** | $O(1)$ | Bitwise shifting and mask logic using exact integer logarithms. |
| **Set Indexing** | $O(1)$ | Direct vector offset lookup using the extracted index. |
| **Tag Matching** | $O(A)$ | Sequential search across the $A$-way associative cache lines inside a single set. |
| **LRU Update** | $O(1)$ | Simple cycle counter increment for the matched cache line. |
| **Eviction Lookup** | $O(A)$ | Finding the minimum timestamp/loadTime across the $A$-way lines. |

---

## Internal Data Structures

To avoid slow searches and memory overhead, cache structures mimic hardware layout:

| Structure | Purpose | Why |
| :--- | :--- | :--- |
| `struct CacheLine` | Stores line tags, valid/dirty bits, and access history. | Packs hardware state contiguously. |
| `class CacheSet` | Encapsulates a list of lines representing one cache set. | Isolates replacement logic boundaries. |
| `std::vector<CacheSet>` | Represents the entire cache structure. | Contiguous memory allocation. |
| `std::stoul` | Parses addresses from text trace. | Handles base-16 memory references. |

---

## Design Decisions

### Why custom integer `exactLog2` instead of `<cmath>`'s `log2`?
Floating-point functions can introduce precision loss on large 64-bit integer addresses due to rounding. The integer bit-shifting `exactLog2` is deterministic and faster on CPU registers.

### Why separate `CacheSet` classes?
Encapsulating lines in set objects restricts search scopes to the selected associativity level, modeling hardware sets and avoiding global cache directory scans.

### Why Write-Allocate in Write-Back?
Write-Back relies on cache modifications keeping blocks local. Allocating on a write miss ensures subsequent writes to the same block hit the cache, minimizing memory traffic. Write-Through benefits from No-Write-Allocate because it writes straight to memory anyway.

---

## Workload Profiles

Three synthetic workloads are modeled to stress different aspects of the cache structure:
1. **Sequential Workload (`sequential.txt`):** Scans array data contiguously. Demonstrates spatial locality benefits (large blocks load adjacent items for free).
2. **Random Workload (`random.txt`):** Random pointer chasing. Represents worst-case cache behavior with minimal locality.
3. **Matrix Multiplication Workload (`matrix_mult.txt`):** Models memory accesses of $O(N^3)$ matrix multiplication, presenting significant conflict miss profiles.

---

## Experimental Findings

Running the simulator sweeps across the workloads yields key architectural insights:

### 1. Sequential Workload
* **Hit Rate:** Solid **`93.75%`** across all cache sizes.
* **Why:** With a block size of 64 bytes and stride of 4 bytes (size of integer), the first access misses, fetching 16 elements. The next 15 accesses hit. Thus, hit rate is always $15/16 = 93.75\%$.

### 2. Random Workload
* **Hit Rate:** Extremely low, hovering between **`0.3%`** and **`5.6%`** even at 64KB cache sizes.
* **Locality Defeat:** The hit-rate curves stay flat near 0% because random pointer chasing has zero temporal or spatial locality. Loading a cache line (spatial locality) or retaining it in the cache (temporal locality) does not help. The processor constantly misses, making performance memory-latency bound.
* **Write Policy Trade-off (Counter-Intuitive Stalls):** Write-Through / No-Write-Allocate (`WT`) yields **lower stalls** than Write-Back / Write-Allocate (`WB`) (~950K vs ~1.1M).
  * Under **WB/WA**, a write miss allocates a block in the cache (fetching it from main memory), which is rarely accessed again in random workloads. Upon eviction, it also incurs an additional **Dirty Eviction (Write-back)** penalty.
  * Under **WT/NWA**, write misses bypass cache allocation entirely, eliminating write-allocate cache thrashing and dirty writeback penalties, leading to lower overall stall counts.

### 3. Matrix Multiplication Workload
* **Working Set Knee:** Jump in hit rate from **`~48%`** (at 8KB) to **`~97%`** (at 16KB), reaching **`99.86%`** at 32KB/64KB. This highlights when the active matrix working set fits fully in cache.
* **Write Policy Cost:** For a 32KB cache:
  * **Write-Back (WB) Stalls:** **`89,600`** cycles.
  * **Write-Through (WT) Stalls:** **`486,400`** cycles.
  * *Insight:* Once the working set fits, Write-Back is $5.4\times$ more efficient because it handles writes in cache, whereas Write-Through stalls on every single write access to memory.

---

## Build Instructions

### Prerequisites
- CMake 3.10 or higher
- C++11 compatible compiler (MSVC, GCC, or Clang)
- Python 3.x (with `pandas` and `matplotlib` installed for plotting)

### Compilation
Configure and compile using CMake:

```bash
# Configure the build directory
cmake -G "Visual Studio 18 2026" -A x64 -B build -S .

# Compile target executable in Release mode
cmake --build build --config Release
```

---

## Execution Guide

### 1. Generate traces
```bash
python scripts/generate_traces.py
```

### 2. Run simulation sweeps
```bash
python scripts/run_experiments.py
```

### 3. Generate analysis plots
```bash
python scripts/plot_results.py
```
Generated CSVs and graphical curves will be saved to the [results](./results) folder.

---

## Future Work

* **Multi-Level Caches:** Support L2/L3 directories with inclusive/exclusive eviction profiles.
* **Prefetching Engine:** Implement hardware stream and stride prefetchers to anticipate misses.
* **Write Buffers:** Model write-through queue buffers to reduce write-stall penalties.
* **Victim Cache:** Implement a small fully-associative cache to reduce conflict misses.

---

## Tech Stack

* **C++11** (Core simulation)
* **CMake** (Build system)
* **Python 3** (Automation scripts)
* **Pandas & Matplotlib** (Data processing and plotting)

---

## Repository Structure

```
Cache/
├── src/
│   ├── main.cpp         (CLI entry point and input validation)
│   ├── cache.h          (Cache class definitions)
│   ├── cache.cpp        (Address decoding and stats accumulation)
│   ├── set.h            (CacheSet & CacheLine declarations)
│   └── set.cpp          (Eviction algorithms and policy controls)
├── scripts/
│   ├── generate_traces.py  (Synthesizes test trace files)
│   ├── run_experiments.py  (Runs multi-variable simulation sweeps)
│   └── plot_results.py     (Visualizes hit rate & stall curves)
├── traces/              (Access trace data files)
├── results/             (CSV results and analysis plots)
├── CMakeLists.txt       (CMake configuration file)
└── README.md            (Documentation)
```
