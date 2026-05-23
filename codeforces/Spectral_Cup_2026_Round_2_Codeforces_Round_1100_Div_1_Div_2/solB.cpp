#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

void solve() {
    int n;
    cin >> n;
    
    vector<long long> a(n);
    vector<long long> b(n);
    
    // Array 'a' ko read karte hai yaha par 
    for (int i = 0; i < n; i++) {
        cin >> a[i];
    }
    
    // Array 'b' ko read karte hai yaha 
    for (int i = 0; i < n; i++) {
        cin >> b[i];
    }
    
    long long sum_b = 0;
    long long max_a = 0;
    
    // Har pair ke liye optimal choice nikalna hai 
    for (int i = 0; i < n; i++) {
        // Bada element sum_b mein add kardete hai isme 
        sum_b += max(a[i], b[i]);
        
        // Chhote elements mein se sabse bada find karlo 
        max_a = max(max_a, min(a[i], b[i]));
    }
    
    // Abb ayega final answer 
    cout << sum_b + max_a << "\n";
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
