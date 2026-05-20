# Educational Codeforces Round 190 (Rated for Div. 2) - All 6 Problems Explained!

---

### **A. Optimal Purchase**
* **Core Logic:** Yeh problem ekdum real-life shopping jaisi thi. Humein online course ki keys kharidni thi. Ek individual key 1 student ke liye hai, aur ek group key 3 students tak ke liye valid hai.
* **Mathematical Concept:** Humein bas check karna tha ki 3 bachon ko padhane ka sasta option kya hai? 
  * Agar 3 individual keys ka price group key se kam ya barabar hai:
    $$3 \times a \le b$$
    Toh hum aankh band karke saari individual keys le lenge. Total cost hogi:
    $$n \times a$$
  * Varna, hum zyada se zyada group keys lenge (`n / 3`) aur bache hue bachon (`n % 3`) ke liye individual aur group mein se sabse sasta option select kar lenge. 

---

### **B. Digit String**
* **Core Logic:** Humein ek string mein se digits hatakar use aisa banana tha ki usme se koi bhi characters chunne par woh 4 se divide na ho.
* **Mathematical Concept:** 4 se divide hone ka rule kehta hai ki last digit 4 nahi hona chahiye, aur last two digits 12 ya 32 nahi hone chahiye. Iska seedha sa matlab tha ki humein string se saare '4' uda dene hain. Aur '1' aur '3' ke baad kabhi '2' nahi aana chahiye!
  * **Approach:** Humne string ko do hisso mein baanta: ek split point dhunda jiske left mein humne saare '2' rakh liye, aur right mein saare '1' aur '3'. Jo is rule mein fit nahi baitha, usko remove kar diya. Yeh kaam $O(N)$ time mein bina kisi TLE ke ho gaya!

---

### **C. Arrange the Numbers in a Circle**
* **Core Logic:** Humein circle mein cards aise lagane the ki kisi bhi 3 lagatar cards mein kam se kam 2 same hone chahiye. Iska matlab 3 distinct cards ek saath nahi aa sakte.
* **Mathematical Concept:** Yahan do cases ban rahe the:
  1. Ya toh hum sirf apne Top-2 sabse zyada frequent numbers ka use karein.
  2. Ya phir hum frequency 2 ya usse zyada wale numbers (Blocks) ka use karke, unke beech mein frequency 1 wale numbers (Singletons) ko "chhupa" dein. Har extra block apne size ke hisaab se single elements ko hide kar sakta hai is formula se:
     $$\sum \lfloor \frac{v_i - 2}{2} \rfloor$$
  Humne bas dono options calculate kiye aur maximum nikal liya!

---

### **D. Good Schedule**
* **Core Logic:** Alice aur Bob ko TVs par episodes aise dekhne the ki dono ki chain break na ho aur kisi ko aage ka episode pehle na dikh jaye (No spoilers!).
* **Mathematical Concept:** Brute force lagate toh Time Limit Exceeded (TLE) aata. Isliye humne har start point se `lower_bound` (Binary Search) laga kar dhoondha ki pehla episode kab aayega. 
  * Jab ek baar match mil gaya, toh aage ke matches ke liye humne Memoization (DP) ka use kiya. Iska fayda yeh hua ki agar ek matching chain pehle se calculate ho chuki hai, toh usko baar-baar calculate nahi karna pada, aur solution $O(N \log N)$ mein aa gaya!

---

### **E. Minimum Influence**
* **Core Logic:** Yeh question sabse tricky lag raha tha kyunki humein $N$ news aur $M$ users ke kaam ko cross-check karna tha. Nested loops ka matlab tha 8000 crore operations, jo direct TLE deta (jaise Test 6 par aaya tha).
* **Mathematical Concept:** Penalty ka formula tha politics + culture. Humne loops hatane ke liye is badhiya mathematical identity ka use kiya:
  $$\min(A, B) + \min(C, D) = \min(A+C, A+D, B+C, B+D)$$
  Iska matlab humein har user ke liye saari news check karne ki zaroorat hi nahi thi! Humne pure array ka minimum P, minimum C aur minimum sum pehle hi nikal liya, aur boundary conditions handle karne ke liye Prefix Minimum arrays ka use kiya. Is magic trick se humne $O(N \times M)$ problem ko sirf $O(N + M)$ time mein convert kar diya!

---

### **F. Game on Growing Tree**
* **Core Logic:** Yeh ek tagda Game Theory ka problem tha. Alice ko lamba rasta chahiye tha, aur Bob hamesha Alice ke sabse lambe raste ko block kar raha tha. Isliye Alice ko apne "Second Best" (backup) raste par depend rehna padta hai.
* **Mathematical Concept:** Tree har query ke sath grow ho raha tha. Rerooting Tree DP lagate toh slow ho jata. 
  * Isliye humne ek optimized Global Queue array banaya. Kyunki branch ki length sirf badh sakti hai, humne har node par sirf uski **Top-3 branches** ka record rakha. Jab bhi kisi branch ki value badhti thi, hum use queue mein daalte aur $O(1)$ amortized time mein uske parents ko update kar dete. No nested loops, just raw speed!

---