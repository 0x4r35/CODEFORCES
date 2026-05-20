// problem no 4 Good Schedule
#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

const int MAXN = 500005;
int a[MAXN];
int b[MAXN];
vector<int> pos_arr[MAXN + 1]; 
int memo[MAXN];
int n;

// Function jo batayega ki episode 'x' index 'start' ke baad pehli baar kab aaya
int get_next_occ(int x, int start) {
    if (x > n) return n + 1; // Agar episode N se bada hai, toh kabhi nahi milega
    auto it = lower_bound(pos_arr[x].begin(), pos_arr[x].end(), start);
    if (it == pos_arr[x].end()) return n + 1; // Aage koi occurrence nahi hai
    return *it;
}

// DP Function jo ek matching index se end of valid chain nikalta hai
int get_match_end(int i) {
    // Agar pehle calculate ho chuka hai, toh sidha return kardo
    if (memo[i] != -1) return memo[i]; 
    
    int x = a[i]; // Kyunki a[i] == b[i] hai, x humara current episode hai
    int j = get_next_occ(x + 1, i + 1); // Agla episode (x+1) dhoondho
    
    // Base cases
    if (j == n + 1) return memo[i] = n + 1; // End of series tak sab safe hai
    if (a[j] != b[j]) return memo[i] = j;   // Mismatch mil gaya
    
    // Agar match mil gaya toh chain aage badhao
    return memo[i] = get_match_end(j); 
}

void solve() {
    cin >> n;
    
    // Naya testcase start hone se pehle purani memory clear karo
    for (int i = 1; i <= n + 1; i++) {
        pos_arr[i].clear();
    }
    
    for (int i = 1; i <= n; i++) cin >> a[i];
    
    for (int i = 1; i <= n; i++) {
        cin >> b[i];
        memo[i] = -1; // Memo table reset
    }

    // Har episode ke indices ko array mein dalna taaki binary search kar sakein
    for (int i = 1; i <= n; i++) {
        pos_arr[a[i]].push_back(i);
        // Agar b[i] alag hai, tabhi dalenge taaki duplicate indices na ban jaye
        if (a[i] != b[i]) {
            pos_arr[b[i]].push_back(i);
        }
    }

    long long total_segments = 0;

    // Har starting day 'L' ke liye check karenge
    for (int L = 1; L <= n; L++) {
        int j = get_next_occ(1, L); // Pehla episode 1 kab aayega
        int max_R;
        
        if (j == n + 1) {
            max_R = n; // 1 hi nahi mila, toh pura L se N tak valid hai (kuch nahi dekhenge)
        } else if (a[j] != b[j]) {
            max_R = j - 1; // 1 par hi lafda ho gaya, toh max R j-1 hoga
        } else {
            max_R = get_match_end(j) - 1; // Chain kahan fail hoti hai wahan se -1
        }

        // Agar max_R humare start point L se bada ya barabar hai, tabhi segment valid hoga
        if (max_R >= L) {
            total_segments += (max_R - L + 1);
        }
    }
    cout << total_segments << "\n";
}

int main() {
    // I/O Operations fast karne ke liye
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    int t;
    if (cin >> t) {
        while (t--) {
            solve();
        }
    }
    return 0;
}
