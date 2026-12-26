# 72. Edit Distance

## A. Problem Overview

- **Problem Number:** 72
- **Title:** Edit Distance
- **Difficulty:** Medium
- **Topics & Patterns:** String, Dynamic Programming
- **LeetCode URL:** https://leetcode.com/problems/edit-distance/
- **Solution Code:** [0072-edit-distance.cpp](./0072-edit-distance.cpp)
- **Interactive Visualization:** [Open interactive visualization](./visualization.html)

---

## B. Understand the Problem

- **What is given?** Two strings `word1` (length `m`) and `word2` (length `n`).
- **What do we need to find?** The minimum number of single-character operations needed to convert `word1` into `word2` (also known as the **Levenshtein distance**).
- **Conditions / Rules:** Allowed operations on a word (each costs `1`):
  - **Insert** a character
  - **Delete** a character
  - **Replace** a character
  - Strings can be empty (`0 <= m, n <= 500`) and contain only lowercase English letters.
- **Expected output:** A single non-negative integer — the minimum edit distance.

---

## C. Examples

### Example 1

```
Input: word1 = "horse", word2 = "ros"
Output: 3
Explanation:
horse -> rorse (replace 'h' with 'r')
rorse -> rose (remove 'r')
rose -> ros (remove 'e')
```

### Example 2

```
Input: word1 = "intention", word2 = "execution"
Output: 5
Explanation:
intention -> inention (remove 't')
inention -> enention (replace 'i' with 'e')
enention -> exention (replace 'n' with 'x')
exention -> exection (replace 'n' with 'c')
exection -> execution (insert 'u')
```

### Constraints

- `0 <= word1.length, word2.length <= 500`
- `word1` and `word2` consist of lowercase English letters.

---

## D. Brute Force Approach

Recursively compare `word1[i..]` and `word2[j..]`:
- If characters match (`word1[i] == word2[j]`), advance both pointers with cost `0`.
- Otherwise, try all 3 operations (insert, delete, replace) and take `1 + min(...)`.

- **Time Complexity:** `O(3^(m + n))` in the worst case because each mismatch branches 3 ways.
- **Space Complexity:** `O(m + n)` for recursion depth.
- **Why optimization is needed:** Even strings of length 20 create massive overlapping subproblems (`(i, j)` gets revisited along many paths).

---

## E. Optimized Approach

- **Core Observation (2D DP Definition):** Let `dp[i][j]` be the minimum edits needed to convert prefix `word1[0..i-1]` into prefix `word2[0..j-1]`.
  - Base cases: `dp[0][j] = j` (insert all `j` chars) and `dp[i][0] = i` (delete all `i` chars).
  - If `word1[i - 1] == word2[j - 1]`: no edit needed → `dp[i][j] = dp[i - 1][j - 1]` (diagonal).
  - Else: `dp[i][j] = 1 + min(dp[i - 1][j - 1], dp[i - 1][j], dp[i][j - 1])`:
    - `dp[i - 1][j - 1]` → **Replace**
    - `dp[i - 1][j]` → **Delete** from `word1`
    - `dp[i][j - 1]` → **Insert** into `word1`
- **Space Optimization to 1D (Used in the Submitted Code):** Notice row `i` only ever looks at:
  - the **previous row's diagonal** `dp[i - 1][j - 1]` → saved in scalar variable `prev`
  - the **previous row's same column** `dp[i - 1][j]` → currently sitting in `dp[j]` before we overwrite it
  - the **current row's left column** `dp[i][j - 1]` → already updated in `dp[j - 1]`
- **Beginner Intuition:** Think of keeping only one row of sticky notes on your desk. Before overwriting note `j`, copy its old value into `temp` — that becomes the diagonal `prev` for the very next column `j + 1`!
- **Small Further Optimization Note:** Swapping `word1` and `word2` when `m < n` would guarantee `O(min(m, n))` space instead of `O(n)`.

---

## F. Step-by-Step Dry Run

Using **Example 1**: `word1 = "horse"` (`m = 5`), `word2 = "ros"` (`n = 3`).

Initial row (`i = 0`, converting `""` to prefixes of `"ros"`): **`dp = [0, 1, 2, 3]`**.

