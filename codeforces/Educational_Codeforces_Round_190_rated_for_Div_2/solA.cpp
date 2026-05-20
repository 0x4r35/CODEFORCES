//problem no 1 Optimal Purchase
#include <stdio.h>

void solve() {
    long long n, a, b;
    scanf("%lld %lld %lld", &n, &a, &b);
    
    // Agar 3 individual keys sasti ya barabar hain 1 group key ke
    if (3 * a <= b) {
        printf("%lld\n", n * a);
    } else {
        // Zyada se zyada group keys kharidein
        long long full_groups = n / 3;
        long long remaining = n % 3;
        
        long long total_cost = full_groups * b;
        
        // Bache hue bachon ke liye optimal choice
        if (remaining == 1) {
            total_cost += (a < b) ? a : b;
        } else if (remaining == 2) {
            total_cost += (2 * a < b) ? (2 * a) : b;
        }
        
        printf("%lld\n", total_cost);
    }
}

int main() {
    int t;
    // Test cases input lena
    if (scanf("%d", &t) == 1) {
        while (t--) {
            solve();
        }
    }
    return 0;
}
