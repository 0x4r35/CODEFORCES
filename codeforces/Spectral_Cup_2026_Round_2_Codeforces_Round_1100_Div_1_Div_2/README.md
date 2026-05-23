## CODFORCES SPECTRAL::CUP 

A. Slimes on a Line

**Core Logic:** Is problem mein mujhe samajh aa gaya tha ki array ke beech wale slimes se koi farq nahi padta. Main point sirf array ka `min` aur `max` element tha. Maine optimal integer `x` ko in dono ke theek beech mein rakha, jisse har operation mein dono ke beech ka total distance exactly `2` se kam hota gaya.

**Numerical Example ($n = 5$):**
1. **Extremes Nikala:** Maan lo mere paas positions hain `1, 2, 3, 4, 5`. Isme minimum `1` hai aur maximum `5` hai.
2. **Distance Check Kiya:** Dono ke beech ka gap $5 - 1 = 4$ hai.
3. **Operations Nikale:** Har step mein gap `2` se kam hoga. Toh total operations lagte hain distance ko `2` se divide karke round up karne par. 
    * `ceil(4 / 2) = 2`
4. **Final Verification:** C++ mein bina float use kiye maine direct trick lagayi: `(5 - 1 + 1) / 2 = 2`!

---

B. Absolute Cinema

**Core Logic:** Isme mujhe total sum ko maximize karna tha, toh maine ek pure greedy approach lagayi. Mere paas har index par ek pair hota hai, aur kyunki main array `b` ka pura sum le raha hu, maine hamesha har pair ka bada element utha kar `b` mein daal diya. Jo chhote elements bache, wo array `a` mein gaye, aur unme se sabse bada apne aap `max(a)` ban gaya. Agar main bada element `a` mein daalta, toh `sum(b)` jitna girta, `max(a)` usse zyada nahi badh pata!

**Numerical Example ($n = 2$):**
1. **Pairs Check Kiye:** Maan lo array `a = [1, 3]` aur array `b = [2, 4]` hai. Mere pairs bane `(1, 2)` aur `(3, 4)`.
2. **Bade Elements B Mein Daale:** Pair 1 mein bada `2` hai, aur pair 2 mein bada `4` hai. Naya array `b = [2, 4]` ban gaya, toh iska sum `2 + 4 = 6` ho gaya.
3. **Chhote Elements A Mein Daale:** Pair 1 ka chhota `1` hai, aur pair 2 ka `3` hai. Naya array `a = [1, 3]` ban gaya. Inme sabse bada `3` hai.
4. **Final Verification:** Mera total aaya `6 + 3 = 9`. Koi aur arrangement try karlo, isse bada answer aa hi nahi sakta!

---

C1. We Be Flipping (Easy Version)

**Core Logic:** Is problem mein prefix flip karna allowed tha. Maine right-to-left traversal lagaya kyunki peeche se solve karne par left wale changes ka asar, array ke fix ho chuke right part par bilkul nahi padta. Mujhe array ko minimize karna tha, isliye maine saare elements ko negative banane ka logic lagaya.

**Numerical Example ($n = 3$):**
1. **Peeche Se Shuru Kiya:** Maan lo array `[1, 2, 3]` hai. Main index `3` par gaya. Value `3` positive hai, toh mujhe ise flip karke negative banana padega. Maine is index ko list mein daal diya. Ab total flips `1` ho gaye.
2. **State Track Ki:** Index `2` par value `2` hai. Kyunki main ab tak ek flip kar chuka hu, iski current true value $-2$ hai. Ye already negative hai, toh maine flip nahi kiya.
3. **Aage Badhe:** Index `1` par value `1` hai. Ek flip ki wajah se ye bhi $-1$ ban chuka hai. Ise bhi flip nahi karna.
4. **Final Verification:** Sirf index `3` par ek operation lagaya aur array automatic `[-1, -2, -3]` ban gayi. 

---

C2. We Be Flipping (Hard Version)