| `i` | `word1[i-1]` | `j` | `word2[j-1]` | `prev` (diag) | `dp[j]` (up) | `dp[j-1]` (left) | Match? | New `dp[j]` | `dp` after step |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 1 | `'h'` | init | — | 0 | — | — | — | `dp[0] = 1` | `[1, 1, 2, 3]` |
| 1 | `'h'` | 1 | `'r'` | 0 | 1 | 1 | No | `1 + min(0,1,1) = 1` | `[1, 1, 2, 3]` |
| 1 | `'h'` | 2 | `'o'` | 1 | 2 | 1 | No | `1 + min(1,2,1) = 2` | `[1, 1, 2, 3]` |
| 1 | `'h'` | 3 | `'s'` | 2 | 3 | 2 | No | `1 + min(2,3,2) = 3` | `[1, 1, 2, 3]` |
| 2 | `'o'` | init | — | 1 | — | — | — | `dp[0] = 2` | `[2, 1, 2, 3]` |
| 2 | `'o'` | 1 | `'r'` | 1 | 1 | 2 | No | `1 + min(1,1,2) = 2` | `[2, 2, 2, 3]` |
| 2 | `'o'` | 2 | `'o'` | 1 | 2 | 2 | **Yes** | `prev = 1` | `[2, 2, 1, 3]` |
| 2 | `'o'` | 3 | `'s'` | 2 | 3 | 1 | No | `1 + min(2,3,1) = 2` | `[2, 2, 1, 2]` |
| 3 | `'r'` | init | — | 2 | — | — | — | `dp[0] = 3` | `[3, 2, 1, 2]` |
| 3 | `'r'` | 1 | `'r'` | 2 | 2 | 3 | **Yes** | `prev = 2` | `[3, 2, 1, 2]` |
| 3 | `'r'` | 2 | `'o'` | 2 | 1 | 2 | No | `1 + min(2,1,2) = 2` | `[3, 2, 2, 2]` |
| 3 | `'r'` | 3 | `'s'` | 1 | 2 | 2 | No | `1 + min(1,2,2) = 2` | `[3, 2, 2, 2]` |
| 4 | `'s'` | init | — | 3 | — | — | — | `dp[0] = 4` | `[4, 2, 2, 2]` |
| 4 | `'s'` | 1 | `'r'` | 3 | 2 | 4 | No | `1 + min(3,2,4) = 3` | `[4, 3, 2, 2]` |
| 4 | `'s'` | 2 | `'o'` | 2 | 2 | 3 | No | `1 + min(2,2,3) = 3` | `[4, 3, 3, 2]` |
| 4 | `'s'` | 3 | `'s'` | 2 | 2 | 3 | **Yes** | `prev = 2` | `[4, 3, 3, 2]` |
| 5 | `'e'` | init | — | 4 | — | — | — | `dp[0] = 5` | `[5, 3, 3, 2]` |
| 5 | `'e'` | 1 | `'r'` | 4 | 3 | 5 | No | `1 + min(4,3,5) = 4` | `[5, 4, 3, 2]` |
| 5 | `'e'` | 2 | `'o'` | 3 | 3 | 4 | No | `1 + min(3,3,4) = 4` | `[5, 4, 4, 2]` |
| 5 | `'e'` | 3 | `'s'` | 3 | 2 | 4 | No | `1 + min(3,2,4) = 3` | `[5, 4, 4, 3]` |

**Final Output:** `dp[3] = 3`.

---

## G. Visual Explanation

```mermaid
flowchart LR
    DIAG["prev = dp[i-1][j-1] (Replace / Match)"] --> CUR["dp[j] = new dp[i][j]"]
    UP["old dp[j] = dp[i-1][j] (Delete)"] --> CUR
    LEFT["dp[j-1] = dp[i][j-1] (Insert)"] --> CUR
    OLD["temp = old dp[j]"] --> NEXT["Becomes prev for j + 1"]
```

*Walkthrough:* Each cell pulls from three neighbors — diagonal (`prev`), above (old `dp[j]`), and left (`dp[j - 1]`). Saving `temp = dp[j]` before modifying `dp[j]` preserves the exact diagonal needed on the next column iteration.

