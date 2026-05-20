// problem no 2 Digit String
#include <iostream>
#include <string>

using namespace std;

void solve() {
    string s;
    cin >> s;
    
    // Sabse pehle ginte hain ki string mein total '1' aur '3' kitne hain
    int total_13 = 0;
    for (char c : s) {
        if (c == '1' || c == '3') {
            total_13++;
        }
    }
    
    // Shuru mein maan lete hain ki hum koi bhi '2' nahi rakh rahe,
    // sirf saare '1' aur '3' rakh rahe hain.
    int max_beautiful_len = total_13;
    
    int current_2 = 0;
    int remaining_13 = total_13;
    
    // Ab string ko ek-ek character karke check karte hain
    for (char c : s) {
        if (c == '2') {
            // Humein ek '2' mil gaya jise hum left side mein rakh sakte hain
            current_2++;
        } else if (c == '1' || c == '3') {
            // Ek '1' ya '3' cross ho gaya, toh right side ke liye ek kam ho gaya
            remaining_13--;
        }
        
        // Har point par check karo ki kya humein purane wale se lamba
        // combination mil raha hai (left ke '2's + right ke '1's aur '3's)
        if (current_2 + remaining_13 > max_beautiful_len) {
            max_beautiful_len = current_2 + remaining_13;
        }
    }
    
    // Total length mein se best length minus kar do, utne characters hatane padenge
    int removals = s.length() - max_beautiful_len;
    cout << removals << endl;
}

int main() {
    int t;
    if (cin >> t) {
        while (t--) {
            solve();
        }
    }
    return 0;
}
