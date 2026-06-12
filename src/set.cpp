#include "set.h"

CacheSet::CacheSet(int assoc) : associativity(assoc), currentTime(0) {
    lines.resize(associativity);
}

AccessResult CacheSet::access(unsigned long tag, char type, std::string policy, std::string writePolicy) {
    currentTime++;
    
    // Check for hit
    for (int i = 0; i < associativity; ++i) {
        if (lines[i].valid && lines[i].tag == tag) {
            // Hit! Update LRU time (only if policy is LRU)
            if (policy == "LRU") {
                lines[i].lastAccessTime = currentTime;
            }
            if (type == 'W') {
                if (writePolicy == "WB") {
                    lines[i].dirty = true;
                } else {
                    lines[i].dirty = false; // Write-Through remains clean
                }
            }
            return {true, false};
        }
    }
    
    // Miss!
    // Write-Through / No-Write-Allocate on write miss:
    if (writePolicy == "WT" && type == 'W') {
        return {false, false}; // No allocation in cache
    }
    
    // Find a victim line to replace (Read miss, or Write miss in Write-Back)
    int victimIndex = findVictim(policy);
    bool isDirtyEviction = lines[victimIndex].valid && lines[victimIndex].dirty;
    
    // Replace the victim
    lines[victimIndex].valid = true;
    lines[victimIndex].tag = tag;
    lines[victimIndex].lastAccessTime = currentTime;
    lines[victimIndex].loadTime = currentTime; // Track when it was loaded for FIFO
    lines[victimIndex].dirty = (type == 'W' && writePolicy == "WB");
    
    return {false, isDirtyEviction};
}

int CacheSet::findVictim(std::string policy) const {
    // First, look for an invalid line (empty spot)
    for (int i = 0; i < associativity; ++i) {
        if (!lines[i].valid) {
            return i;
        }
    }
    
    // If cache is full, use the Replacement Policy
    int victimIndex = 0;
    
    if (policy == "FIFO") {
        long minTime = lines[0].loadTime;
        for (int i = 1; i < associativity; ++i) {
            if (lines[i].loadTime < minTime) {
                minTime = lines[i].loadTime;
                victimIndex = i;
            }
        }
    } else { 
        // Default to LRU
        long minTime = lines[0].lastAccessTime;
        for (int i = 1; i < associativity; ++i) {
            if (lines[i].lastAccessTime < minTime) {
                minTime = lines[i].lastAccessTime;
                victimIndex = i;
            }
        }
    }
    
    return victimIndex;
}

