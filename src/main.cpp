#include <iostream>
#include <fstream>
#include <string>
#include "cache.h"

int main(int argc, char* argv[]) {
    // Default configurations
    int cacheSize = 32768; // 32KB
    int blockSize = 64;    // 64 Bytes
    int associativity = 4; // 4-way set associative
    std::string policy = "LRU";
    std::string writePolicy = "WB"; // WB (Write-Back) or WT (Write-Through)
    std::string traceFile = "";

    // Advanced argument parsing
    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];
        if (arg == "--size" && i + 1 < argc) cacheSize = std::stoi(argv[++i]);
        else if (arg == "--block" && i + 1 < argc) blockSize = std::stoi(argv[++i]);
        else if (arg == "--assoc" && i + 1 < argc) associativity = std::stoi(argv[++i]);
        else if (arg == "--policy" && i + 1 < argc) policy = argv[++i];
        else if (arg == "--write-policy" && i + 1 < argc) writePolicy = argv[++i];
        else if (arg == "--trace" && i + 1 < argc) traceFile = argv[++i];
        else {
            std::cerr << "Unknown argument: " << arg << "\n";
            return 1;
        }
    }

    if (traceFile.empty()) {
        std::cerr << "Usage: ./sim --trace <trace_file> [--size <bytes>] [--block <bytes>] [--assoc <ways>] [--policy <LRU|FIFO>] [--write-policy <WB|WT>]\n";
        return 1;
    }

    // Input Validation
    auto isPowerOfTwo = [](int x) {
        return x > 0 && (x & (x - 1)) == 0;
    };

    if (cacheSize <= 0 || !isPowerOfTwo(cacheSize)) {
        std::cerr << "Error: Cache size (" << cacheSize << ") must be a positive power of 2.\n";
        return 1;
    }

    if (blockSize <= 0 || !isPowerOfTwo(blockSize)) {
        std::cerr << "Error: Block size (" << blockSize << ") must be a positive power of 2.\n";
        return 1;
    }

    if (associativity <= 0 || !isPowerOfTwo(associativity)) {
        std::cerr << "Error: Associativity (" << associativity << ") must be a positive power of 2.\n";
        return 1;
    }

    if (cacheSize < (blockSize * associativity)) {
        std::cerr << "Error: Cache size (" << cacheSize << "B) must be at least block size * associativity (" 
                  << blockSize << "B * " << associativity << " = " << blockSize * associativity << "B).\n";
        return 1;
    }

    if (policy != "LRU" && policy != "FIFO") {
        std::cerr << "Error: Replacement policy must be either 'LRU' or 'FIFO' (got '" << policy << "').\n";
        return 1;
    }

    if (writePolicy != "WB" && writePolicy != "WT") {
        std::cerr << "Error: Write policy must be either 'WB' (Write-Back) or 'WT' (Write-Through) (got '" << writePolicy << "').\n";
        return 1;
    }

    std::cout << "--- Initializing Simulator ---\n";
    std::cout << "Size: " << cacheSize << "B, Block: " << blockSize << "B, Assoc: " << associativity 
              << "-way, Policy: " << policy << ", Write-Policy: " << writePolicy << "\n";
    std::cout << "Loading trace: " << traceFile << "\n";

    // Initialize Cache
    Cache cache(cacheSize, blockSize, associativity, policy, writePolicy);

    // Read Trace File
    std::ifstream file(traceFile);
    if (!file.is_open()) {
        std::cerr << "Error opening trace file: " << traceFile << "\n";
        return 1;
    }

    char type;
    std::string addrStr;
    
    // Robust parsing loop: skips bad lines and handles different whitespace
    while (file >> type >> addrStr) {
        try {
            // Convert hex string (e.g. 0x1A2B, 1a2b) to unsigned long safely
            unsigned long address = std::stoul(addrStr, nullptr, 16);
            if (type == 'R' || type == 'W') {
                cache.access(address, type);
            }
        } catch (...) {
            std::cerr << "Warning: Failed to parse address " << addrStr << "\n";
        }
    }

    file.close();

    // Output Results
    cache.printStats();

    return 0;
}
