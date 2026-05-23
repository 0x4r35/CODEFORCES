#pragma GCC optimize("O3,unroll-loops")

#include <bits/stdc++.h>
using namespace std;

const long long INF = 4000000000000000000LL;
struct Line {
    long long m, c;
    inline long long eval(long long x) const {
        if (c == -INF) return -INF; 
        return m * x + c;
    }
};

struct Node {
    int lc, rc;
    Line line;
    void reset() {
        lc = -1; rc = -1;
        line = {0, -INF};
    }
};

vector<Node> lct;
int nodes_cnt = 0;

int new_node() {
    if (nodes_cnt == (int)lct.size()) {
        lct.push_back(Node());
        lct.back().reset();
    } else {
        lct[nodes_cnt].reset();
    }
    return nodes_cnt++;
}

vector<long long> X_vals;

void add_line(int node, int l, int r, Line line) {
    int mid = l + (r - l) / 2;
    bool left_better = line.eval(X_vals[l]) > lct[node].line.eval(X_vals[l]);
    bool mid_better = line.eval(X_vals[mid]) > lct[node].line.eval(X_vals[mid]);
    
    if (mid_better) swap(lct[node].line, line);
    if (l == r) return;
    
    if (left_better != mid_better) {
        if (lct[node].lc == -1) lct[node].lc = new_node();
        add_line(lct[node].lc, l, mid, line);
    } else {
        if (lct[node].rc == -1) lct[node].rc = new_node();
        add_line(lct[node].rc, mid + 1, r, line);
    }
}

void add_segment(int node, int l, int r, int ql, int qr, Line line) {
    if (ql > r || qr < l) return;
    if (ql <= l && r <= qr) {
        add_line(node, l, r, line);
        return;
    }
    int mid = l + (r - l) / 2;
    if (ql <= mid) {
        if (lct[node].lc == -1) lct[node].lc = new_node();
        add_segment(lct[node].lc, l, mid, ql, qr, line);
    }
    if (qr > mid) {
        if (lct[node].rc == -1) lct[node].rc = new_node();
        add_segment(lct[node].rc, mid + 1, r, ql, qr, line);
    }
}

long long query(int node, int l, int r, int idx) {
    if (node == -1) return -INF;
    long long res = lct[node].line.eval(X_vals[idx]);
    if (l == r) return res;
    int mid = l + (r - l) / 2;
    if (idx <= mid) res = max(res, query(lct[node].lc, l, mid, idx));
    else res = max(res, query(lct[node].rc, mid + 1, r, idx));
    return res;
}

void solve() {
    int n;
    long long k;
    int x;
    cin >> n >> k >> x;
    
    vector<long long> h(n + 1);
    vector<long long> Pref(n + 1, 0);
    for (int i = 1; i <= n; i++) {
        cin >> h[i];
        Pref[i] = Pref[i - 1] + h[i];
    }
    
    vector<long long> d(n + 1);
    for (int i = 1; i < n; i++) {
        cin >> d[i];
    }
    
    vector<long long> L(n + 1);
    L[x] = 0; 
    for (int i = x + 1; i <= n; i++) L[i] = max(L[i - 1] + 1, d[i - 1]);
    for (int i = x - 1; i >= 1; i--) L[i] = max(L[i + 1] + 1, d[i]);
    
    vector<long long> X1(n + 1), X2(n + 1);
    X_vals.clear();
    for (int i = 1; i <= n; i++) {
        X1[i] = L[i] - i;
        X2[i] = L[i] + i;
        X_vals.push_back(X1[i]);
        X_vals.push_back(X2[i]);
    }
    
    sort(X_vals.begin(), X_vals.end());
    X_vals.erase(unique(X_vals.begin(), X_vals.end()), X_vals.end());
    int V = X_vals.size();
    
    auto get_idx = [&](long long val) {
        return lower_bound(X_vals.begin(), X_vals.end(), val) - X_vals.begin();
    };
    
    map<long long, vector<int>> mp;
    for (int i = 1; i <= n; i++) {
        mp[L[i]].push_back(i);
    }
    
    vector<vector<int>> groups;
    for (auto& pair : mp) groups.push_back(pair.second);
    
    vector<long long> dp(n + 1, -INF);
    dp[x] = 0; 
    
    auto cdq = [&](auto& self, int l, int r) -> void {
        if (l == r) return;
        int mid = l + (r - l) / 2;
        
        self(self, l, mid);
        
        vector<int> left_nodes, right_nodes;
        for (int i = l; i <= mid; i++) for (int u : groups[i]) left_nodes.push_back(u);
        for (int i = mid + 1; i <= r; i++) for (int v : groups[i]) right_nodes.push_back(v);
        
        sort(left_nodes.begin(), left_nodes.end());
        sort(right_nodes.begin(), right_nodes.end());
        
        nodes_cnt = 0; 
        int root1 = new_node();
        int ptr = 0;
        
        for (int v : right_nodes) {
            
            while (ptr < (int)left_nodes.size() && left_nodes[ptr] < v) {
                int u = left_nodes[ptr++];
                if (dp[u] != -INF) {
                    long long m = h[u];
                    long long c = dp[u] - Pref[u] - h[u] * X1[u];
                    add_segment(root1, 0, V - 1, get_idx(X1[u]), V - 1, {m, c});
                }
            }
            long long best = query(root1, 0, V - 1, get_idx(X1[v]));
            if (best != -INF) {
                dp[v] = max(dp[v], Pref[v] + best);
            }
        }
        
        sort(left_nodes.rbegin(), left_nodes.rend());
        sort(right_nodes.rbegin(), right_nodes.rend());
        
        nodes_cnt = 0;
        int root2 = new_node();
        ptr = 0;
        
        for (int v : right_nodes) {
             
            while (ptr < (int)left_nodes.size() && left_nodes[ptr] > v) {
                int u = left_nodes[ptr++];
                if (dp[u] != -INF) {
                    long long m = h[u];
                    long long c = dp[u] + Pref[u - 1] - h[u] * X2[u];
                    add_segment(root2, 0, V - 1, get_idx(X2[u]), V - 1, {m, c});
                }
            }
            long long best = query(root2, 0, V - 1, get_idx(X2[v]));
            if (best != -INF) {
                dp[v] = max(dp[v], -Pref[v - 1] + best);
            }
        }
        
        self(self, mid + 1, r);
    };
    
    if (!groups.empty()) cdq(cdq, 0, (int)groups.size() - 1);
    
    long long ans = 0;
    for (int i = 1; i <= n; i++) {
        if (L[i] <= k && dp[i] != -INF) {
            ans = max(ans, dp[i] + (k - L[i]) * h[i]);
        }
    }
    cout << ans << "\n";
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    lct.reserve(4000000); 
    
    int t;
    if (cin >> t) {
        while (t--) {
            solve();
        }
    }
    return 0;
}
