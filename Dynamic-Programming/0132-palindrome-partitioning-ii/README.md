# 132. Palindrome Partitioning II

## A. Problem Overview

- **Problem Number:** 132
- **Title:** Palindrome Partitioning II
- **Difficulty:** Hard
- **Topics & Patterns:** String, Dynamic Programming
- **LeetCode URL:** https://leetcode.com/problems/palindrome-partitioning-ii/
- **Solution Code:** [0132-palindrome-partitioning-ii.cpp](./0132-palindrome-partitioning-ii.cpp)

---

## B. Understand the Problem

- **What is given?** A string `s` of lowercase English letters (`1 <= s.length <= 2000`).
- **What do we need to find?** The **minimum number of cuts** needed to split `s` into substrings such that **every substring is a palindrome**.
- **Conditions / Rules:**
  - A single character is always a palindrome (0 cuts needed).
  - If the entire string `s` is already a palindrome, the answer is `0`.
  - You cannot reorder characters — only insert cuts between adjacent characters.
- **Expected output:** A single non-negative integer representing the minimum cuts.

---

## C. Examples

### Example 1

```
Input: s = "aab"
Output: 1
Explanation: The palindrome partitioning ["aa","b"] could be produced using 1 cut.
```

### Example 2

```
Input: s = "a"
Output: 0
```

### Example 3

```
Input: s = "ab"
Output: 1
```

### Constraints

- `1 <= s.length <= 2000`
- `s` consists of lowercase English letters only.

---

## D. Brute Force Approach

Recursively try every palindrome prefix `s[start..end]` and take `1 + minCut(end + 1)` (the same partitioning tree used in Palindrome Partitioning I, except taking the minimum count instead of listing all partitions).

- **Time Complexity:** `O(n * 2^n)` — a string of identical characters like `"aaaa..."` has `2^(n - 1)` valid partitions.
- **Space Complexity:** `O(n)` recursion depth.
- **Why optimization is needed:** Even for `n = 40`, `2^40` partitions completely explodes, while constraints allow `n <= 2000`.

---

## E. Optimized Approach

- **Core Observation (Combining Two DP Tables):**
  1. **Palindrome lookup `pal[j][i]`:** Substring `s[j..i]` is a palindrome if and only if its outer characters match (`s[j] == s[i]`) AND either:
     - its length is `<= 3` (`i - j <= 2` — covers 1-char `"a"`, 2-char `"aa"`, and 3-char `"aba"`), **OR**
     - its strict inner substring `s[j+1..i-1]` is already marked a palindrome (`pal[j + 1][i - 1]`).
  2. **Minimum cuts `dp[i + 1]`:** Let `dp[len]` be the minimum cuts needed for prefix `s[0..len-1]`.
     - Whenever `s[j..i]` is a palindrome, we can place **one cut** right before index `j`, giving a candidate of `dp[j] + 1` cuts!
- **Clever Sentinel `dp[0] = -1`:** What if `s[0..i]` itself is a palindrome (`j == 0`)? Then we need **0 cuts**, not `1`! Setting `dp[0] = -1` makes `dp[0] + 1 = 0` automatically, eliminating an `if (j == 0)` branch!
- **Why Iteration Order Works:** In the outer loop `i` goes `0 → n - 1`, and the inner loop checks `j` from `0 → i`. When testing `pal[j + 1][i - 1]`, column `i - 1` was **completely computed** in the previous outer iteration!
- **Beginner Intuition:** Build every prefix `s[0..i]` from left to right. Ask: "Which palindrome suffixes `s[j..i]` end right here?" For each one, take the best cut count before `j` and add `1` cut (or `0` total if the palindrome starts at index `0`).
- **Space Optimization Alternative:** This submitted code uses `O(n^2)` space for `pal[n][n]`, which is clean and well within memory limits for `n <= 2000` (~4 MB). An expand-around-center approach updates `dp` directly around each odd/even center in `O(n^2)` time and only **`O(n)`** space!

---

## F. Step-by-Step Dry Run

Using **Example 1**: `s = "aab"` (`n = 3`).

Initialization: `dp = [-1, INF, INF, INF]` (`dp[k]` is min cuts for length-`k` prefix), `pal` is `3 x 3` all `false`.

| `i` | `j` | Substring `s[j..i]` | `s[j] == s[i]`? | Inner check (`i-j<=2` or `pal[j+1][i-1]`) | `pal[j][i]` | Update `dp[i + 1]` | `dp` after step |
| --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | `"a"` | Yes (`a==a`) | `0 <= 2` (True) | `true` | `dp[1] = min(INF, dp[0] + 1) = 0` | `[-1, 0, INF, INF]` |
| 1 | 0 | `"aa"` | Yes (`a==a`) | `1 <= 2` (True) | `true` | `dp[2] = min(INF, dp[0] + 1) = 0` | `[-1, 0, 0, INF]` |
| 1 | 1 | `"a"` | Yes (`a==a`) | `0 <= 2` (True) | `true` | `dp[2] = min(0, dp[1] + 1) = 0` | `[-1, 0, 0, INF]` |
| 2 | 0 | `"aab"` | No (`a!=b`) | — | `false` | — | `[-1, 0, 0, INF]` |
| 2 | 1 | `"ab"` | No (`a!=b`) | — | `false` | — | `[-1, 0, 0, INF]` |
| 2 | 2 | `"b"` | Yes (`b==b`) | `0 <= 2` (True) | `true` | `dp[3] = min(INF, dp[2] + 1) = 1` | `[-1, 0, 0, 1]` |

