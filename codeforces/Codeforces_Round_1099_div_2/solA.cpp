#include <iostream>
using namespace std;

void solve() {
    int n;
    cin >> n;
    
    // Array mein pehle 'n' odd numbers print kar rahe hain
    for (int i = 1; i <= n; i++) {
        cout << (2 * i - 1) << " ";
    }
    cout << "\n";
}

int main() {
    // Fast I/O keliye laga raha hu 
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    int t;
    cin >> t;
    while (t--) {
        solve();
    }
    return 0;
}