👉 [Open interactive visualization](./visualization.html)

---

## H. C++ Solution

```cpp
/*
 * Problem: 72. Edit Distance
 * Difficulty: Medium
 * Primary Topic: Dynamic Programming
 * Approach: Space-optimized 1D bottom-up Levenshtein distance DP
 * Time Complexity: O(m * n)
 * Space Complexity: O(n)
 * Link: https://leetcode.com/problems/edit-distance/
 */

class Solution {
public:
    int minDistance(string word1, string word2) {
        int m = word1.size(), n = word2.size();

        vector<int> dp(n + 1);

        for (int j = 0; j <= n; j++)
            dp[j] = j;

        for (int i = 1; i <= m; i++) {
            int prev = dp[0];
            dp[0] = i;

            for (int j = 1; j <= n; j++) {
                int temp = dp[j];

                if (word1[i - 1] == word2[j - 1]) {
                    dp[j] = prev;
                } else {
                    dp[j] = 1 + min({prev, dp[j], dp[j - 1]});
                }

                prev = temp;
            }
        }

        return dp[n];
    }
};
```

### Line-by-Line Explanation

- `for (int j = 0; j <= n; j++) dp[j] = j;` — Base row: turning empty string into `word2[0..j-1]` takes `j` insertions.
- `int prev = dp[0]; dp[0] = i;` — Captures the top-left diagonal (`i - 1, 0`) before overwriting `dp[0]` with `i` (deleting `i` chars to match empty `word2`).
- `int temp = dp[j];` — Saves the old `dp[j]` (previous row, column `j`) so it can become `prev` for the next iteration.
- `if (word1[i - 1] == word2[j - 1]) dp[j] = prev;` — Matching characters require zero additional edits beyond the diagonal subproblem.
- `else dp[j] = 1 + min({prev, dp[j], dp[j - 1]});` — Picks the cheapest among Replace (`prev`), Delete (`dp[j]`), and Insert (`dp[j - 1]`), and adds `1`.
- `prev = temp;` — Shifts the diagonal forward by one column.
- `return dp[n];` — Answer for full `word1` and full `word2`.

---

## I. Complexity Analysis

- **Time Complexity:** `O(m * n)` — The nested loops run `m` by `n` times, doing `O(1)` work per cell.
- **Space Complexity:** `O(n)` — Only a single 1D array of length `n + 1` plus two scalar integers (`prev`, `temp`) are used. *(Would be `O(min(m, n))` if we ensured `n <= m` first.)*

---

## J. Key Learnings

- **Main DSA Concept:** 2-String Dynamic Programming (Levenshtein Distance) + 2D-to-1D rolling-row optimization.
- **Key Observation:** In 2D DP where `(i, j)` only reads `(i - 1, j - 1)`, `(i - 1, j)`, and `(i, j - 1)`, a 1D array plus one saved diagonal variable `prev` replaces the entire matrix.
- **Common Mistakes:**
  - Forgetting to update `prev = dp[0]` and `dp[0] = i` at the start of every outer loop iteration.
  - Overwriting `dp[j]` before storing `temp = dp[j]`, which corrupts the diagonal for column `j + 1`.
  - Off-by-one indexing: `dp` uses 1-based prefix lengths (`1..m`, `1..n`) while strings are 0-based (`word1[i - 1]`, `word2[j - 1]`).
- **When to Reuse This Pattern:** LCS, Delete Operation for Two Strings, Minimum ASCII Delete Sum, wildcard/regex matching, and string alignment problems.
- **Similar Problems:**
  - [One Edit Distance](https://leetcode.com/problems/one-edit-distance/) (Medium)
  - [Delete Operation for Two Strings](https://leetcode.com/problems/delete-operation-for-two-strings/) (Medium)
  - [Minimum ASCII Delete Sum for Two Strings](https://leetcode.com/problems/minimum-ascii-delete-sum-for-two-strings/) (Medium)
  - [Uncrossed Lines](https://leetcode.com/problems/uncrossed-lines/) (Medium)
