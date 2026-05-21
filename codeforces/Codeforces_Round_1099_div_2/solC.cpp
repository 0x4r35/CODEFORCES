#include <bits/stdc++.h>
using namespace std;

#define ll long long

void solve() {
    int n;
    cin >> n;
    
    vector<pair<ll, int>> V;
    // Pre-allocate memory kar raha hu isme kyuki muze bhot saree TLE errors arahe hai 
    V.reserve(n * 45); 

    for (int i = 0; i < n; i++) {
        ll x;
        cin >> x;
        int c = 0;
        
        while (x > 2) {
            V.push_back({x, c});
            if (x % 2 == 0) x /= 2;
            else x += 1;
            c++;
        }
        
        V.push_back({x, c});
        c++;
        if (x == 2) {
            V.push_back({1, c});
        } else if (x == 1) {
            V.push_back({2, c});
        }
    }

    // Sort karne se saari same values ek sath aa jayengi
    sort(V.begin(), V.end());

    ll ans = -1;
    int m = V.size();
    
    for (int i = 0; i < m; ) {
        int j = i;
        ll current_val = V[i].first;
        ll total_cost = 0;
        int count = 0;
        
        // Ek jaisi values ka block process karo
        while (j < m && V[j].first == current_val) {
            total_cost += V[j].second;
            count++;
            j++;
        }
        
        // Agar block ka size 'n' hai, matlab saare numbers yahan pohoch gaye
        if (count == n) {
            if (ans == -1 || total_cost < ans) {
                ans = total_cost;
            }
        }
        
        i = j;
    }

    cout << ans << "\n";
}

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
    
    int t;
    cin >> t;
    while (t--) solve();
    
    return 0;
}
