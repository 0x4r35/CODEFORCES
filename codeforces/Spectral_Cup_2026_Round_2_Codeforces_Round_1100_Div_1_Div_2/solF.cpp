#pragma GCC optimize("O3,unroll-loops")

#include <bits/stdc++.h>
using namespace std;

// Double 2e18 ki jagah explicit long long integer TLE/CE bachane ke liye
const long long INF = 2000000000000000000LL; 

void solve() {
    int n, k;
    cin >> n >> k;
    
    vector<long long> a(n);
    long long total_sum = 0;
    long long best_ans = 0;
    
    for (int i = 0; i < n; i++) {
        cin >> a[i];
        total_sum += a[i];
        best_ans = max(best_ans, a[i]); // Minimum possible max load
    }

    for (int i = 0; i < n; i++) {
        long long x = a[i];
        vector<long long> elements;
        for (int j = 0; j < n; j++) {
            if (i != j) elements.push_back(a[j]);
        }
        
        int M = elements.size();
        if (M == 0) continue;

        int limit = 1 << M;
        vector<long long> sum_m(limit, 0);
        
        // O(1) transitions ke liye subset sums precompute karna
        for (int j = 0; j < M; j++) {
            int bit = 1 << j;
            for (int mask = 0; mask < bit; mask++) {
                sum_m[mask | bit] = sum_m[mask] + elements[j];
            }
        }

        long long low = max(0LL, best_ans - x + 1);
        long long high = (total_sum - x) / k;

        // DP vectors allocated OUTSIDE the binary search to prevent Memory Overload
        vector<int> f(limit);
        vector<long long> min_s(limit);

        while (low <= high) {
            long long mid = low + (high - low) / 2;
            
            // Loop ke andar just memory reset kar rahe hain (O(N) operation)
            fill(f.begin(), f.begin() + limit, 0);
            fill(min_s.begin(), min_s.begin() + limit, INF);
            min_s[0] = 0;

            for (int mask = 0; mask < limit; mask++) {
                int c_count = f[mask];
                long long c_min = min_s[mask];
                
                // Dead end pruning
                if (c_min == INF) continue; 
                
                long long c_open = sum_m[mask] - c_min; 
                int avail = (limit - 1) ^ mask; 
                
                while (avail > 0) {
                    int bit = avail & -avail; 
                    avail ^= bit;
                    
                    int nxt = mask | bit;
                    int idx = __builtin_ctz(bit); 
                    long long n_open = c_open + elements[idx];
                    
                    int cand_c = c_count;
                    long long cand_m = c_min;
                    
                    if (n_open >= mid) {
                        cand_c++;
                        cand_m += n_open;
                    }
                    
                    if (cand_c > f[nxt]) {
                        f[nxt] = cand_c;
                        min_s[nxt] = cand_m;
                    } else if (cand_c == f[nxt] && cand_m < min_s[nxt]) {
                        min_s[nxt] = cand_m;
                    }
                }
            }

            if (f[limit - 1] >= k) {
                best_ans = max(best_ans, mid + x);
                low = mid + 1; 
            } else {
                high = mid - 1; 
            }
        }
    }
    
    cout << best_ans << "\n";
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    int t;
    if (cin >> t) {
        while (t--) {
            solve();
        }
    }
    return 0;
}
