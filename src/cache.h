#ifndef CACHE_H
#define CACHE_H

#include "set.h"
#include <vector>
#include <string>
#include <iostream>

class Cache {
private:
    int cacheSize;
    int blockSize;
    int associativity;
    int numSets;
    std::string replacementPolicy;
    std::string writePolicy;
    
    std::vector<CacheSet> sets;
    
    // Statistics
    long hits;
    long misses;
    long reads;
    long writes;
    long readHits;
    long writeHits;
    long readMisses;
    long writeMisses;
    long dirtyEvictions;

    // Helper functions for bitwise math
    int calculateNumSets() const;
    unsigned long extractTag(unsigned long address) const;
    unsigned long extractIndex(unsigned long address) const;

public:
    Cache(int size, int block, int assoc, std::string policy, std::string writePolicy);
    void access(unsigned long address, char type);
    void printStats() const;
};

#endif
