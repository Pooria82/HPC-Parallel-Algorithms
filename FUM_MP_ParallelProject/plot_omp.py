import matplotlib.pyplot as plt
import re
import sys

def main():
    threads = []
    times = []
    speedups = []
    
    with open("results_input.txt", "r", encoding="utf-16") as f:
        for line in f:
            if "Thread num:" in line:
                # Format: Thread num: 1	Time: 4.686 s	Speedup: 1x
                m = re.search(r'Thread num:\s*(\d+).*?Time:\s*([\d\.]+).*?Speedup:\s*([\d\.]+)', line)
                if m:
                    threads.append(int(m.group(1)))
                    times.append(float(m.group(2)))
                    speedups.append(float(m.group(3)))

    if not threads:
        print("No data found!")
        sys.exit(1)

    # Plot Execution Time
    plt.figure(figsize=(10, 6))
    plt.plot(threads, times, marker='o', linestyle='-', color='b', linewidth=2, markersize=8)
    plt.title('Execution Time vs Number of Threads (Gaussian Blur - OpenMP)', fontsize=14, pad=15)
    plt.xlabel('Number of Threads', fontsize=12)
    plt.ylabel('Execution Time (seconds)', fontsize=12)
    plt.xticks(threads)
    plt.grid(True, linestyle='--', alpha=0.7)
    plt.tight_layout()
    plt.savefig('execution_time.png', dpi=300)
    plt.close()

    # Plot Speed Up
    plt.figure(figsize=(10, 6))
    plt.plot(threads, speedups, marker='s', linestyle='-', color='r', linewidth=2, markersize=8)
    
    # Add ideal speedup line
    plt.plot(threads, threads, linestyle='--', color='g', label='Ideal Speedup', alpha=0.7)
    
    plt.title('Speedup vs Number of Threads (Gaussian Blur - OpenMP)', fontsize=14, pad=15)
    plt.xlabel('Number of Threads', fontsize=12)
    plt.ylabel('Speedup', fontsize=12)
    plt.xticks(threads)
    plt.legend()
    plt.grid(True, linestyle='--', alpha=0.7)
    plt.tight_layout()
    plt.savefig('speedup.png', dpi=300)
    plt.close()

    print("Charts generated: execution_time.png, speedup.png")

if __name__ == "__main__":
    main()
