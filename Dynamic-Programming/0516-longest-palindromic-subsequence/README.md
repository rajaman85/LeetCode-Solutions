# 516. Longest Palindromic Subsequence

## A. Problem Overview

| Field | Details |
| :--- | :--- |
| **Problem #** | 516 |
| **Title** | Longest Palindromic Subsequence |
| **Difficulty** | Medium |
| **Topics & Patterns** | String, Dynamic Programming, Interval DP, Space Optimization |
| **LeetCode URL** | [Longest Palindromic Subsequence](https://leetcode.com/problems/longest-palindromic-subsequence/) |
| **C++ Solution** | [0516-longest-palindromic-subsequence.cpp](./0516-longest-palindromic-subsequence.cpp) |

---

## B. Understand the Problem

- **What is given?** A string `s` of lowercase English letters (`1 <= s.length <= 1000`).
- **What to find?** The length of the longest **subsequence** of `s` that reads the same forward and backward (a palindrome).
- **Conditions:**
  - A subsequence is formed by deleting zero or more characters **without changing the relative order** of the remaining characters.
  - Characters do **not** have to be contiguous (unlike a substring).
- **Expected output:** A single integer representing the maximum length of any palindromic subsequence in `s`.

---

## C. Examples

### Example 1
```text
Input: s = "bbbab"
Output: 4
Explanation: One possible longest palindromic subsequence is "bbbb".
```
Deleting `'a'` leaves `"bbbb"`, which is a palindrome of length 4.

### Example 2
```text
Input: s = "cbbd"
Output: 2
Explanation: One possible longest palindromic subsequence is "bb".
```
No palindrome of length 3 or 4 exists in `"cbbd"`; `"bb"` is the longest with length 2.

### Constraints
- `1 <= s.length <= 1000`
- `s` consists only of lowercase English letters.

---

## D. Brute Force Approach

1. Generate all $2^n$ possible subsequences of `s` (by choosing to include or skip each character).
2. For each subsequence, check whether it is a palindrome in $O(n)$ time using two pointers.
3. Track the maximum length among all palindromic subsequences.

- **Time Complexity:** $O(n \cdot 2^n)$
- **Space Complexity:** $O(n)$ (recursion stack / temporary subsequence string)
- **Why optimization is needed:** For `n = 1000`, $2^{1000}$ is completely infeasible. Many subproblems overlap because the answer for a range `[i..j]` depends only on smaller inner ranges `[i+1..j-1]`, `[i+1..j]`, and `[i..j-1]`.

---

## E. Optimized Approach

- **Main Observation (Interval DP):**
  Define `dp[i][j]` as the length of the longest palindromic subsequence inside the substring `s[i..j]`.
  - Base case: Every single character is a palindrome of length 1, so `dp[i][i] = 1`.
  - Transition for `i < j`:
    - If `s[i] == s[j]`, both ends can wrap around the best palindrome inside `s[i+1..j-1]`:
      `dp[i][j] = dp[i + 1][j - 1] + 2`
    - Otherwise, at least one end must be skipped:
      `dp[i][j] = max(dp[i + 1][j], dp[i][j - 1])`
- **Space Optimization to 1D:**
  Notice row `i` only depends on row `i + 1` (the previous iteration when looping `i` from `n - 2` down to `0`) and the already-updated left neighbor `dp[i][j - 1]`.
  - Using a single 1D array `dp` of size `n` initialized to `1`:
    - Before updating `dp[j]`, `dp[j]` holds `dp[i + 1][j]` (from the cell directly below).
    - `dp[j - 1]` already holds `dp[i][j - 1]` (updated in this row).
    - `prev` saves the old `dp[i + 1][j - 1]` (the diagonal neighbor) before it gets overwritten.
- **Data Structures:** A single `vector<int> dp(n, 1)` and two scalar integers `prev` and `temp`.
- **Why it works:** Iterating `i` backward (`n - 2` to `0`) and `j` forward (`i + 1` to `n - 1`) guarantees all three dependencies (`dp[i+1][j-1]`, `dp[i+1][j]`, `dp[i][j-1]`) are already finalized before computing `dp[i][j]`.
- **Alternative:** You can also compute `LCS(s, reverse(s))` (LeetCode 1143), which achieves the same $O(n^2)$ time and $O(n)$ space, though direct interval DP avoids reversing or storing a second string.

---

## F. Step-by-Step Dry Run

Trace on **Example 1**: `s = "bbbab"` (`n = 5`). Initial `dp = [1, 1, 1, 1, 1]`.

| `i` | `s[i]` | `j` | `s[j]` | `prev` (in) | `temp = dp[j]` | Match? | Update `dp[j]` | `prev` (out) | `dp` after step |
| :---: | :---: | :---: | :---: | :---: | :---: | :---: | :--- | :---: | :--- |
| 3 | `'a'` | 4 | `'b'` | 0 | 1 | No | `max(1, 1) = 1` | 1 | `[1, 1, 1, 1, 1]` |
| 2 | `'b'` | 3 | `'a'` | 0 | 1 | No | `max(1, 1) = 1` | 1 | `[1, 1, 1, 1, 1]` |
| 2 | `'b'` | 4 | `'b'` | 1 | 1 | Yes | `1 + 2 = 3` | 1 | `[1, 1, 1, 1, 3]` |
| 1 | `'b'` | 2 | `'b'` | 0 | 1 | Yes | `0 + 2 = 2` | 1 | `[1, 1, 2, 1, 3]` |
| 1 | `'b'` | 3 | `'a'` | 1 | 1 | No | `max(1, 2) = 2` | 1 | `[1, 1, 2, 2, 3]` |
| 1 | `'b'` | 4 | `'b'` | 1 | 3 | Yes | `1 + 2 = 3` | 3 | `[1, 1, 2, 2, 3]` |
| 0 | `'b'` | 1 | `'b'` | 0 | 1 | Yes | `0 + 2 = 2` | 1 | `[1, 2, 2, 2, 3]` |
| 0 | `'b'` | 2 | `'b'` | 1 | 2 | Yes | `1 + 2 = 3` | 2 | `[1, 2, 3, 2, 3]` |
| 0 | `'b'` | 3 | `'a'` | 2 | 2 | No | `max(2, 3) = 3` | 2 | `[1, 2, 3, 3, 3]` |
| 0 | `'b'` | 4 | `'b'` | 2 | 3 | Yes | `2 + 2 = 4` | 3 | `[1, 2, 3, 3, 4]` |

- Notice why `prev = 0` resets at the start of every outer loop iteration: when `j = i + 1`, the inner range `s[i+1..j-1]` is empty, so its palindromic subsequence length is `0`.
- Final answer: `dp[n - 1] = dp[4] = 4`.

---

## G. Visual Explanation

```mermaid
flowchart TD
    A["Initialize dp[0..n-1] = 1"] --> B["Loop i from n - 2 down to 0"]
    B --> C["Set prev = 0 (empty inner range)"]
    C --> D["Loop j from i + 1 to n - 1"]
    D --> E["Save temp = dp[j] (below cell)"]
    E --> F{"s[i] == s[j]?"}
    F -->|Yes| G["dp[j] = prev + 2 (diagonal + 2)"]
    F -->|No| H["dp[j] = max(dp[j], dp[j - 1])"]
    G --> I["prev = temp"]
    H --> I
    I --> D
    D -->|"j finished"| B
    B -->|"i finished"| J["Return dp[n - 1]"]
```

**Walkthrough:** Each cell `(i, j)` in the conceptual 2D table is computed from either its bottom-left diagonal (`prev`), directly below (`dp[j]` before overwrite), or directly left (`dp[j - 1]`). Rolling the table into one row and carrying `prev` keeps memory strictly linear while preserving every dependency.

---

## H. C++ Solution

```cpp
/*
 * Problem: 516. Longest Palindromic Subsequence
 * Difficulty: Medium
 * Primary Topic: Dynamic Programming
 * Approach: Space-optimized 1D bottom-up interval DP
 * Time Complexity: O(n^2)
 * Space Complexity: O(n)
 * Link: https://leetcode.com/problems/longest-palindromic-subsequence/
 */

class Solution {
public:
    int longestPalindromeSubseq(string s) {
        int n = s.size();
        vector<int> dp(n, 1);

        for (int i = n - 2; i >= 0; i--) {
            int prev = 0;
            for (int j = i + 1; j < n; j++) {
                int temp = dp[j];

                if (s[i] == s[j])
                    dp[j] = prev + 2;
                else
                    dp[j] = max(dp[j], dp[j - 1]);

                prev = temp;
            }
        }

        return dp[n - 1];
    }
};
```

### Code Breakdown
- **`vector<int> dp(n, 1);`** — Seeds the base cases `dp[i][i] = 1` for every single-character range.
- **`for (int i = n - 2; i >= 0; i--)`** — Moves the left boundary leftward so `dp[i + 1][*]` is already stored in `dp`.
- **`int prev = 0;`** — Represents `dp[i + 1][i]` (empty interval between `i` and `i + 1`), which has length `0`.
- **`int temp = dp[j];`** — Preserves the old `dp[i + 1][j]` value before `dp[j]` is overwritten, because the next iteration (`j + 1`) needs it as its diagonal `dp[i + 1][j]`.
- **`if (s[i] == s[j]) dp[j] = prev + 2;`** — Matching endpoints add 2 to the longest palindrome strictly inside them.
- **`else dp[j] = max(dp[j], dp[j - 1]);`** — Non-matching endpoints drop either `s[i]` (`dp[j]`) or `s[j]` (`dp[j - 1]`).
- **`return dp[n - 1];`** — After `i = 0` finishes, `dp[n - 1]` holds the answer for the full string `s[0..n-1]`.

---

## I. Complexity Analysis

- **Time Complexity: $O(n^2)$**
  The outer loop runs `n - 1` times and the inner loop runs `n - 1 - i` times, performing $\frac{n(n-1)}{2}$ constant-time transitions.
- **Space Complexity: $O(n)$**
  Only a single 1D vector `dp` of length `n` and a constant number of integer variables are allocated. (A standard 2D interval DP table would use $O(n^2)$ space.)

---

## J. Key Learnings

- **Main DSA Concept:** Interval Dynamic Programming with rolling 1D space optimization.
- **Key Observation:** Both endpoints `s[i]` and `s[j]` determine the transition—match adds 2 to the inner interval; mismatch takes the best of dropping either end.
- **Common Mistakes:**
  - Iterating `i` forward instead of backward (which violates dependency order because `dp[i+1][j]` wouldn't be computed yet).
  - Forgetting to reset `prev = 0` at the start of each row `i` (corrupting adjacent-character pairs like `"bb"`).
  - Overwriting `dp[j]` before saving `temp = dp[j]`.
- **When to Reuse This Pattern:** Anytime a 2D DP transition on `(i, j)` only reads `(i+1, j-1)`, `(i+1, j)`, and `(i, j-1)` (such as LCS, Edit Distance, and palindrome problems).
- **Similar Problems:**
  - [Longest Palindromic Substring](https://leetcode.com/problems/longest-palindromic-substring/) (Medium)
  - [Palindromic Substrings](https://leetcode.com/problems/palindromic-substrings/) (Medium)
  - [Count Different Palindromic Subsequences](https://leetcode.com/problems/count-different-palindromic-subsequences/) (Hard)
  - [Longest Common Subsequence](https://leetcode.com/problems/longest-common-subsequence/) (Medium)