*(For longer strings like `"abba"`, when `i = 3, j = 0`, `i - j = 3 > 2`, so it checks `pal[1][2]` which is already `true` for `"bb"`, marking `pal[0][3] = true` and setting `dp[4] = dp[0] + 1 = 0`!)*

**Final Output:** `dp[3] = 1` (`["aa", "b"]`).

---

## G. Visual Explanation

```mermaid
flowchart TD
    INIT["dp[0] = -1, dp[1..n] = INT_MAX, pal = false"] --> OUTER["For end i = 0..n-1"]
    OUTER --> INNER["For start j = 0..i"]
    INNER --> CHK{"s[j]==s[i] AND (i-j<=2 OR pal[j+1][i-1])?"}
    CHK -- No --> INNER_NEXT["Next j"]
    CHK -- Yes --> UPD["pal[j][i] = true; dp[i+1] = min(dp[i+1], dp[j] + 1)"]
    UPD --> INNER_NEXT
    INNER_NEXT --> DONE{"More i or j?"}
    DONE -- Yes --> INNER
    DONE -- No --> ANS["Return dp[n]"]
```

*Walkthrough:* Both palindrome detection and minimum-cut DP are computed in a single nested loop. Because `i` increases strictly, `pal[j + 1][i - 1]` is always already finalized before it is queried.

---

## H. C++ Solution

```cpp
/*
 * Problem: 132. Palindrome Partitioning II
 * Difficulty: Hard
 * Primary Topic: Dynamic Programming
 * Approach: 2D palindrome table combined with 1D min-cut DP
 * Time Complexity: O(n^2)
 * Space Complexity: O(n^2)
 * Link: https://leetcode.com/problems/palindrome-partitioning-ii/
 */

class Solution {
public:
    int minCut(string s) {
        int n = s.size();

        vector<vector<bool>> pal(n, vector<bool>(n, false));
        vector<int> dp(n + 1, INT_MAX);

        dp[0] = -1;

        for (int i = 0; i < n; i++) {
            for (int j = 0; j <= i; j++) {
                if (s[j] == s[i] && (i - j <= 2 || pal[j + 1][i - 1])) {
                    pal[j][i] = true;
                    dp[i + 1] = min(dp[i + 1], dp[j] + 1);
                }
            }
        }

        return dp[n];
    }
};
```

### Line-by-Line Explanation

- `vector<vector<bool>> pal(n, vector<bool>(n, false));` — Tracks whether substring `s[j..i]` is a palindrome.
- `vector<int> dp(n + 1, INT_MAX); dp[0] = -1;` — `dp[k]` is the minimum cuts for `s[0..k-1]`. Setting `dp[0] = -1` handles the case where the whole prefix `s[0..i]` is a palindrome (`-1 + 1 = 0` cuts).
- `if (s[j] == s[i] && (i - j <= 2 || pal[j + 1][i - 1]))` — Checks palindrome property in `O(1)`. Note short-circuiting prevents out-of-bounds access when `i - j <= 2`.
- `pal[j][i] = true;` — Records that `s[j..i]` is a palindrome for future longer substrings.
- `dp[i + 1] = min(dp[i + 1], dp[j] + 1);` — Considers cutting right before `j` (taking optimal cuts for `s[0..j-1]` plus `1` cut).
- `return dp[n];` — Minimum cuts for the entire string `s[0..n-1]`.

---

## I. Complexity Analysis

- **Time Complexity:** `O(n^2)` — Two nested loops examine every substring `s[j..i]` (`j <= i`) exactly once with `O(1)` work per pair.
- **Space Complexity:** `O(n^2)` — Dominated by the `n x n` boolean palindrome matrix `pal` (plus `O(n)` for `dp`). *(Note: expand-around-center can reduce space to `O(n)`.)*

---

## J. Key Learnings

- **Main DSA Concept:** Partition DP combined with 2D Interval Palindrome Precomputation.
- **Key Observation:** Setting `dp[0] = -1` unifies the base case ("entire prefix is already a palindrome → 0 cuts") with every other transition `dp[j] + 1`.
- **Common Mistakes:**
  - Checking `pal[j + 1][i - 1]` *before* checking `i - j <= 2` (out-of-bounds or wrong logic).
  - Forgetting that `dp` uses length-based indexing (`dp[i + 1]` corresponds to ending index `i`).
  - Writing a separate `isPalindrome()` loop inside the DP, which pushes time complexity from `O(n^2)` to `O(n^3)`.
- **When to Reuse This Pattern:** Anytime you split a string into the fewest/best palindromic pieces or need fast repeated palindrome queries.
- **Similar Problems:**
  - [Palindrome Partitioning](https://leetcode.com/problems/palindrome-partitioning/) (Medium)
  - [Palindrome Partitioning IV](https://leetcode.com/problems/palindrome-partitioning-iv/) (Hard)
  - [Maximum Number of Non-overlapping Palindrome Substrings](https://leetcode.com/problems/maximum-number-of-non-overlapping-palindrome-substrings/) (Hard)
  - [Number of Great Partitions](https://leetcode.com/problems/number-of-great-partitions/) (Hard)
