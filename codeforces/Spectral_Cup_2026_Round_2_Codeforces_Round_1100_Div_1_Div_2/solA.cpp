#include <iostream>
#include <algorithm>

using namespace std;

void solve() {
    int n;
    cin >> n;
    
    int min_val = 1005; // Max possible value according to constraints
    int max_val = -1;   // Min possible value
    
    for (int i = 0; i < n; i++) {
        int a;
        cin >> a;
        // Har element read karte waqt min aur max update karte jao
        min_val = min(min_val, a);
        max_val = max(max_val, a);
    }
    
    // Formula apply karo: ceil((max - min) / 2)
    int ans = (max_val - min_val + 1) / 2;
    
    cout << ans << "\n";
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    int t;
    cin >> t;
    while (t--) {
        solve();
    }
    
    return 0;
}
