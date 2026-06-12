import random
import os

os.makedirs("traces", exist_ok=True)

def generate_sequential(filename, count=10000, start_addr=0x1000, stride=4):
    """Simulates scanning through a large array of data sequentially."""
    with open(filename, 'w') as f:
        addr = start_addr
        for _ in range(count):
            f.write(f"R {hex(addr)}\n")
            addr += stride

def generate_random(filename, count=10000, max_addr=0x100000):
    """Simulates random pointer chasing, worst-case for caches."""
    with open(filename, 'w') as f:
        for _ in range(count):
            # Random addresses aligned to 4 bytes
            addr = random.randint(0, max_addr // 4) * 4
            type_ = "W" if random.random() < 0.2 else "R" # 20% writes
            f.write(f"{type_} {hex(addr)}\n")

def generate_matrix_mult(filename, size=64):
    """Simulates memory access patterns of an O(N^3) Matrix Multiplication."""
    with open(filename, 'w') as f:
        # Base addresses for matrices A, B, and C
        A_base = 0x10000
        B_base = 0x20000
        C_base = 0x30000
        
        for i in range(size):
            for j in range(size):
                # Read C[i][j] (optional, usually zeroed but let's read it)
                f.write(f"R {hex(C_base + (i*size + j)*4)}\n")
                
                for k in range(size):
                    # Read A[i][k]
                    f.write(f"R {hex(A_base + (i*size + k)*4)}\n")
                    # Read B[k][j] (Terrible spatial locality)
                    f.write(f"R {hex(B_base + (k*size + j)*4)}\n")
                    
                # Write back to C[i][j]
                f.write(f"W {hex(C_base + (i*size + j)*4)}\n")

if __name__ == "__main__":
    print("Generating standard workload traces...")
    generate_sequential("traces/sequential.txt", count=10000)
    generate_random("traces/random.txt", count=10000)
    generate_matrix_mult("traces/matrix_mult.txt", size=64)
    print("Done! Traces saved to 'traces/' folder.")
