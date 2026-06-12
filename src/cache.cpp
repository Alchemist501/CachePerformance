#include "cache.h"
#include <iostream>

// Helper to calculate exact integer base-2 logarithm
int exactLog2(int value) {
    int log = 0;
    while (value >>= 1) ++log;
    return log;
}


Cache::Cache(int size, int block, int assoc, std::string policy, std::string wPolicy)
    : cacheSize(size), blockSize(block), associativity(assoc), numSets(0),
      replacementPolicy(policy), writePolicy(wPolicy),
      hits(0), misses(0), reads(0), writes(0),
      readHits(0), writeHits(0), readMisses(0), writeMisses(0), dirtyEvictions(0) {
    
    numSets = calculateNumSets();
    
    // Initialize the sets
    for (int i = 0; i < numSets; ++i) {
        sets.push_back(CacheSet(associativity));
    }
}

int Cache::calculateNumSets() const {
    // Total blocks = Cache Size / Block Size
    // Num Sets = Total blocks / Associativity
    return cacheSize / (blockSize * associativity);
}

unsigned long Cache::extractIndex(unsigned long address) const {
    // 1. Calculate how many bits are used for the offset and index
    int offsetBits = exactLog2(blockSize);
    int indexBits = exactLog2(numSets);
    
    // 2. Shift the address right to drop the block offset bits
    unsigned long shiftedAddress = address >> offsetBits;
    
    // 3. Create a mask of 1s for the index (e.g., if indexBits=3, mask=0b111)
    unsigned long mask = (1UL << indexBits) - 1;
    
    // 4. Bitwise AND to extract just the index
    return shiftedAddress & mask;
}

unsigned long Cache::extractTag(unsigned long address) const {
    // 1. Calculate bits
    int offsetBits = exactLog2(blockSize);
    int indexBits = exactLog2(numSets);
    
    // 2. Shift away BOTH the offset and the index to leave only the Tag
    return address >> (offsetBits + indexBits);
}

void Cache::access(unsigned long address, char type) {
    if (type == 'R') reads++;
    else if (type == 'W') writes++;
    
    unsigned long index = extractIndex(address);
    unsigned long tag = extractTag(address);
    
    AccessResult result = sets[index].access(tag, type, replacementPolicy, writePolicy);
    
    if (result.isHit) {
        hits++;
        if (type == 'R') readHits++;
        else if (type == 'W') writeHits++;
    } else {
        misses++;
        if (type == 'R') readMisses++;
        else if (type == 'W') writeMisses++;
    }
    
    if (result.dirtyEviction) {
        dirtyEvictions++;
    }
}

void Cache::printStats() const {
    // Stall Cycle Penalty Model
    // Cache Miss Penalty: 100 cycles
    // Dirty Eviction Penalty: 100 cycles
    // Write-Through write-stall: 100 cycles per write in WT mode
    long stallCycles = 0;
    if (writePolicy == "WT") {
        // In Write-Through, every write has a memory penalty, plus read misses
        stallCycles = (readMisses * 100) + (writes * 100);
    } else {
        // In Write-Back, miss penalty applies to all misses (read and write allocations)
        // plus dirty evictions require writing back to memory
        stallCycles = (misses * 100) + (dirtyEvictions * 100);
    }

    std::cout << "--- Cache Simulation Results ---\n";
    std::cout << "Total Accesses: " << reads + writes << "\n";
    std::cout << "Reads: " << reads << "\n";
    std::cout << "  Read Hits: " << readHits << "\n";
    std::cout << "  Read Misses: " << readMisses << "\n";
    std::cout << "Writes: " << writes << "\n";
    std::cout << "  Write Hits: " << writeHits << "\n";
    std::cout << "  Write Misses: " << writeMisses << "\n";
    std::cout << "Total Hits: " << hits << "\n";
    std::cout << "Total Misses: " << misses << "\n";
    std::cout << "Dirty Evictions: " << dirtyEvictions << "\n";
    
    double hitRate = 0.0;
    double missRate = 0.0;
    if (reads + writes > 0) {
        hitRate = (double)hits / (reads + writes) * 100.0;
        missRate = (double)misses / (reads + writes) * 100.0;
    }
    std::cout << "Hit Rate: " << hitRate << "%\n";
    std::cout << "Miss Rate: " << missRate << "%\n";
    std::cout << "Estimated Memory Stall Cycles: " << stallCycles << "\n";
}
