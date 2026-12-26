# 97. Interleaving String

## A. Problem Overview

- **Problem Number:** 97
- **Title:** Interleaving String
- **Difficulty:** Medium
- **Topics & Patterns:** String, Dynamic Programming
- **LeetCode URL:** https://leetcode.com/problems/interleaving-string/
- **Solution Code:** [0097-interleaving-string.cpp](./0097-interleaving-string.cpp)

---

## B. Understand the Problem

- **What is given?** Three strings `s1` (length `m`), `s2` (length `n`), and `s3`.
- **What do we need to find?** Whether `s3` can be formed by **interleaving** `s1` and `s2` — i.e., splitting `s1` and `s2` into non-empty/ordered substrings and alternating them so that the relative order of characters inside `s1` and inside `s2` is preserved.
- **Conditions / Rules:**
  - `s1.length + s2.length` must equal `s3.length`.
  - Every character of `s1` and `s2` must be used exactly once, in order.
  - `0 <= s1.length, s2.length <= 100`, `0 <= s3.length <= 200`.
  - Follow-up: Solve it using only `O(s2.length)` extra memory.
- **Expected output:** `true` if `s3` is a valid interleaving, `false` otherwise.

---

## C. Examples

### Example 1

```
Input: s1 = "aabcc", s2 = "dbbca", s3 = "aadbbcbcac"
Output: true
Explanation: One way to obtain s3 is:
Split s1 into s1 = "aa" + "bc" + "c", and s2 into s2 = "dbbc" + "a".
Interleaving the two splits, we get "aa" + "dbbc" + "bc" + "a" + "c" = "aadbbcbcac".
Since s3 can be obtained by interleaving s1 and s2, we return true.
```

### Example 2

```
Input: s1 = "aabcc", s2 = "dbbca", s3 = "aadbbbaccc"
Output: false
Explanation: Notice how it is impossible to interleave s2 with any other string to obtain s3.
```

### Example 3

```
Input: s1 = "", s2 = "", s3 = ""
Output: true
```

### Constraints

- `0 <= s1.length, s2.length <= 100`
- `0 <= s3.length <= 200`
- `s1`, `s2`, and `s3` consist of lowercase English letters.

---

## D. Brute Force Approach

Use recursion with indices `(i, j)`: at position `k = i + j` in `s3`, if `s1[i] == s3[k]` try advancing `i`; if `s2[j] == s3[k]` try advancing `j`. Return `true` if either branch reaches `(m, n)`.

- **Time Complexity:** `O(2^(m + n))` — when both `s1[i]` and `s2[j]` match `s3[k]`, recursion branches into two paths that repeatedly converge on the same `(i, j)`.
- **Space Complexity:** `O(m + n)` for the recursion stack.
- **Why optimization is needed:** Strings with repeated characters (like `"aaaa..."`) cause massive exponential branching over identical `(i, j)` states.

---

## E. Optimized Approach

- **Core Observation:** If we have already taken `i` characters from `s1` and `j` characters from `s2`, we **must** have formed exactly the first `i + j` characters of `s3`. So the index into `s3` is fixed at `k = i + j - 1` (0-based)!
- **2D State:** `dp[i][j]` is `true` if `s1[0..i-1]` and `s2[0..j-1]` can interleave to form `s3[0..i+j-1]`.
- **Transition:** The last character `s3[i + j - 1]` must come from either:
  1. `s1[i - 1]` → requires `dp[i - 1][j]` to be `true` AND `s1[i - 1] == s3[k]`, **OR**
  2. `s2[j - 1]` → requires `dp[i][j - 1]` to be `true` AND `s2[j - 1] == s3[k]`.
- **1D Space Optimization (Follow-Up Achieved!):** Since row `i` depends only on the cell directly above (`dp[i - 1][j]`, which is the old `dp[j]`) and the cell to the left (`dp[i][j - 1]`, which is the newly updated `dp[j - 1]`), we collapse the entire 2D table into a single `vector<bool> dp(n + 1, false)`.
- **Beginner Intuition:** Imagine walking on an `(m + 1) x (n + 1)` grid from `(0, 0)` to `(m, n)`. Moving **down** consumes one character from `s1`; moving **right** consumes one character from `s2`. A step is allowed only if that character matches the next character in `s3`. We just ask: "Can we reach `(m, n)`?"
- **Minor Note:** Because the follow-up asks for `O(s2.length)` space, the code uses `dp` of size `n + 1` directly. If you swapped `s1` and `s2` when `m < n`, you'd guarantee `O(min(m, n))` space.

---

## F. Step-by-Step Dry Run

Using **Example 1**: `s1 = "aabcc"` (`m = 5`), `s2 = "dbbca"` (`n = 5`), `s3 = "aadbbcbcac"` (`len = 10`).

Check length: `5 + 5 == 10` (proceed).
Init row `i = 0` (`s2` prefixes vs `s3`): `s2[0]='d' != s3[0]='a'`, so `dp = [T, F, F, F, F, F]`.

