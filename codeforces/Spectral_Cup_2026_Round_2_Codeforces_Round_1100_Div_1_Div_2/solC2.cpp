// yaha say mene comments par jada focus nahi kiya hai i was being too slow in comp...
#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const ll INF = 1e18;
void solve() {
    int n;
    cin >> n;
    vector<ll> a(n + 1);
    for (int i = 1; i <= n; i++) cin >> a[i];
    vector<vector<ll>> dp(n + 1, vector<ll>(3, -INF));
    vector<vector<int>> ch(n + 1, vector<int>(3, 0));
    dp[0][0] = dp[0][1] = dp[0][2] = 0;
    for (int i = 1; i <= n; i++) {
        dp[i][0] = a[i] + dp[i-1][0];
        ch[i][0] = 0;
        if (a[i] > 0 && -a[i] + dp[i-1][1] > dp[i][0]) {
            dp[i][0] = -a[i] + dp[i-1][1];
            ch[i][0] = 1;
        }
        dp[i][1] = -a[i] + dp[i-1][1];
        ch[i][1] = 0;
        if (a[i] + dp[i-1][2] > dp[i][1]) {
            dp[i][1] = a[i] + dp[i-1][2];
            ch[i][1] = 1;
        }
        dp[i][2] = a[i] + dp[i-1][2];
        ch[i][2] = 0;
        if (-a[i] + dp[i-1][1] > dp[i][2]) {
            dp[i][2] = -a[i] + dp[i-1][1];
            ch[i][2] = 1;
        }
    }
    vector<int> I;
    int s = 0;
    for (int i = n; i >= 1; i--) {
        if (ch[i][s]) {
            I.push_back(i);
            if (s == 0) s = 1;
            else if (s == 1) s = 2;
            else s = 1;
        }
    }
    list<int> ans;
    for (int x : I) {
        if (ans.empty()) {
            ans.push_back(x);
        } else if (a[x] > 0) {
            ans.push_front(x);
        } else {
            ans.insert(next(ans.begin()), x);
        }
    }
    cout << ans.size() << "\n";
    for (int x : ans) cout << x << " ";
    cout << "\n";
}
int main() {
    ios_base::sync_with_stdio(0); 
    cin.tie(0);
    
    int t; 
    cin >> t;
    while (t--) solve();
    
    return 0;
}
