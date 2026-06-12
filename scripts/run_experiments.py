import subprocess
import os
import csv

SIM_PATH = "./sim"
OUTPUT_CSV = "results/experiment_results.csv"

# The three standard workloads we generated in Day 5
TRACES = [
    "traces/sequential.txt",
    "traces/random.txt",
    "traces/matrix_mult.txt"
]

os.makedirs("results", exist_ok=True)


cache_sizes = [4096, 8192, 16384, 32768, 65536] # 4KB to 64KB
associativities = [1, 2, 4, 8] # Direct mapped to 8-way
write_policies = ["WB", "WT"] # Write-Back and Write-Through

print("Starting comprehensive cache experiments...")

# Check if simulator exists
if os.name == 'nt' and not os.path.exists(SIM_PATH) and os.path.exists("sim.exe"):
    SIM_PATH = "sim.exe"

if not os.path.exists(SIM_PATH):
    print(f"⚠️ ERROR: Could not find simulator executable '{SIM_PATH}'.")
    print("Please compile the C++ code first using 'g++ src/*.cpp -o sim.exe'")
    exit(1)

with open(OUTPUT_CSV, mode='w', newline='') as csvfile:
    writer = csv.writer(csvfile)
    writer.writerow(["Workload", "CacheSize", "Associativity", "WritePolicy", "HitRate", "MissRate", "StallCycles"])
    
    for trace in TRACES:
        if not os.path.exists(trace):
            print(f"Skipping {trace} (Not found)")
            continue
            
        print(f"\n--- Testing Workload: {os.path.basename(trace)} ---")
        
        for size in cache_sizes:
            for assoc in associativities:
                for policy in write_policies:
                    cmd = [SIM_PATH, "--size", str(size), "--assoc", str(assoc), "--write-policy", policy, "--trace", trace]
                    
                    try:
                        result = subprocess.run(cmd, capture_output=True, text=True)
                        
                        hit_rate = 0.0
                        miss_rate = 0.0
                        stall_cycles = 0
                        
                        for line in result.stdout.split('\n'):
                            if "Hit Rate:" in line:
                                val = line.split(":")[-1].replace('%', '').strip()
                                hit_rate = float(val)
                            elif "Miss Rate:" in line:
                                val = line.split(":")[-1].replace('%', '').strip()
                                miss_rate = float(val)
                            elif "Estimated Memory Stall Cycles:" in line:
                                val = line.split(":")[-1].strip()
                                stall_cycles = int(val)
                        
                        print(f"  Size: {size:5}B | Assoc: {assoc:2} | Policy: {policy} | Hit Rate: {hit_rate:5.2f}% | Stall: {stall_cycles}")
                        writer.writerow([os.path.basename(trace).replace(".txt", ""), size, assoc, policy, hit_rate, miss_rate, stall_cycles])
                    except Exception as e:
                        print(f"Error running simulator: {e}")

print(f"\n✅ Experiments complete! Results saved to {OUTPUT_CSV}")