| `i` | `s1[i-1]` | `dp[0]` | `j=1` (`d`) | `j=2` (`b`) | `j=3` (`b`) | `j=4` (`c`) | `j=5` (`a`) | Row `dp` after row `i` |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | — | T | F | F | F | F | F | `[T, F, F, F, F, F]` |
| 1 | `'a'` | T (`a==a`) | F (`k=1:'a'`) | F | F | F | F | `[T, F, F, F, F, F]` |
| 2 | `'a'` | T (`a==a`) | T (`k=2:'d'`, from left) | T (`k=3:'b'`, from left) | T (`k=4:'b'`, from left) | T (`k=5:'c'`, from left) | F (`k=6:'b'`) | `[T, T, T, T, T, F]` |
| 3 | `'b'` | F (`b!=a`) | T (`k=3:'b'`, from up) | T (`k=4:'b'`, from up) | F (`k=5:'c'`) | T (`k=6:'b'`, from up) | F (`k=7:'c'`) | `[F, T, T, F, T, F]` |
| 4 | `'c'` | F | F (`k=4:'b'`) | T (`k=5:'c'`, from up) | T (`k=6:'b'`, from left) | T (`k=7:'c'`, from up) | T (`k=8:'a'`, from left) | `[F, F, T, T, T, T]` |
| 5 | `'c'` | F | F (`k=5:'c'`) | F (`k=6:'b'`) | T (`k=7:'c'`, from up) | F (`k=8:'a'`) | **T** (`k=9:'c'`, from up) | `[F, F, F, T, F, T]` |

**Final Output:** `dp[5] = true`.

---

## G. Visual Explanation

```mermaid
flowchart TD
    LEN{"m + n == s3.size()?"}
    LEN -- No --> NO["Return false"]
    LEN -- Yes --> INIT["Init row 0: match s2 prefixes with s3"]
    INIT --> ROW["For each char s1[i - 1] (i = 1..m)"]
    ROW --> COL0["dp[0] = dp[0] && (s1[i - 1] == s3[i - 1])"]
    COL0 --> COL["For j = 1..n, set k = i + j - 1"]
    COL --> TR["dp[j] = (up matches s1) OR (left matches s2)"]
    TR --> DONE{"All rows done?"}
    DONE -- No --> ROW
    DONE -- Yes --> ANS["Return dp[n]"]
```

*Walkthrough:* At every cell `(i, j)`, the current target character `s3[i + j - 1]` must match either the next character of `s1` (transitioning down from old `dp[j]`) or the next character of `s2` (transitioning right from `dp[j - 1]`).

---

## H. C++ Solution

```cpp
/*
 * Problem: 97. Interleaving String
 * Difficulty: Medium
 * Primary Topic: Dynamic Programming
 * Approach: Space-optimized 1D bottom-up DP over prefixes
 * Time Complexity: O(m * n)
 * Space Complexity: O(n)
 * Link: https://leetcode.com/problems/interleaving-string/
 */

class Solution {
public:
    bool isInterleave(string s1, string s2, string s3) {
        int m = s1.size(), n = s2.size();

        if (m + n != s3.size()) return false;

        vector<bool> dp(n + 1, false);
        dp[0] = true;

        for (int j = 1; j <= n; j++) {
            dp[j] = dp[j - 1] && s2[j - 1] == s3[j - 1];
        }

        for (int i = 1; i <= m; i++) {
            dp[0] = dp[0] && s1[i - 1] == s3[i - 1];

            for (int j = 1; j <= n; j++) {
                int k = i + j - 1;

                dp[j] = (dp[j] && s1[i - 1] == s3[k]) ||
                        (dp[j - 1] && s2[j - 1] == s3[k]);
            }
        }

        return dp[n];
    }
};
```

### Line-by-Line Explanation

- `if (m + n != s3.size()) return false;` — Fast early exit if total lengths don't match.
- `dp[0] = true;` — Two empty prefixes interleave to form an empty string (handles Example 3 too).
- First loop (`j = 1..n`) — Fills row `0`: using zero characters from `s1`, `dp[j]` is true only while `s2`'s prefix matches `s3` character-for-character.
- `dp[0] = dp[0] && s1[i - 1] == s3[i - 1];` — Updates column `0`: using zero characters from `s2`, `dp[0]` stays true only while `s1`'s prefix matches `s3`.
- `int k = i + j - 1;` — 0-based index of the last character in `s3` covered by `i` chars of `s1` and `j` chars of `s2`.
- `dp[j] = (dp[j] && s1[i - 1] == s3[k]) || (dp[j - 1] && s2[j - 1] == s3[k]);` — Combines coming from above (old `dp[j]`) or coming from the left (`dp[j - 1]`).
- `return dp[n];` — Returns whether full `s1` and `s2` interleave to form `s3`.

---

## I. Complexity Analysis

- **Time Complexity:** `O(m * n)` — We process each `(i, j)` pair once with `O(1)` work.
- **Space Complexity:** `O(n)` — Only a single boolean vector of size `n + 1` is allocated, directly satisfying the follow-up constraint `O(s2.length)`.

---

## J. Key Learnings

- **Main DSA Concept:** 2-String Boolean DP with 1D Rolling-Row Optimization.
- **Key Observation:** The index in `s3` does not need its own DP dimension — it is uniquely determined as `i + j`.
- **Common Mistakes:**
  - Forgetting the length check `m + n != s3.size()` at the beginning.
  - Using `k = i + j` instead of `i + j - 1` (off-by-one error).
  - Forgetting to update `dp[0]` inside the outer loop (once `s1` mismatches `s3`, `dp[0]` must stay `false` forever — the `&&` ensures this).
- **When to Reuse This Pattern:** Anytime you merge two ordered sequences to match a third target sequence without changing internal ordering.
- **Similar Problems:**
  - [Edit Distance](https://leetcode.com/problems/edit-distance/) (Medium)
  - [Distinct Subsequences](https://leetcode.com/problems/distinct-subsequences/) (Hard)
  - [Unique Paths](https://leetcode.com/problems/unique-paths/) (Medium)
