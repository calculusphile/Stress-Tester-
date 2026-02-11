import os
import subprocess
import sys

# --- Configuration ---
# Set the start seed (useful if you want to skip first 100 tests)
START_SEED = 1 
# Set how many tests to run (set to large number for infinite)
MAX_TESTS = 10000 

def compile_code():
    print("Compiling...", end=" ", flush=True)
    # Using specific flags for competitive programming standards
    ret_sol = os.system('g++ -std=c++17 -O2 solution.cpp -o solution')
    ret_brute = os.system('g++ -std=c++17 -O2 brute.cpp -o brute')
    ret_gen = os.system('g++ -std=c++17 -O2 gen.cpp -o gen')

    if ret_sol != 0 or ret_brute != 0 or ret_gen != 0:
        print("\n❌ Compilation Failed! Check your C++ code.")
        sys.exit(1)
    print("✅ Done\n")

def run_test():
    compile_code()
    
    for count in range(START_SEED, START_SEED + MAX_TESTS):
        # 1. Generate Input
        # Pass 'count' as the seed to gen.cpp
        os.system(f'gen {count} > input.txt')

        # 2. Run Solution & Brute
        # Capture outputs
        try:
            sol_out = subprocess.check_output('solution < input.txt', shell=True).decode().strip()
            brute_out = subprocess.check_output('brute < input.txt', shell=True).decode().strip()
        except subprocess.CalledProcessError:
            print(f"❌ Runtime Error on Test {count}!")
            break

        # 3. Compare
        # Simple whitespace-agnostic comparison
        if sol_out.split() != brute_out.split():
            print(f"❌ Wrong Answer on Test {count}!")
            print("--- Input (stored in input.txt) ---")
            with open('input.txt', 'r') as f:
                print(f.read())
            print("--- Expected (Brute) ---")
            print(brute_out)
            print("--- Found (Solution) ---")
            print(sol_out)
            
            # Stop immediately so you can debug
            break
        else:
            # Print progress every 10 tests to reduce clutter
            if count % 10 == 0:
                print(f"✅ Passed {count} tests...", end='\r')

    print("\n\nTesting Finished.")

if __name__ == "__main__":
    run_test()