#pragma GCC optimize("O3,unroll-loops")
#include <bits/stdc++.h>
using namespace std;
const int MAXN = 200005;
vector<long long> min_x(MAXN, -1);
vector<bool> is_sum2(MAXN, false);
bool precomputed = false;

// Global precomputation ye na sirf ek baar chalega poore program mein aur isse problem ko mene steps may break kiya tha 
void precompute() {
    // 1. Precompute sums of two squares 
    for (long long x = 1; x * x < MAXN; x++) {
        for (long long y = x; x * x + y * y < MAXN; y++) {
            is_sum2[x * x + y * y] = true;
        }
    }
    
    // 2. Precompute minimum 'x' for difference of two squares (x^2 - y^2 = D)
    for (int D = 1; D < MAXN; D++) {
        long long best_x = -1;
        // B ko sqrt(D) se start karke minimize karenge (A+B)
        for (long long B = sqrt(D); B >= 1; B--) {
            if (D % B == 0) {
                long long A = D / B;
                if ((A - B) % 2 == 0) {
                    best_x = (A + B) / 2;
                    break; // Kyunki B maximum hai, A+B yahan minimum hojayega 
                }
            }
        }
        min_x[D] = best_x;
    }
    precomputed = true;
}

bool is_sq(long long D) {
    long long root = round(sqrt(D));
    return root * root == D;
}

// Kya a aur b ka distance exactly 2 hai? yee check karna imp tha 
bool dist2(int a, int b, int n) {
    int D = abs(a - b);
    
    // Case A: D = x^2 + y^2
    if (is_sum2[D]) return true;
    
    // Case B: D = x^2 - y^2
    long long x = min_x[D];
    if (x != -1) {
        long long mn = min(a, b);
        long long mx = max(a, b);
        
        // Kya intermediate node limits [1, n] ke andar hai? yee bhi check karna imp hai 
        if (mn + x * x <= n || mx - x * x >= 1) {
            return true;
        }
    }
    return false;
}

// Har query ka answer return karlo aab 
int solve_query(int a, int b, int n) {
    if (a == b) return 0;
    
    if (is_sq(abs(a - b))) return 1;
    
    if (dist2(a, b, n)) return 2;
    
    // Check karlo distance 3: 'a' ke saare valid neighbors par jao
    // aur check karo kya unka distance 'b' se 2 hai.
    for (long long x = 1; a + x * x <= n; x++) {
        if (dist2(a + x * x, b, n)) return 3;
    }
    for (long long x = 1; a - x * x >= 1; x++) {
        if (dist2(a - x * x, b, n)) return 3;
    }
    
    // Agar 3 tak nahi mila, toh answer 4 hoga
    return 4; 
}

void solve() {
    int n, q;
    cin >> n >> q;
    while (q--) {
        int a, b;
        cin >> a >> b;
        cout << solve_query(a, b, n) << "\n";
    }
}

int main() {
    // Fast I/O keliye use karta hu bas yee 
    ios_base::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
    
    if (!precomputed) precompute();
    
    int t;
    cin >> t;
    while (t--) solve();
    
    return 0;
}

