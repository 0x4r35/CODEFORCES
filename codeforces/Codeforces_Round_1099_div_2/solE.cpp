#include <bits/stdc++.h>
using namespace std;
#define ll long long
void solve() {
    int n, d;
    cin >> n >> d;
    
    vector<vector<int>> adj(n + 1);
    for (int i = 0; i < n - 1; i++) {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    ll Pd_directed = 0;
    ll Yd = 0;
    int S = d - 1; 

    // Har node ko as a center (ya starting point) treat karenge
    for (int r = 1; r <= n; r++) {
        vector<int> dist(n + 1, -1);
        vector<int> branch(n + 1, 0);
        queue<int> q;

        dist[r] = 0;
        for (int v : adj[r]) {
            dist[v] = 1;
            branch[v] = v; // Node kis neighbor (branch) ke through aaya hai yee check karlo 
            q.push(v);
        }

        // Har branch mein alag alag distances par kitne nodes ban rahe hain
        vector<vector<int>> branch_cnt(n + 1);

        while (!q.empty()) {
            int u = q.front();
            q.pop();

            if (dist[u] == S) Pd_directed++;
            if (dist[u] <= S) branch_cnt[branch[u]].push_back(dist[u]);

            for (int nx : adj[u]) {
                if (dist[nx] == -1) {
                    dist[nx] = dist[u] + 1;
                    branch[nx] = branch[u];
                    q.push(nx);
                }
            }
        }

        // Agar center degree >= 3 hai tabhi Y-shape ban sakta hai
        if (adj[r].size() >= 3 && d > 3) {
            vector<vector<ll>> dp(4, vector<ll>(S + 1, 0));
            dp[0][0] = 1;
            int curr_S = 0;

            for (int v : adj[r]) {
                if (branch_cnt[v].empty()) continue;

                vector<ll> cnt(S + 1, 0);
                int max_x = 0;
                for (int x : branch_cnt[v]) {
                    cnt[x]++;
                    max_x = max(max_x, x);
                }

                // Subset sum jaisa DP isme na mene auto vectorized loops  use kare hai cuz mere pehle code may bhot jada speed issues arahe thai 
                for (int s = curr_S; s >= 0; s--) {
                    for (int x = 1; x <= max_x && s + x <= S; x++) {
                        if (!cnt[x]) continue;
                        if (dp[2][s]) dp[3][s + x] += dp[2][s] * cnt[x];
                        if (dp[1][s]) dp[2][s + x] += dp[1][s] * cnt[x];
                        if (s == 0)   dp[1][x]     += cnt[x];
                    }
                }
                curr_S = min(S, curr_S + max_x);
            }
            Yd += dp[3][S];
        }
    }

    // Pd_directed / 2 isliye kyunki path A -> B aur B -> A do baar count hue hain
    ll ans = (ll)(d - 2) * (Pd_directed / 2) + Yd;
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
// honestly yee challenge ney muze bhot pareshan kiya let me tell you why isme standard 0(n^3) approach say hamesha TLE araha tha cuz sum of N less than equals 2000 hai joo mene pehle dekha nahi. and easy way say solve karne keliye bas 0(n^2) DP and comninatorics laga doo 