**Core Logic:** Is baar mujhe array sum maximize karna tha (sabko positive banana tha), par main sirf un elements par flip chala sakta tha jo initially positive the. Direct greedy fail ho gaya, toh maine peeche se ek DP lagayi. Maine state space ko 3 parts mein baanta: 0 picks ab tak, ya phir $\ge 1$ picks with odd/even parity. Valid picks nikalne ke baad maine ek `list` ka use karke $O(1)$ insertion ki trick lagayi taaki array sequence valid rahe.

**Sequence Rebuilding Logic:**
1. **DP Transitions Banaye:** Har element par maine check kiya ki suffix se aane wali parity kya hai. Agar original element $> 0$ tha, tabhi main pehla operation laga sakta tha.
2. **Valid Indices Nikale:** DP table ko trace back karke maine wo indices nikal liye jin par flip lagana zaruri tha.
3. **Magic Insertion:** Maine picked indices ko descending order mein iterate kiya:
    * Agar element positive tha, usko `push_front()` karke array ke start mein daal diya.
    * Agar element negative tha, usko array ke `index 1` par daal diya.
4. **Final Verification:** Is simple insertion order se mathematical condition satisfy ho gayi aur bina kisi Complex Data Structure ke sequence pass ho gaya.

---

D. Me When Median Problem

**Core Logic:** Problem "Maximize the minimum" pattern par thi, toh maine seedha Binary Search on Answer ka socha. Maine array ko `0` aur `1` mein map kiya (agar element `X` se bada ya equal hai toh `1`). Phir maine in states ko math trick lagakar `{-1, 0, 1}` mein convert kar diya. Mujhe realize hua ki ek `-1` block ko poori tarah destroy karne ke liye sirf ek `1` kaafi hota hai!

**Numerical Example (Feasibility Check for X):**
1. **State Mapping Ki:** Pair mein values ko check kiya aur `v = (a_i >= X) + (b_i >= X) - 1` formula lagaya.
2. **Zeroes Ko Ignore Kiya:** Kyunki zero ko merge karne par array state change nahi hoti, maine zeroes ko calculation se puri tarah hata diya.
3. **Minus Blocks Count Kiye:** Lagatar aane wale `-1` aapas mein jud kar single `-1` hi rehte hain. Toh maine lagatar aane wale `-1` ko ek unit (block) maan liya.
4. **Final Verification:** Maine sirf ye compare kiya ki kya array mein ginti ke `1`s, in `-1` blocks se zyada hain. Agar the, toh meri condition win ho gayi aur `X` ek valid answer ban gaya!

---

**E. Deconstruction Tree**

**Core Logic:** Is problem mein mujhe dependencies ko deeply track karna tha. Problem ek tree deti hai jahan mujhe ek-ek karke max leaves ko set S mein daalna hai aur doosri leaves delete karni hain. Mera main observation ye tha ki jo sabse bada node `n` hai, wo aakhiri tak zinda bachega aur set S ka hissa banega. Isliye maine poore tree ko node `n` par root kar diya. Ab asli trick ye hai ki kisi bhi doosre chote node `u` ko leaf banane ke liye, mujhe uske saare subtrees delete karne padenge, aur wo sirf tabhi delete ho sakte hain jab unhe delete karne wali leaves `u` se chhoti hon!

