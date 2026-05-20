// problem no 5 Minimum Influence - O(N + M + MAX_VAL) Optimal Approach
#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

const long long INF = 2e18; 
const int MAX_VAL = 1000000; // Problem ke hisaab se max limit 10^6 hai

// Prefix minimum arrays
long long min_c_pref[MAX_VAL + 5];
long long min_p_pref[MAX_VAL + 5];

int main() {
    // I/O speedup (Yeh lagana zaroori hai CP mein)
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    int n;
    if (!(cin >> n)) return 0;
    
    vector<long long> p(n), c(n);
    
    long long global_min_p = INF;
    long long global_min_c = INF;
    long long global_min_sum = INF;
    
    // Arrays ko Infinity se initialize karo
    for (int i = 0; i <= MAX_VAL; i++) {
        min_c_pref[i] = INF;
        min_p_pref[i] = INF;
    }
    
    for (int i = 0; i < n; i++) cin >> p[i];
    
    for (int i = 0; i < n; i++) {
        cin >> c[i];
        
        // Global minimums track karo
        global_min_p = min(global_min_p, p[i]);
        global_min_c = min(global_min_c, c[i]);
        global_min_sum = min(global_min_sum, p[i] + c[i]);
        
        // P ke index par sabse chhota C dalo aur vice versa
        if (p[i] <= MAX_VAL) min_c_pref[p[i]] = min(min_c_pref[p[i]], c[i]);
        if (c[i] <= MAX_VAL) min_p_pref[c[i]] = min(min_p_pref[c[i]], p[i]);
    }
    
    // Prefix minimum build karo (O(MAX_VAL))
    for (int i = 1; i <= MAX_VAL; i++) {
        min_c_pref[i] = min(min_c_pref[i], min_c_pref[i - 1]);
        min_p_pref[i] = min(min_p_pref[i], min_p_pref[i - 1]);
    }
    
    int m;
    cin >> m;
    
    vector<long long> tp(m), tc(m), d(m);
    for (int i = 0; i < m; i++) cin >> tp[i];
    for (int i = 0; i < m; i++) cin >> tc[i];
    for (int i = 0; i < m; i++) cin >> d[i];
    
    // Ab har query bina loop ke, sirf O(1) mein solve hogi
    for (int i = 0; i < m; i++) {
        long long cur_tp = tp[i], cur_tc = tc[i], cur_d = d[i];
        long long ans1 = INF, ans2 = INF;
        
        // Case 1: Agar koi news jiska politics < user's tolerance (tp) hai
        if (cur_tp > 0) {
            long long C = min_c_pref[min(cur_tp - 1, (long long)MAX_VAL)];
            if (C != INF) {
                if (C < cur_tc) ans1 = 0; // Dono limits ke andar!
                else ans1 = min(C, cur_tc + cur_d);
            }
        }
        
        // Case 2: Agar koi news jiska culture < user's tolerance (tc) hai
        if (cur_tc > 0) {
            long long P = min_p_pref[min(cur_tc - 1, (long long)MAX_VAL)];
            if (P != INF) {
                if (P < cur_tp) ans2 = 0; // Dono limits ke andar!
                else ans2 = min(P, cur_tp + cur_d);
            }
        }
        
        // Case 3 & 4: Formula based global lookup (No loops)
        long long X = cur_tp + cur_d;
        long long Y = cur_tc + cur_d;
        
        long long ans4 = global_min_sum;
        ans4 = min(ans4, global_min_p + Y);
        ans4 = min(ans4, X + global_min_c);
        ans4 = min(ans4, X + Y);
        
        // Sabse best possible answer chun lo
        long long final_ans = min({ans1, ans2, ans4});
        cout << final_ans << "\n";
    }
    
    return 0;
}
