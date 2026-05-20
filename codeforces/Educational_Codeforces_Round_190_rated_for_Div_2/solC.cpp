// problem no 3 Arrange the Numbers in a Circle
#include <stdio.h>

void solve() {
    int n;
    scanf("%d", &n);
    
    long long sum_M = 0;       // Jo numbers >= 2 baar aaye hain unka total sum
    long long capacity = 0;    // Single numbers ko chhupane ki capacity
    long long S = 0;           // Aise numbers jo sirf 1 baar aaye hain
    long long m = 0;           // Kitne alag-alag numbers >= 2 baar aaye hain
    long long max1 = 0, max2 = 0; // Sabse badi aur dusri sabse badi frequency
    
    // Array ko read karte waqt hi saara calculation kar lenge
    for (int i = 0; i < n; i++) {
        long long c;
        scanf("%lld", &c);
        
        // Top 2 maximum counts nikalna
        if (c >= max1) {
            max2 = max1;
            max1 = c;
        } else if (c > max2) {
            max2 = c;
        }
        
        // Agar number 2 ya usse zyada baar aaya hai
        if (c >= 2) {
            m++;
            sum_M += c;
            capacity += (c - 2) / 2; // m >= 2 ke case ki capacity formula
        } else {
            // Agar number sirf 1 baar aaya hai
            S++;
        }
    }
    
    // Logic 1: Sirf 2 maximum elements ka use karke
    long long ans2 = 0;
    if (n >= 2) {
        ans2 = max1 + max2;
    } else if (n == 1) {
        ans2 = max1; 
    }
    
    // Logic 2: 3 ya usse zyada elements ka use karke (Blocks + Singletons)
    long long ans3 = 0;
    if (m == 1) {
        // Agar sirf 1 hi major block hai toh capacity V/2 hoti hai
        long long cap = max1 / 2;
        ans3 = max1 + (S < cap ? S : cap);
    } else if (m >= 2) {
        // Agar 2 ya usse zyada blocks hain
        ans3 = sum_M + (S < capacity ? S : capacity);
    }
    
    // Dono logic mein se jo best ho usko choose karo
    long long final_ans = ans2 > ans3 ? ans2 : ans3;
    
    // Problem ki shart hai ki kam se kam 3 cards arrange hone chahiye
    if (final_ans < 3) {
        printf("0\n");
    } else {
        printf("%lld\n", final_ans);
    }
}

int main() {
    int t;
    // Testcases lena
    if (scanf("%d", &t) == 1) {
        while (t--) {
            solve();
        }
    }
    return 0;
}
