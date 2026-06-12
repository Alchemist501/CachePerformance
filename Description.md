This project is basically a **mini computer-architecture lab** that you build yourself. Instead of writing an app and measuring whether it is “fast,” you build a tool that models how memory accesses move through a cache, then you run different workloads and explain why performance changes when cache size, associativity, block size, and replacement policy change. [cseweb.ucsd](https://cseweb.ucsd.edu/classes/sp97/cse141/Lab2/lab2.html)

## What the project is
A **Configurable Cache Performance Simulator and Workload Analyzer** is a program, usually written in C++, that takes a stream of memory accesses as input and simulates how a cache would behave for those accesses. Typical cache-simulator assignments and research-style exercises vary cache size, associativity, block size, and policies, then report metrics such as read misses, write misses, dirty evictions, hit rate, miss rate, and estimated stall cycles. [cse.iitkgp.ac](https://cse.iitkgp.ac.in/~soumya/fts/attempt2/p1/sim.pdf)

In simple terms, the simulator answers questions like:
- If a program keeps touching nearby memory, does a larger block size help?
- If many addresses compete for the same set, does higher associativity reduce conflict misses?
- If the cache is too small, how badly does the miss rate rise?
- Which workload is cache-friendly and which one is not? [sciencedirect](https://www.sciencedirect.com/topics/computer-science/cache-miss-rate)

## Why this matters
Modern CPUs are much faster than main memory, so cache behavior often decides whether a program feels efficient or slow. Cache performance is commonly described using hit rate, miss rate, hit time, and miss penalty, and architecture courses use these exact measurements to reason about overall system performance. [cseweb.ucsd](https://cseweb.ucsd.edu/classes/sp97/cse141/Lab2/lab2.html)

That is why this project is so relevant for a System Performance role: it trains you to think in terms of **workloads, bottlenecks, abstractions, and trade-offs**, which is exactly the style of reasoning Arm describes. [careers.arm](https://careers.arm.com/job/cambridge/graduate-engineer/33099/95128344880)

## Core concepts
Here are the main ideas you need to understand.

- **Cache size**: how much data the cache can store, usually in bytes or KB. A larger cache can hold more working data and may reduce capacity misses. [cseweb.ucsd](https://cseweb.ucsd.edu/classes/sp97/cse141/Lab2/lab2.html)
- **Block size / cache line size**: how much contiguous data is brought in on one miss. Larger blocks can help if the program accesses nearby memory, but they can also waste space. [cseweb.ucsd](https://cseweb.ucsd.edu/classes/sp97/cse141/Lab2/lab2.html)
- **Associativity**: how many places a memory block can go within a cache set. If associativity is 1, the cache is direct-mapped; if it is very high, it behaves more like fully associative. [cseweb.ucsd](https://cseweb.ucsd.edu/classes/sp97/cse141/Lab2/lab2.html)
- **Replacement policy**: which cache line gets evicted when a new block must enter. LRU, or least recently used, is one common policy used in teaching simulators. [github](https://github.com/Amirhossein-Rajabpour/Cache-Simulator)
- **Write policy**: whether writes go immediately to memory or are delayed. A typical project version uses write-back and write-allocate. [cseweb.ucsd](https://cseweb.ucsd.edu/classes/sp97/cse141/Lab2/lab2.html)

These are not just textbook words. They are the knobs your simulator exposes so you can ask, “What happens to performance if I change this part of the memory hierarchy?” [cse.iitkgp.ac](https://cse.iitkgp.ac.in/~soumya/fts/attempt2/p1/sim.pdf)

## How the simulator works
At a high level, your program reads memory references one by one from a **trace**. A trace is just a sequence like: read address A, write address B, read address C, and so on. Cache-simulation labs commonly use these traces as the core input because you do not need a full CPU simulator; you only need enough information to decide whether each access would be a hit or miss. [cseweb.ucsd](https://cseweb.ucsd.edu/classes/fa07/cse240a/project1.html)

For each memory address, the simulator:
1. Splits the address into tag, index, and block offset.
2. Finds the cache set using the index.
3. Checks whether the tag is already in that set.
4. Counts a **hit** if found, or a **miss** if not.
5. On a miss, inserts the block and possibly evicts an older one using the replacement policy.
6. Updates metadata such as LRU counters and dirty bits. [pages.cs.wisc](https://pages.cs.wisc.edu/~kzhao32/projects/ece366lab4cacheSimulator.pdf)

So your code is not “running the real hardware.” It is modeling the behavior that hardware would likely show for the same memory-access stream. [studocu](https://www.studocu.com/en-us/document/the-george-washington-university/computer-architectures-computer-system-architecture/p3-project-3-assignment-instructions/41669726)

## Input and output
### Input
Your simulator should accept:
- Cache size.
- Block size.
- Associativity.
- Replacement policy, such as LRU or FIFO.
- Write policy, such as write-back/write-allocate.
- A workload trace file. [cse.iitkgp.ac](https://cse.iitkgp.ac.in/~soumya/fts/attempt2/p1/sim.pdf)

A trace line often looks like:
- `R 0x7ff23a10`
- `W 0x0040ab20`

Here `R` means read and `W` means write. [cseweb.ucsd](https://cseweb.ucsd.edu/classes/sp97/cse141/Lab2/lab2.html)

### Output
For each run, you generate metrics such as:
- Total reads and writes.
- Read misses and write misses.
- Hit rate and miss rate.
- Dirty evictions or write-backs.
- Estimated memory stall cycles.
- Maybe MPKI, misses per thousand instructions, if you extend the model. [stackoverflow](https://stackoverflow.com/questions/33814619/what-is-concidered-a-good-cache-hit-miss-ratio)

This is the heart of the analyzer part: not just simulating, but producing results you can compare across many configurations. [cseweb.ucsd](https://cseweb.ucsd.edu/classes/sp97/cse141/Lab2/lab2.html)

## What experiments you run
The real value of the project is the **experiments**. You do not just build the simulator; you use it to study behavior. Cache-simulation coursework typically asks students to run multiple workloads against multiple cache configurations and report how the numbers change. [cseweb.ucsd](https://cseweb.ucsd.edu/classes/fa07/cse240a/project1.html)

You could run experiments like these:

- Fix block size and vary cache size: 8KB, 16KB, 32KB, 64KB.
- Fix cache size and vary associativity: direct-mapped, 2-way, 4-way, 8-way.
- Fix everything else and vary block size: 16B, 32B, 64B.
- Compare LRU vs FIFO.
- Compare sequential access, random access, matrix multiplication, sorting, and strided access patterns. [cse.iitkgp.ac](https://cse.iitkgp.ac.in/~soumya/fts/attempt2/p1/sim.pdf)

Then you explain what happened:
- Sequential scans often benefit from locality and may get fewer misses with suitable block sizes. [cseweb.ucsd](https://cseweb.ucsd.edu/classes/sp97/cse141/Lab2/lab2.html)
- Random access often defeats spatial locality and keeps miss rates high. [sciencedirect](https://www.sciencedirect.com/topics/computer-science/cache-miss-rate)
- Low associativity can create conflict misses when multiple hot addresses map to the same set. [cseweb.ucsd](https://cseweb.ucsd.edu/classes/sp97/cse141/Lab2/lab2.html)
- Very large blocks can sometimes hurt because fewer total lines fit in the same cache. [cseweb.ucsd](https://cseweb.ucsd.edu/classes/sp97/cse141/Lab2/lab2.html)

## Workloads to include
You do not need SPEC benchmarks to make this impressive. You can create meaningful workloads yourself:
- Array traversal.
- Matrix multiplication.
- Sorting, such as quicksort vs mergesort.
- Linked-list traversal.
- Strided access, like every 8th or 16th element.
- Random pointer chasing. [minds.wisconsin](https://minds.wisconsin.edu/bitstream/handle/1793/9634/file_1.pdf?sequence=1&isAllowed=y)

These workloads are useful because each stresses the cache differently. For example, matrix multiplication can show how loop ordering changes locality, while pointer chasing can show how hard-to-predict access patterns hurt cache behavior. [people.csail.mit](https://people.csail.mit.edu/nickolai/papers/pesterev-dprof.pdf)

## Architecture of your project
A clean structure could look like this:

- `src/cache.cpp`, `cache.h` — core cache model.
- `src/set.cpp`, `set.h` — set logic and replacement handling.
- `src/trace_parser.cpp` — reads trace files.
- `src/main.cpp` — CLI entry point.
- `scripts/run_experiments.py` — Python automation for many runs.
- `scripts/plot_results.py` — generate graphs.
- `traces/` — workload traces.
- `results/` — CSVs and charts.
- `README.md` — explanation, commands, findings.

This separation makes the project look like real engineering rather than a single messy file. The simulator itself demonstrates C++ skills, while Python shows automation and experiment analysis, which Arm also values. [careers.arm](https://careers.arm.com/job/cambridge/graduate-engineer/33099/95128344880)

## Important metrics
A good project report should explain these clearly.

- **Hit rate**: fraction of memory accesses served by cache. [sciencedirect](https://www.sciencedirect.com/topics/computer-science/cache-miss-rate)
- **Miss rate**: fraction that miss and must go to lower memory. [sciencedirect](https://www.sciencedirect.com/topics/computer-science/cache-miss-rate)
- **Read miss / write miss**: split misses by access type. [cseweb.ucsd](https://cseweb.ucsd.edu/classes/sp97/cse141/Lab2/lab2.html)
- **Dirty eviction**: when a modified line must be written back on eviction. [cseweb.ucsd](https://cseweb.ucsd.edu/classes/sp97/cse141/Lab2/lab2.html)
- **Miss penalty**: extra cycles paid when a miss occurs. [sciencedirect](https://www.sciencedirect.com/topics/computer-science/cache-miss-rate)
- **Memory stall cycles**: a simple way to estimate how much execution time was lost due to misses. Some course labs explicitly compute this using miss counts and a penalty formula. [cseweb.ucsd](https://cseweb.ucsd.edu/classes/sp97/cse141/Lab2/lab2.html)

This matters because interviewers often care less about “I built a simulator” and more about whether you can interpret what those numbers mean. [cseweb.ucsd](https://cseweb.ucsd.edu/classes/sp97/cse141/Lab2/lab2.html)

## Good extensions
If you want to make the project stand out, add one or two of these:
- Multi-level cache, like L1 and L2.
- Branch predictor simulation.
- Prefetching experiment.
- Victim cache.
- Visualization dashboard for miss-rate curves.
- Compare loop transformations such as matrix transpose or blocked matrix multiplication. [studocu](https://www.studocu.com/en-us/document/the-george-washington-university/computer-architectures-computer-system-architecture/p3-project-3-assignment-instructions/41669726)

But even the basic version is strong if it is implemented cleanly and explained well. [cseweb.ucsd](https://cseweb.ucsd.edu/classes/sp97/cse141/Lab2/lab2.html)

## What you can say in interview
A strong explanation would be:

“I built a configurable cache simulator in C++ that models how different workloads behave under varying cache sizes, associativity, line sizes, and policies. I automated experiments with Python to compare miss rate, dirty evictions, and estimated stall cycles across synthetic and algorithmic workloads, then used the results to explain locality, conflict misses, and memory-performance trade-offs.” [sciencedirect](https://www.sciencedirect.com/topics/computer-science/cache-miss-rate)

That sentence sounds exactly like a systems-performance story because it shows:
- modelling,
- experimentation,
- metrics,
- analysis,
- and hardware-software reasoning. [careers.arm](https://careers.arm.com/job/cambridge/graduate-engineer/33099/95128344880)

## Why it is strong for Arm
Arm’s role talks about analyzing how Arm-based systems run applications, abstracting the stack in a modelling apparatus, and iterating on results to improve performance and efficiency. A cache simulator does the same kind of thinking on a smaller scale: you create an abstraction of a critical part of the system, feed workloads into it, measure outcomes, and explain design trade-offs. [careers.arm](https://careers.arm.com/job/cambridge/graduate-engineer/33099/95128344880)

So this project is not just “another student project.” If you build and present it well, it becomes direct evidence that you can think like a performance engineer. [talents.studysmarter.co](https://talents.studysmarter.co.uk/companies/arm/senior-system-performance-analysis-engineer-848363/)

If you want, I can next explain:
- the **exact modules** you need to code,
- the **math behind tag/index/offset**,
- or a **7-day implementation plan**.