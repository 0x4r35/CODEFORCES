#include <iostream>
#include <vector>

using namespace std;

void solve() {
    int n;
    cin >> n;
    
    // 1-based indexing ke liye size n + 1 rakha hai 
    vector<int> a(n + 1);
    for (int i = 1; i <= n; i++) {
        cin >> a[i];
    }
    
    vector<int> ops;
    int flips = 0; // check karna hai kitne baar array flip hua hai 
    
    // Right se left iterate kiya 
    for (int i = n; i >= 1; i--) {
        // Element ka current status nikalana tha 
        long long current_val = a[i];
        
        // Agar odd number of flips hue hain, toh sign ulta hoga
        if (flips % 2 != 0) {
            current_val = -current_val;
        }
        
        // Agar current value positive hai toh isko flip karna padega
        // Problem condition bhi yahi hai ki hum sirf a_i > 0 par operate kar sakte hain
        if (current_val > 0) {
            ops.push_back(i);
            flips++; // Ek aur operation ho gaya
        }
    }
    
    // Output 
    cout << ops.size() << "\n";
    for (int i = 0; i < ops.size(); i++) {
        cout << ops[i] << (i == ops.size() - 1 ? "" : " ");
    }
    cout << "\n";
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
