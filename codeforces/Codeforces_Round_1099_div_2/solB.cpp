#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define vi vector<int>
#define pb push_back

void solve() {
    int n;
    cin >> n;
    vector<ll> a(n);
    for (int i = 0; i < n; i++) cin >> a[i];

    // Array mein drop decrease ho raha hai uske indices store karlete hai isme 
    vi drops;
    for (int i = 0; i < n - 1; i++) {
        if (a[i] > a[i+1]) drops.pb(i);
    }

    // Agar koi drop nahi hai, toh array pehle se sorted hai
    if (drops.empty()) {
        cout << "YES\n";
        return;
    }

    // Har drop ko fix karne ke liye humein 'k' ki ek minimum value chahiye its nothing but lower bound right 
    ll L = 0;
    for (auto i : drops) {
        L = max(L, a[i] - a[i+1]);
    }

    // Ab hum consecutive drops aur unke beech ke intervals check karelete hai isme 
    int sz = drops.size();
    for (int i = 0; i < sz - 1; i++) {
        int d1 = drops[i];
        int d2 = drops[i+1];

        // Agar lagataar 2 drops hain (jaise 3 > 2 > 1), toh sort karna pura impossible hai
        if (d2 - d1 == 1) {
            cout << "NO\n";
            return;
        }

        // Do drops ke beech mein humein ek aisa point chahiye jo 'k' ki upper bound banayega 
        ll max_diff = -1;
        for (int j = d1 + 1; j < d2; j++) {
            max_diff = max(max_diff, a[j+1] - a[j]);
        }

        // Agar Lower Bound, Upper Bound se bada ho gaya, toh koi valid 'k' exist nahi karega 
        if (L > max_diff) {
            cout << "NO\n";
            return;
        }
    }

    cout << "YES\n";
}

int main() {
    // Yee step bass fast I/O keliye dala hai 
    ios_base::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
    
    int t;
    cin >> t;
    while (t--) solve();
    
    return 0;
}
