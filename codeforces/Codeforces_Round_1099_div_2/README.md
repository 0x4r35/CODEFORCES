# Codeforces Round 1099 (Div-2) May 21 2026
*Note:honestly mera personal fav probelm no D tha*

---

## A. Construct an Array
**Core Logic:** Is problem mein mujhe ek aisi array banani thi jisme saare elements aur unke adjacent elements ka sum alag distinct ho. Maine isme ek mast math trick lagayi sirf **Odd Numbers** ka use kiya. Kyunki mujhe pata hai ki `Odd + Odd = Even` hota hai, isliye mere array ke elements jo odd hain aur unke sums jo hamesha even aayenge aapas mein kabhi clash nahi kar sakte.

### Numerical Example ($n = 4$):
1. **Maine Numbers Chune:** Pehle 4 odd numbers liye $\to \{1, 3, 5, 7\}$.
2. **Limit Check Kiya:** Problem ke hisab se $1 \le a_i \le 2n$ hona chahiye, yani $1 \le a_i \le 8$. Mere saare numbers 8 se chhote hain, toh ye valid hai.
3. **Adjacent Sums Nikale:**
   * $1 + 3 = 4$
   * $3 + 5 = 8$
   * $5 + 7 = 12$
4. **Final Verification:** Mere paas elements hain $\{1, 3, 5, 7\}$ aur sums hain $\{4, 8, 12\}$. Agar dono ko mila dein toh poora set banta hai: $\{1, 3, 5, 7, 4, 8, 12\}$. Saare numbers ekdum unique hain!

---

## B. Another Sorting Problem
**Core Logic:** Mujhe check karna tha ki kya kisi ek subsequence mein ek constant $k$ add karke poori array ko sort kiya ja sakta hai ya nahi. Maine isme "Lower Bound" aur "Upper Bound" ka concept lagaya. Har "drop" (jahan $a_i > a_{i+1}$) ko fix karne ke liye mujhe $k$ ki ek minimum value chahiye, aur un drops ke beech ke elements mujhe $k$ ki maximum allowed value batate hain.

### Numerical Example ($A = [3, 1, 2]$):
1. **Maine Drop Dhundha:** Index 0 par $3 > 1$ hai, yani yahan drop hai. Mujhe isko fix karne ke liye index 1 wale element ($1$) mein $k$ add karna hi padega.
2. **Lower Bound ($L$) Nikala:** Sorted rakhne ke liye $3 \le 1 + k \implies k \ge 2$. Yani mera $L = 2$ ho gaya.
3. **Upper Bound ($U$) Check Kiya:** Agar maine index 1 par $k$ add kiya, toh woh agle element ($2$) se chhota ya barabar hona chahiye: $1 + k \le 2 \implies k \le 1$. Yani mera Upper Bound $= 1$ ho gaya.
4. **Clash Detection:** Mujhe drop fix karne ke liye $k$ kam se kam 2 chahiye, par array ki details ke mutabik main max 1 hi add kar sakta hoon. Kyunki $L > U$ ($2 > 1$), ye impossible hai. Isliye answer `NO` hai.

---

## C. Chipmunk Theo and Equality
**Core Logic:** Isme do operations (Even ko $\div 2$, Odd ko $+1$) lagakar saare numbers ko equal karna tha. Maine ek bohot badhiya pattern notice kiya koi bhi number ho, woh is operation se strictly chhota hota jata hai aur end mein `1 -> 2 -> 1` ki cycle mein fass jata hai. Maine har number ka poora path trace kiya aur unka total cost ek jagah calculate kiya.

### Numerical Example ($A = [3, 2, 4]$):
1. **Maine Har Number Ka Path Aur Cost Traced Kiya:**
   * **3 ka path:** $3 \xrightarrow{+1} 4 \xrightarrow{/2} 2 \xrightarrow{/2} 1$ (Costs: $3 \to 0, 4 \to 1, 2 \to 2, 1 \to 3$)
   * **2 ka path:** $2 \xrightarrow{/2} 1$ (Costs: $2 \to 0, 1 \to 1$)
   * **4 ka path:** $4 \xrightarrow{/2} 2 \xrightarrow{/2} 1$ (Costs: $4 \to 0, 2 \to 1, 1 \to 2$)
2. **Common Target Dhundha:** Saare numbers sirf $2$ aur $1$ par hi mil sakte hain.
3. **Total Cost Check Kiya:**
   * **Target = 2 par:** 3 se aane ki cost 2 + 2 se 0 + 4 se 1 = Total $3$ operations.
   * **Target = 1 par:** 3 se aane ki cost 3 + 2 se 1 + 4 se 2 = Total $6$ operations.
Mera minimum operations ka answer $3$ aaya (Target value 2 par).

---

