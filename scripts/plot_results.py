import pandas as pd
import matplotlib.pyplot as plt
import os

CSV_FILE = "results/experiment_results.csv"

if not os.path.exists(CSV_FILE):
    print(f"Error: {CSV_FILE} not found. Run experiments first!")
    exit(1)

# Read the data
df = pd.read_csv(CSV_FILE)

# Set matplotlib style for a clean, modern aesthetic
plt.style.use('seaborn-v0_8-whitegrid' if 'seaborn-v0_8-whitegrid' in plt.style.available else 'default')

workloads = df['Workload'].unique()

for workload in workloads:
    workload_df = df[df['Workload'] == workload]
    
    # ------------------ Plot 1: Hit Rate Comparison (WB vs WT) ------------------
    fig, axes = plt.subplots(1, 2, figsize=(14, 6), sharey=True)
    fig.suptitle(f"Cache Hit Rate Comparison\nWorkload: {workload.upper()}", fontsize=16, fontweight='bold', y=0.98)
    
    policies = ["WB", "WT"]
    policy_names = {"WB": "Write-Back / Write-Allocate", "WT": "Write-Through / No-Write-Allocate"}
    
    for idx, policy in enumerate(policies):
        ax = axes[idx]
        subset = workload_df[workload_df['WritePolicy'] == policy]
        
        for assoc in sorted(subset['Associativity'].unique()):
            assoc_data = subset[subset['Associativity'] == assoc].sort_values(by="CacheSize")
            x_values = assoc_data['CacheSize'] / 1024
            y_values = assoc_data['HitRate']
            ax.plot(x_values, y_values, marker='o', linewidth=2, label=f"{assoc}-way Assoc")
            
        ax.set_title(policy_names[policy], fontsize=12, fontweight='semibold')
        ax.set_xlabel("Cache Size (KB)", fontsize=11)
        if idx == 0:
            ax.set_ylabel("Hit Rate (%)", fontsize=11)
        ax.set_ylim(0, 105)
        ax.grid(True, linestyle='--', alpha=0.5)
        ax.legend(title="Associativity", fontsize=9, loc="lower right")
        
    plt.tight_layout()
    hit_rate_filename = f"results/{workload}_hit_rate.png"
    plt.savefig(hit_rate_filename, dpi=300)
    print(f"Saved hit-rate comparison graph: {hit_rate_filename}")
    plt.close()
    
    # ------------------ Plot 2: Memory Stall Cycles Comparison (WB vs WT) ------------------
    fig, axes = plt.subplots(1, 2, figsize=(14, 6), sharey=False)
    fig.suptitle(f"Estimated Memory Stall Cycles Comparison\nWorkload: {workload.upper()}", fontsize=16, fontweight='bold', y=0.98)
    
    # Calculate max y-limit to share or scale appropriately
    max_stalls = workload_df['StallCycles'].max()
    
    for idx, policy in enumerate(policies):
        ax = axes[idx]
        subset = workload_df[workload_df['WritePolicy'] == policy]
        
        for assoc in sorted(subset['Associativity'].unique()):
            assoc_data = subset[subset['Associativity'] == assoc].sort_values(by="CacheSize")
            x_values = assoc_data['CacheSize'] / 1024
            y_values = assoc_data['StallCycles']
            ax.plot(x_values, y_values, marker='s', linewidth=2, label=f"{assoc}-way Assoc")
            
        ax.set_title(policy_names[policy], fontsize=12, fontweight='semibold')
        ax.set_xlabel("Cache Size (KB)", fontsize=11)
        if idx == 0:
            ax.set_ylabel("Stall Cycles (Millions)", fontsize=11)
        
        # Format y axis values for better readability (since stalls can be in millions)
        ax.get_yaxis().set_major_formatter(plt.FuncFormatter(lambda x, loc: "{:,}".format(int(x))))
        ax.grid(True, linestyle='--', alpha=0.5)
        ax.legend(title="Associativity", fontsize=9, loc="upper right")
        
    plt.tight_layout()
    stalls_filename = f"results/{workload}_stalls.png"
    plt.savefig(stalls_filename, dpi=300)
    print(f"Saved stall-cycle comparison graph: {stalls_filename}")
    plt.close()

print("\n✅ All comparative graphs generated successfully!")
