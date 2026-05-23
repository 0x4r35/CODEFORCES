#include <bits/stdc++.h>
using namespace std;

bool check(int x, const vector<int>& a, const vector<int>& b, int n) {
    int ones = 0;
    int minus_blocks = 0;
    bool in_minus = false;

    for (int i = 0; i < n; i++) {
        int s = (a[i] >= x) + (b[i] >= x);
        int v = s - 1;

        if (v == 1) {
            ones++;
            in_minus = false;
        } else if (v == -1) {
            if (!in_minus) {
                minus_blocks++;
                in_minus = true;
            }
        }
    }

    return ones > minus_blocks;
}

void solve() {
    int n;
    cin >> n;
    vector<int> a(n), b(n);
    for (int i = 0; i < n; i++) cin >> a[i];
    for (int i = 0; i < n; i++) cin >> b[i];

    int low = 1, high = 2 * n, ans = 1;
    while (low <= high) {
        int mid = low + (high - low) / 2;
        if (check(mid, a, b, n)) {
            ans = mid;
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }
    cout << ans << "\n";
}

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    int t;
    cin >> t;
    while (t--) solve();
    return 0;
}