**Tree DP Breakdown:**
1. **Initial Max Leaf:** Tree ki jo by default sabse badi leaf hai (let's say `M`), wo naturally sabse pehle set S mein jayegi. 
2. **DFS Precomputation:** Maine DFS chala kar har node `i` ke subtree mein sabse bada element `max1[i]` aur second sabse bada element `max2[i]` pehle hi nikal kar store kar liya.
3. **Dependency Rule:** Agar mujhe kisi node `i` ko S mein lana hai, toh usse just pehle jo node `j` set S mein gaya hai, uska `max1[i]` se strictly bada hona zaroori hai (`j > max1[i]`). Root node `n` ke liye ye rule relax hokar `j > max2[n]` ban jata hai kyunki usko leaf banne ki jaldi nahi hai.
4. **Final Verification:** In strict rules ko maine `O(N^2)` se `O(N)` mein optimize karne ke liye DP states ke upar ek Prefix Sum array laga diya. Isse linearly validate hota gaya ki valid sequences kitne hain aur answer nikal aaya.

---

**F. Load Unbalancing**

**Core Logic:** Ye problem strictly greedy approach ka reverse version tha. Ek sequence di hai aur greedy algorithm always smallest bucket mein array ka element daalta hai. Maine isme reverse math lagaya: Maan lete hain optimal distribution ke baad max bucket load `Ans` aata hai. Agar us `Ans` wali bucket mein add hone wala aakhiri element `x` tha, iska matlab jab `x` add hua tab us bucket ka current load exactly `Ans - x` tha. Kyunki ye bucket us time minimum thi, iska matlab baaki saari `k-1` buckets ka load tabhi kam se kam `Ans - x` ya usse zyada raha hoga!

**Bitmask DP Execution (n <= 18):**
1. **Target Setup:** Problem ghoom kar is mathematical condition par aa gayi ki kya main bache hue elements se `k` aise subsets bana sakta hu jinka sum `>= Ans - x` ho.
2. **Fixing 'x':** Maine ek loop lagaya aur array ke har element ko individually last added element `x` maan kar try kiya.
3. **Binary Search:** Jo final target `Ans` tha, us par maine binary search laga diya taaki options chhanne mein aasani ho.
4. **Bitmask DP Verification:** Kyunki elements bohot kam the (`n <= 18`), maine subset calculations ke liye bitmask DP ka use kiya. `f[mask]` mein max valid subsets store kiye aur `min_s[mask]` mein track kiya ki un subsets ne kam se kam kitna sum use kiya hai. Ek baar `k` valid subsets ban gaye, toh mera `Ans` verify ho gaya.

---

**G. Roadworks**

**Core Logic:** Ye problem Graph movement, Dynamic Programming aur math-heavy optimization (Li Chao Tree) ka extreme combination tha. Kyunki yahan sab kuch ek line mein hai, maine sabse pehle ye figure out kiya ki main house `x` (Day 0) se chal kar kisi bhi house `i` tak **earliest** kab pahoch sakta hu (isko maine `L[i]` naam diya). Asli logic tab click kiya jab mujhe samajh aaya ki kisi ek ghar `u` par time spend karke sidha `v` par jump karne se jo total satisfaction gain hota hai, wo essentially ek straight line equation `y = mX + c` ko follow karta hai jahan slope `m` us ghar ki hospitality (`h[u]`) hai!

**CDQ Divide & Conquer Breakdown:**
1. **Time Calculation:** Maine prefix aur suffix arrays banakar easily saare gharon ka earliest arrival day `L[i]` nikal liya.
2. **Linear Equations Setup:** `v` par jaane ke do possible cases the — ya toh main left se aaunga (`u < v`) ya right se (`u > v`). Dono cases ke distance absolute values ko adjust karne par do alag-alag linear equations ban gayin.
3. **CDQ Application:** Mujhe do conditions ek saath satisfy karni thi: Position ki (`u < v`) aur Time ki (`L[u] <= L[v]`). 2D constraints resolve karne ke liye maine saare nodes ko `L[i]` ke hisaab se ascending order mein sort karke CDQ (Divide & Conquer) laga diya. 
4. **Final Verification (Segment Li Chao Tree):** Sirf basic LCT lagane par invalid "negative wait time" wale jumps answer ko galat kar rahe the (ek aisi jump jo physically impossible hai par equation usko mathematical gain de rahi thi). Isliye maine ek Segment LCT banaya jo exclusively valid X-domain mein rays shoot karta hai. Global memory allocate karke TLE aur MLE dono ko completely bypass kar diya!


---

## Note: Mene problem no **H** and **I** nahi kiya it was too tricky for me to solve and G problem par jada time spend kardiya maybe i will update it later  