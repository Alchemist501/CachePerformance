#ifndef SET_H
#define SET_H

#include <vector>
#include <string>

struct CacheLine {
    bool valid;
    bool dirty;
    unsigned long tag;
    long lastAccessTime; // Used for LRU (Least Recently Used)
    long loadTime;       // Used for FIFO (First In, First Out)
    
    CacheLine() : valid(false), dirty(false), tag(0), lastAccessTime(0), loadTime(0) {}
};

struct AccessResult {
    bool isHit;
    bool dirtyEviction;
};

class CacheSet {
private:
    int associativity;
    std::vector<CacheLine> lines;
    long currentTime; // Used for LRU tracking

public:
    CacheSet(int assoc);
    
    // Returns AccessResult with hit/eviction info
    AccessResult access(unsigned long tag, char type, std::string policy, std::string writePolicy);
    
private:
    int findVictim(std::string policy) const;
};

#endif
