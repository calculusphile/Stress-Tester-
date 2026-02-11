#include <bits/stdc++.h>
using namespace std;

#define ll long long 

// --- 1. THE RANDOM ENGINE ---
// We use mt19937_64 for 64-bit random numbers (good for long long)
mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());

// Function to get a random number in range [l, r]
long long get_rand(long long l, long long r) {
    assert(l <= r); // Safety check
    return uniform_int_distribution<long long>(l, r)(rng);
}

// --- 2. HELPER FUNCTIONS ---

// Generate a vector of N random numbers
vector<int> gen_array(int n, int min_val, int max_val) {
    vector<int> a(n);
    for (int i = 0; i < n; i++) a[i] = get_rand(min_val, max_val);
    return a;
}

// Generate a random permutation of length N (DISTINCT numbers 1 to N)
vector<int> gen_permutation(int n) {
    vector<int> p(n);
    iota(p.begin(), p.end(), 1); // Fills 1, 2, 3...
    shuffle(p.begin(), p.end(), rng);
    return p;
}

// Generate a random string
string gen_string(int len, bool lowercase_only = true) {
    string s = "";
    int start = lowercase_only ? 'a' : 'A';
    int end = lowercase_only ? 'z' : 'Z';
    for(int i=0; i<len; i++) {
        s += (char)get_rand(start, end);
    }
    return s;
}

// --- 3. MAIN LOGIC ---
int main(int argc, char* argv[]) {

    // Seed logic: If argument provided, use it. Else use time (random every run)
    if (argc > 1) {
        rng.seed(atoi(argv[1]));
    }

    /*
        int seed = 1;
        if (argc > 1) seed = atoi(argv[1]);
        rng.seed(seed);

        int n;
    
        // --- SPECIAL EDGE CASES (First 5 tests) ---
        if (seed == 1) {
           // Case 1: Minimum constraints
           n = 1; 
        } 
        else if (seed == 2) {
            // Case 2: Maximum constraints
            n = 10; 
        } 
        else if (seed == 3) {
            // Case 3: All elements might be the same (handled in array gen)
            n = get_rand(5, 10);
        }
        else {
            // Case 4+: Pure Random
            n = get_rand(1, 10);
        }
    
        // ... continue with x, y generation ...

        //When generating the array:
        vector<int> arr(n);
        if (seed == 3) {
            // Force all elements to be the same for Seed 3
            int val = get_rand(1, 100);
            fill(arr.begin(), arr.end(), val);
        } else if (seed == 4) {
            // Force sorted array for Seed 4
            arr = gen_array(n, 1, 100);
            sort(arr.begin(), arr.end());
        } else if (seed == 5) {
            // Force reverse sorted for Seed 5
            arr = gen_array(n, 1, 100);
            sort(arr.rbegin(), arr.rend());
        } else {
            // Normal random
            arr = gen_array(n, 1, 100);
        }
    */

    // 1. Constraints (Edit these to stress test different limits)
    // int n = get_rand(1, 10);      // Array size
    // long long x = get_rand(2, 20); // Generate x first
    // long long y = get_rand(1, x - 1); // Generate y < x immediately (No loop needed!)

    // // Print N, X, Y
    // cout << n << " " << x << " " << y << endl;

    // // 2. Generate Array
    // // Scenario A: Random numbers (duplicates allowed)
    // vector<int> arr = gen_array(n, 1, 100);

    // // Scenario B: Distinct numbers (Uncomment to use)
    // // vector<int> arr = gen_permutation(n); 

    // // Print Array
    // for (int i = 0; i < n; i++) {
    //     cout << arr[i] << (i == n - 1 ? "" : " ");
    // }
    // cout << endl;

    ll n = get_rand(1,15);
    cout<<n<<"\n";

    string a;
    for(ll i = 1; i <= n; i++){
        ll X = get_rand(0,1);
        if(X == 0){
            a.push_back('0');
            continue;
        }
        a.push_back('1');
    }

    string b;
    for(ll i = 1; i <= n; i++){
        ll X = get_rand(0,1);
        if(X == 0){
            b.push_back('0');
            continue;
        }
        b.push_back('1');
    }

    cout<<a<<"\n";
    cout<<b<<"\n";

    return 0;
}