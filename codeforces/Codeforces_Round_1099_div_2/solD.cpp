#include <bits/stdc++.h>
using namespace std;
#define ll long long

const ll INF = 2e18; // badi value set kar raha hu joo ofc limit ki bahar hai 

void solve() {
    int n;
    cin >> n;
    string s;
    cin >> s;
    s = " " + s; // 1-based indexing ke liye aage space add kar diya yaha par
    
    vector<ll> a(n + 1, 0), c(n + 1, 0);
    for (int i = 1; i <= n; i++) cin >> a[i];
    for (int i = 1; i <= n; i++) cin >> c[i];
    
    // req: Agar kisi index par humein exact specific value chahiye hi chahiye
    // mx: Kisi index par maximum kitni value allowed hai
    vector<ll> req(n + 1, INF);
    vector<ll> mx(n + 1, 0);
    
    // Initial conditions set karlo idhar 
    for (int i = 1; i <= n; i++) mx[i] = c[i];
    
    req[1] = c[1]; // Pehla element hamesha c[1] ke barabar hoga
    for (int i = 2; i <= n; i++) {
        // Agar prefix max badh raha hai toh current sum exactly uske barabar hona chahiye
        if (c[i] > c[i-1]) req[i] = c[i];
    }
    
    // BACKWARD PASS: Constraints ko right se left propagate kardiya
    for (int i = n; i >= 2; i--) {
        if (s[i] == '1') { // Agar humein a[i] pata hai nahi tho chodh doo 
            if (req[i] != INF) {
                ll needed = req[i] - a[i];
                // Agar pichle index pe pehle se koi aur exact requirement thi jo match nahi karti
                if (req[i-1] != INF && req[i-1] != needed) {
                    cout << "No\n";
                    return;
                }
                req[i-1] = needed;
            } else {
                // Upper bound ko shrink kardo yaha par 
                mx[i-1] = min(mx[i-1], mx[i] - a[i]);
            }
        }
    }
    
    // FORWARD PASS: Array a aur b construct karlo 
    vector<ll> b(n + 1, 0);
    vector<ll> ans_a(n + 1, 0);
    
    for (int i = 1; i <= n; i++) {
        if (s[i] == '1') {
            b[i] = b[i-1] + a[i];
            ans_a[i] = a[i];
        } else {
            // Agar exact value chahiye toh woh dalo, warna max allowed value dalo just greedy method hai 
            if (req[i] != INF) b[i] = req[i];
            else b[i] = mx[i];
            
            ans_a[i] = b[i] - b[i-1];
        }
    }
    
    // FINAL VALIDATION: Jo array humne banayi kya woh sach mein 'c' generate karti hai? ye dekhna bhot imp hai 
    ll cur_max = -INF;
    for (int i = 1; i <= n; i++) {
        cur_max = max(cur_max, b[i]);
        if (cur_max != c[i]) {
            cout << "No\n";
            return;
        }
    }
    
    cout << "Yes\n";
    for (int i = 1; i <= n; i++) cout << ans_a[i] << " ";
    cout << "\n";
}

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
    
    int t;
    cin >> t;
    while (t--) solve();
    
    return 0;
}
