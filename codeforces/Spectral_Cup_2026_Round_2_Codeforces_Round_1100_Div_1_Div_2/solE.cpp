#include <bits/stdc++.h>
using namespace std;

const int MOD = 998244353;

void solve() {
    int n;
    cin >> n;
    vector<vector<int>> adj(n + 1);
    vector<int> deg(n + 1, 0);
    for (int i = 0; i < n - 1; i++) {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
        deg[u]++;
        deg[v]++;
    }
    int M = 0;
    for (int i = 1; i <= n; i++) {
        if (deg[i] == 1) {
            M = max(M, i);
        }
    }
    if (M == n) {
        cout << 1 << "\n";
        return;
    }
    vector<int> mx(n + 1, 0);
    vector<int> max1(n + 1, 0);
    vector<int> max2(n + 1, 0);
    function<void(int, int)> dfs = [&](int u, int p) {
        mx[u] = u;
        for (int v : adj[u]) {
            if (v != p) {
                dfs(v, u);
                mx[u] = max(mx[u], mx[v]);
                if (mx[v] > max1[u]) {
                    max2[u] = max1[u];
                    max1[u] = mx[v];
                } else if (mx[v] > max2[u]) {
                    max2[u] = mx[v];
                }
            }
        }
    };
    dfs(n, 0);
    vector<long long> dp(n + 1, 0);
    vector<long long> pref(n + 1, 0);
    for (int i = 1; i <= n; i++) {
        if (i == M) dp[i] = 1;
        else dp[i] = 0;
        pref[i] = (pref[i - 1] + dp[i]) % MOD;
    }
    for (int i = M + 1; i < n; i++) {
        int lower = max(M, max1[i] + 1);
        if (lower <= i - 1) {
            dp[i] = (pref[i - 1] - pref[lower - 1] + MOD) % MOD;
        } else {
            dp[i] = 0;
        }
        pref[i] = (pref[i - 1] + dp[i]) % MOD;
    }
    long long ans = 0;
    int lower = max(M, max2[n] + 1);
    if (lower <= n - 1) {
        ans = (pref[n - 1] - pref[lower - 1] + MOD) % MOD;
    }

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