## D. Maximum Prefix Sums
**Core Logic:** Is problem mein mujhe partially lost array $A$ ko uske prefix max array $C$ se reconstruct karna tha. Maine isko "Peeche se Aage" Backward Pass socha, kyunki aage fixed numbers ($s_i = 1$) hote hain jo pichle prefix sums par strict constraints lagate hain. Ek baar constraints aage se peeche aa gaye, toh maine Greedy tarike se forward pass mein max allowed values fill kar di.

### Numerical Example ($N = 4, s = 0010, c = [2, 6, 6, 7]$, Given $a_3 = 4$):
1. **Maine Target Limits Setup Ki:**
   * `mx` (Max limit) = `[2, 6, 6, 7]`
   * `req` (Exact required value): Jab bhi $c$ badhega, sum exact utna hi hona chahiye. So, $req = [2, 6, \infty, 7]$.
2. **Backward Pass Chalaya:** $s_3 = 1$ hai, yani $a_3 = 4$ fixed hai. Formula kehta hai $b_4 = b_3 + a_3$. Humein pata hai $req[4] = 7$, toh $7 = b_3 + 4 \implies b_3 = 3$ hona hi padega. Maine $req[3] = 3$ set kar diya.
3. **Forward Pass (Greedy Construction):**
   * $b_1 = req[1] = 2 \implies a_1 = 2$.
   * $b_2 = req[2] = 6 \implies a_2 = 6 - 2 = 4$.
   * $b_3 = req[3] = 3 \implies a_3 = b_3 - b_2 = 3 - 6 = -3$.
   * $b_4 = b_3 + a_4$ (fixed $a_3=4$) $\implies b_4 = 3 + 4 = 7 \implies a_4 = 7 - 3 = 4$.
4. **Final Check:** Mera final $a$ bana `[2, 4, -3, 4]`. Iska prefix sum $b$ hai `[2, 6, 3, 7]` aur iska max $c$ nikalne par exact `[2, 6, 6, 7]` aata hai, jo match kar gaya!

---

## E. Graph Cutting
**Core Logic:** Tree mein se $d$ size ke connected subgraphs ginn-ne the jo 3 chuni hui vertices $a, b, c$ ko jodte hon. Maine combinatorics lagakar socha ki sirf do hi tarah ke shapes ban sakte hain ya toh ek seedha **Path** banega ya fir ek **Y-Shape** banega. Mera final math formula bana: $\text{Total Triples} = (d - 2) \times P_d + Y_d$.

### Numerical Example (Star Graph with 4 nodes, Center=1, Leaves=2,3,4 aur $d = 3$):
1. **Maine Paths ($P_3$) Calculate Kiye:** Size 3 ke paths dhoondhe (length = 2 edges). Paths mile: $2 \to 1 \to 3$, $2 \to 1 \to 4$, aur $3 \to 1 \to 4$. Total paths $P_3 = 3$. Formula ke hisab se triples mile: $(3 - 2) \times 3 = 1 \times 3 = 3$.
2. **Maine Y-Shapes ($Y_3$) Calculate Kiye:** Y-shape ke liye center se kam se kam 3 alag branches chahiye. Agar main node 1 ko center lu aur teeno branches se 1-1 node uthau, toh subgraph ka size (center + 3 leaves) = 4 nodes ho jayega. Par mujhe exact $d=3$ size chahiye, toh size 3 ka koi Y-shape yahan possible nahi hai. $Y_3 = 0$.
3. **Total Calculation:** $3 + 0 = 3$. Triples hain: $(1,2,3), (1,2,4), (1,3,4)$. Poora proof match ho gaya.

---

## F. Quadratic Jumps
**Core Logic:** Isme do nodes ke beech shortest path distance nikalna tha jahan edges tabhi banti hain jab unka absolute difference ek perfect square ($x^2$) ho. Maine is graph ki property notice ki—iska max shortest distance hamesha bohot chhota ($\le 4$) hota hai. Isliye maine ek global array banakar sum aur difference of squares ko precompute kar liya taki queries ko $O(1)$ aur $O(\sqrt{N})$ mein process kar saku.

### Numerical Example (Shortest distance between $a = 1$ and $b = 3$):
1. **Maine Difference ($D$) Nikala:** $D = |1 - 3| = 2$.
2. **Distance = 1 Check Kiya:** Kya 2 ek perfect square hai? Nahi, toh distance 1 nahi ho sakta.
3. **Distance = 2 Check Kiya:** Maine dekha kya $D$ do squares ka sum ya difference hai? 
   * $2 = 1^2 + 1^2$ (Sum of squares case). Haa, ye match kar gaya!
   * Iska matlab main pehle jump mein $1^2$ aage badhunga aur dusre jump mein fir se $1^2$ aage badhunga.
   * Path banega: $1 \xrightarrow{+1^2} 2 \xrightarrow{+1^2} 3$.
Mujhe sirf 2 jumps lage, isliye shortest distance $= 2$ hai.
