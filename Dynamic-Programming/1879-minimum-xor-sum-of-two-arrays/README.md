# 1879. Minimum XOR Sum of Two Arrays

## A. Problem Overview

| Field | Details |
| :--- | :--- |
| **Problem #** | 1879 |
| **Title** | Minimum XOR Sum of Two Arrays |
| **Difficulty** | Hard |
| **Topics & Patterns** | Array, Dynamic Programming, Bit Manipulation, Bitmask DP, Assignment Problem (Hungarian Algorithm) |
| **LeetCode URL** | [Minimum XOR Sum of Two Arrays](https://leetcode.com/problems/minimum-xor-sum-of-two-arrays/) |
| **C++ Solution** | [1879-minimum-xor-sum-of-two-arrays.cpp](./1879-minimum-xor-sum-of-two-arrays.cpp) |

---

## B. Understand the Problem

- **What is given?** Two integer arrays `nums1` and `nums2`, each of length `n` (`1 <= n <= 14`).
- **What to find?** The minimum possible **XOR sum**:
  `(nums1[0] ^ nums2[0]) + (nums1[1] ^ nums2[1]) + ... + (nums1[n - 1] ^ nums2[n - 1])`
  after rearranging the elements of `nums2` in any order.
- **Conditions:**
  - Each element of `nums1` must be paired with **exactly one** distinct element of `nums2` (a one-to-one matching / permutation).
- **Expected output:** A single integer giving the minimum total XOR sum.

---

## C. Examples

### Example 1
```text
Input: nums1 = [1,2], nums2 = [2,3]
Output: 2
Explanation: Rearrange nums2 so that it becomes [3,2].
The XOR sum is (1 XOR 3) + (2 XOR 2) = 2 + 0 = 2.
```

### Example 2
```text
Input: nums1 = [1,0,3], nums2 = [5,3,4]
Output: 8
Explanation: Rearrange nums2 so that it becomes [5,4,3].
The XOR sum is (1 XOR 5) + (0 XOR 4) + (3 XOR 3) = 4 + 4 + 0 = 8.
```

### Constraints
- `n == nums1.length`
- `n == nums2.length`
- `1 <= n <= 14`
- `0 <= nums1[i], nums2[i] <= 10^7`

---

## D. Brute Force Approach

1. Generate all $n!$ permutations of `nums2`.
2. For each permutation, compute $\sum_{i=0}^{n-1} (\text{nums1}[i] \oplus \text{nums2}[i])$.
3. Return the smallest sum.

- **Time Complexity:** $O(n \cdot n!)$
- **Space Complexity:** $O(n)$
- **Why optimization is needed:** For `n = 14`, $14! \approx 8.7 \times 10^{10}$, far too slow. Notice that when pairing `nums1[r]`, the optimal pairing of the remaining elements depends **only on which elements of `nums2` are still available**, not the order in which previous ones were picked!

---

## E. Optimized Approach

- **Main Observation (Top-Down Bitmask DP):**
  1. Precompute the pairwise cost matrix `x[r][i] = a[r] ^ b[i]`.
  2. Maintain a bitmask `c` representing the **remaining available columns** (indices in `nums2`): bit `i` is `1` if `b[i]` has not yet been paired.
  3. Notice row index `r` is completely determined by `c` (`r = n - popcount(c)`), so `dp` only needs **1 dimension**: `dp[c]` = minimum XOR sum to pair `a[r..n-1]` with the remaining elements marked in `c`.
  4. Transition: try pairing `a[r]` with every still-available `b[i]` (where `(c & (1 << i)) != 0`), clear bit `i` (`t = c ^ (1 << i)`), and recurse on `(r + 1, t)`.
- **Data Structures:**
  - `x[n][n]` storing precomputed XOR values.
  - `dp` vector of size $2^n$ initialized to `-1` (memoizing optimal costs per remaining-mask `c`).
- **Textbook Polynomial Alternative:** Since this is a minimum-weight perfect bipartite matching (Assignment Problem), the **Hungarian Algorithm** (or Successive Shortest Path / Min-Cost Max-Flow) solves it in $O(n^3)$ time. For `n <= 14`, $O(n \cdot 2^n) \approx 2.3 \times 10^5$ is both simpler to code and lightning fast!

---

## F. Step-by-Step Dry Run

Trace on **Example 2**: `a = [1, 0, 3]`, `b = [5, 3, 4]` (`n = 3`).

### Step 1: Precomputed XOR matrix `x[r][i] = a[r] ^ b[i]`
| `r` \ `i` | `i=0` (`5`) | `i=1` (`3`) | `i=2` (`4`) |
| :---: | :---: | :---: | :---: |
| **`r=0` (`1`)** | `4` | `2` | `5` |
| **`r=1` (`0`)** | `5` | `3` | `4` |
| **`r=2` (`3`)** | `6` | `0` | `7` |

### Step 2: Memoized DFS from `solve(r = 0, c = 111)`
| State `(r, c)` | Available `i` | Choices `x[r][i] + solve(r+1, c ^ (1<<i))` | Memoized `dp[c]` |
| :---: | :---: | :--- | :---: |
| `(2, 100)` | `i=2` | `7 + solve(3, 000) = 7 + 0` | `7` |
| `(2, 010)` | `i=1` | `0 + solve(3, 000) = 0 + 0` | `0` |
| `(1, 110)` | `i=1, 2` | `min(3 + dp[100]=10, 4 + dp[010]=4)` | `4` |
| `(2, 001)` | `i=0` | `6 + solve(3, 000) = 6 + 0` | `6` |
| `(1, 101)` | `i=0, 2` | `min(5 + dp[100]=12, 4 + dp[001]=10)` | `10` |
| `(1, 011)` | `i=0, 1` | `min(5 + dp[010]=5, 3 + dp[001]=9)` | `5` |
| `(0, 111)` | `i=0, 1, 2` | `min(4 + dp[110]=8, 2 + dp[101]=12, 5 + dp[011]=10)` | **`8`** |

- Final answer: `dp[111] = 8` (pairing `1^5 + 0^4 + 3^3 = 4 + 4 + 0 = 8`).
- Notice how `dp[100]`, `dp[010]`, and `dp[001]` are each computed **once** and reused by multiple parent states!

---

## G. Visual Explanation

```mermaid
flowchart TD
    A["Build x[i][j] = a[i] ^ b[j]"] --> B["Start solve(r = 0, c = full mask)"]
    B --> C{"r >= n?"}
    C -->|Yes| D["Return 0"]
    C -->|No| E{"dp[c] != -1?"}
    E -->|Yes| F["Return cached dp[c]"]
    E -->|No| G["Try each unused column i with (c & (1 << i))"]
    G --> H["t = c ^ (1 << i)"]
    H --> I["ans = min(ans, x[r][i] + solve(r + 1, t))"]
    I --> G
    G -->|"done"| J["Store and return dp[c] = ans"]
```

**Walkthrough:** Row `r` advances by 1 on every level of recursion while bitmask `c` shrinks by 1 set bit. Because `r` is uniquely fixed by the number of cleared bits in `c`, a 1D cache `dp[c]` safely memoizes every subproblem.

---

## H. C++ Solution

```cpp
/*
 * Problem: 1879. Minimum XOR Sum of Two Arrays
 * Difficulty: Hard
 * Primary Topic: Dynamic Programming
 * Approach: Top-down bitmask DP memoizing remaining columns mask
 * Time Complexity: O(n * 2^n)
 * Space Complexity: O(2^n)
 * Link: https://leetcode.com/problems/minimum-xor-sum-of-two-arrays/
 */

class Solution {
public:
    long long int solve(vector<vector<int>> &x, vector<int> &dp, int r, int c){
        if(r>=x.size()){
            return 0;
        }
        if(dp[c]!=-1){
            return dp[c];
        }
        long long int ans=INT_MAX;
        for(int i=0; i<x.size(); i++){
            if((c&(1<<i))){
                int t=c;
                t=t^(1<<i);
                ans=min(ans, x[r][i]+solve(x, dp, r+1, t));
            }
        }
        return dp[c]=ans;
    }
    int minimumXORSum(vector<int>& a, vector<int>& b){
        int n=a.size();
        vector<vector<int>> x(n , vector<int> (n));
        for(int i=0; i<n; i++){
            for(int j=0; j<n; j++){
                x[i][j]=a[i]^b[j];
            }
        }
        int c = pow(2, n)-1;
        vector<int> dp(c+1, -1);
        return solve(x, dp, 0, c);
    }
};
```

### Code Breakdown
- **`vector<vector<int>> x(n, vector<int>(n));`** — Stores every pairwise XOR `a[i] ^ b[j]` up front so recursion performs only simple lookups.
- **`int c = pow(2, n) - 1;`** — Creates a mask with the lowest `n` bits set to `1` (all elements of `b` available).
- **`if (dp[c] != -1) return dp[c];`** — Reuses cached answers because `c` uniquely determines `r = n - popcount(c)`.
- **`t = t ^ (1 << i);`** — Marks column `i` as used before recursing to row `r + 1`.
- **Minor Caveats / Notes:**
  - Prefer `(1 << n) - 1` over floating-point `pow(2, n) - 1` in general C++ code (though for `n <= 14`, IEEE-754 `double` represents $2^{14}$ exactly).
  - `dp` holds `int` while `solve` uses `long long int` and sentinel `INT_MAX`. Under problem constraints (`n <= 14`, values `<= 10^7`), each XOR is at most `2^24 - 1 = 16,777,215`, so the maximum sum is `14 * 16,777,215 ≈ 2.35 * 10^8`, safely fitting inside signed 32-bit `int`.

---

## I. Complexity Analysis

- **Time Complexity: $O(n \cdot 2^n)$**
  There are $2^n$ possible bitmasks `c`, and each state loops over all `n` columns. Precomputing `x` takes $O(n^2)$ (dominated by $O(n \cdot 2^n)$).
- **Space Complexity: $O(2^n)$**
  The memo table `dp` stores $2^n$ integers (plus $O(n^2)$ for `x` and $O(n)$ recursion stack depth).

---

## J. Key Learnings

- **Main DSA Concept:** Bitmask DP for Permutation / Bipartite Matching problems.
- **Key Observation:** Whenever you match row `r` with an unused column `i`, the state `(r, mask)` collapses to just `(mask)` because `r` equals the count of already-used columns.
- **Common Mistakes:**
  - Using `int c = pow(2, n) - 1;` for large `n` (bitwise `(1 << n) - 1` is exact and faster).
  - Allocating an unnecessary 2D `dp[n][1 << n]` when `r` is strictly derived from `c`.
  - Forgetting that `0` is a valid XOR sum, so the memo sentinel must be `-1` (never `0`).
- **When to Reuse This Pattern:** Minimum-cost assignment between two small sets ($n \le 16$), such as Maximum AND Sum of Array or Campus Bikes II.
- **Similar Problems:**
  - [Fair Distribution of Cookies](https://leetcode.com/problems/fair-distribution-of-cookies/) (Medium)
  - [Choose Numbers From Two Arrays in Range](https://leetcode.com/problems/choose-numbers-from-two-arrays-in-range/) (Hard)
  - [Maximum AND Sum of Array](https://leetcode.com/problems/maximum-and-sum-of-array/) (Hard)
