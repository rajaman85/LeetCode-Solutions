# 10. Regular Expression Matching

## A. Problem Overview

- **Problem #:** 10
- **Title:** Regular Expression Matching
- **Difficulty:** Hard
- **Topics & Patterns:** String, Dynamic Programming (2D Bottom-Up DP), Recursion
- **LeetCode URL:** [https://leetcode.com/problems/regular-expression-matching/](https://leetcode.com/problems/regular-expression-matching/)
- **C++ Solution:** [0010-regular-expression-matching.cpp](./0010-regular-expression-matching.cpp)

---

## B. Understand the Problem

- **What is given?**
  - An input string `s` (lowercase English letters).
  - A pattern string `p` (lowercase English letters, `'.'`, and `'*'`).
- **Special symbol rules:**
  - `'.'` matches **any single** character.
  - `'*'` matches **zero or more** of the **preceding** element (e.g., `a*` can become `""`, `"a"`, `"aa"`, `"aaa"`, ...; `.*` can become any string at all!).
- **What do we need to find?**
  - Whether pattern `p` matches the **entire** string `s` (not just a substring).
- **Expected output:**
  - Boolean `true` or `false`.

---

## C. Examples

### Example 1
```text
Input: s = "aa", p = "a"
Output: false
```
**Explanation:** `"a"` does not match the entire string `"aa"`.

### Example 2
```text
Input: s = "aa", p = "a*"
Output: true
```
**Explanation:** `'*'` means zero or more of the preceding element, `'a'`. Therefore, by repeating `'a'` once, it becomes `"aa"`.

### Example 3
```text
Input: s = "ab", p = ".*"
Output: true
```
**Explanation:** `".*"` means "zero or more (`*`) of any character (`.`)".

### Constraints
- `1 <= s.length <= 20`
- `1 <= p.length <= 20`
- `s` contains only lowercase English letters.
- `p` contains only lowercase English letters, `'.'`, and `'*'`.
- It is guaranteed for each appearance of the character `'*'`, there will be a previous valid character to match.

---

## D. Brute Force Approach

1. Recursively try matching `s[i..]` against `p[j..]`.
2. When `p[j + 1] == '*'`, branch into two recursive calls:
   - Skip the `x*` pair (`j + 2`, matching **0** characters).
   - If `p[j]` matches `s[i]`, consume one character of `s` and keep `j` (`i + 1, j`, matching **1+** characters).
3. Otherwise, require `p[j]` to match `s[i]` and advance both `i + 1, j + 1`.

- **Time Complexity:** Exponential (worst case around `O(2^(n + m))` with patterns like `"a*a*a*..."`).
- **Space Complexity:** `O(n + m)` recursion depth.
- **Why optimization is needed:** Overlapping `(i, j)` pairs get recomputed exponentially many times. Tabulating `(i, j)` states in a 2D DP table eliminates all redundant work.

---

## E. Optimized Approach

- **Main observation:** Matching prefixes `s[0..i-1]` and `p[0..j-1]` only depends on smaller prefixes, giving clean optimal substructure!
- **DP State:** `dp[i][j]` = `true` if the first `i` characters of `s` match the first `j` characters of `p`, else `false`.
- **Base cases:**
  - `dp[0][0] = true` (empty string matches empty pattern).
  - Row `0` (`s = ""`): when `p[j - 1] == '*'`, `x*` can match **zero** times, so `dp[0][j] = dp[0][j - 2]`.
- **Transitions for `i = 1..n`, `j = 1..m`:**
  1. **Direct match or dot (`p[j - 1] == '.' || p[j - 1] == s[i - 1]`):**
     - Both current characters match → `dp[i][j] = dp[i - 1][j - 1]`.
  2. **Star (`p[j - 1] == '*'`):**
     - **Option 1 (zero occurrences of `p[j - 2]`):** drop the `x*` pair → `dp[i][j] = dp[i][j - 2]`.
     - **Option 2 (one or more occurrences):** if `p[j - 2]` matches `s[i - 1]` (or is `'.'`), consume `s[i - 1]` while **keeping** `p[j - 1]` (`*`) active → `dp[i][j] = dp[i][j] || dp[i - 1][j]`.
- **Alternative space optimization:** Since row `i` only depends on row `i - 1` and earlier columns of row `i`, space can be reduced from `O(n * m)` to `O(m)` using two 1D rows. For `n, m <= 20`, the 2D table is tiny and far clearer.

---

## F. Step-by-Step Dry Run

Tracing a classic full example: `s = "aab"`, `p = "c*a*b"` (`n = 3, m = 5`, expected: `true` — `c*` matches `""`, `a*` matches `"aa"`, `b` matches `"b"`).

| `s` prefix \ `p` prefix | `""` (`0`) | `"c"` (`1`) | `"c*"` (`2`) | `"c*a"` (`3`) | `"c*a*"` (`4`) | `"c*a*b"` (`5`) |
| :--- | :---: | :---: | :---: | :---: | :---: | :---: |
| **`""` (`i=0`)** | **T** | F | **T** | F | **T** | F |
| **`"a"` (`i=1`)** | F | F | F | **T** | **T** | F |
| **`"aa"` (`i=2`)** | F | F | F | F | **T** | F |
| **`"aab"` (`i=3`)** | F | F | F | F | F | **T** |

Key transitions:
- `dp[0][2] = dp[0][0] = T` (`c*` vanishes).
- `dp[0][4] = dp[0][2] = T` (`c*a*` vanishes).
- `dp[1][3] = dp[0][2] = T` (`'a'` matches `'a'`).
- `dp[1][4] = dp[1][2] || dp[0][4] = F || T = T` (`a*` consumes `'a'`).
- `dp[2][4] = dp[2][2] || dp[1][4] = F || T = T` (`a*` consumes second `'a'`).
- `dp[3][5] = dp[2][4] = T` (`'b'` matches `'b'`).

Final answer: `dp[3][5] =` **`true`**.

---

## G. Visual Explanation

```mermaid
flowchart TD
    S["State dp[i][j]: s[0..i-1] vs p[0..j-1]"] --> C{"p[j-1] == '*'?"}
    C -->|"No"| M{"p[j-1] == '.' or s[i-1]?"}
    M -->|"Yes"| D1["dp[i-1][j-1] (consume both)"]
    M -->|"No"| F1["false"]
    C -->|"Yes"| Z["Zero uses: dp[i][j-2]"]
    C -->|"Yes"| O{"p[j-2] == '.' or s[i-1]?"}
    O -->|"Yes"| D2["OR dp[i-1][j] (consume s[i-1], keep '*')"]
    O -->|"No"| Z
```

Every DP cell looks only left (`j-2`), up (`i-1, j`), or diagonally up-left (`i-1, j-1`).

---

## H. C++ Solution

```cpp
/*
 * Problem: 10. Regular Expression Matching
 * Difficulty: Hard
 * Primary Topic: Dynamic Programming
 * Approach: 2D bottom-up DP matching string and regex pattern
 * Time Complexity: O(n * m)
 * Space Complexity: O(n * m)
 * Link: https://leetcode.com/problems/regular-expression-matching/
 */

class Solution {
public:
    bool isMatch(string s, string p) {
        int n = s.size();
        int m = p.size();

        vector<vector<bool>> dp(n + 1, vector<bool>(m + 1, false));

        dp[0][0] = true;

        for (int j = 2; j <= m; j++) {
            if (p[j - 1] == '*') {
                dp[0][j] = dp[0][j - 2];
            }
        }

        for (int i = 1; i <= n; i++) {
            for (int j = 1; j <= m; j++) {

                if (p[j - 1] == '.' || p[j - 1] == s[i - 1]) {
                    dp[i][j] = dp[i - 1][j - 1];
                }
                else if (p[j - 1] == '*') {
                    dp[i][j] = dp[i][j - 2];

                    if (p[j - 2] == '.' || p[j - 2] == s[i - 1]) {
                        dp[i][j] = dp[i][j] || dp[i - 1][j];
                    }
                }
            }
        }

        return dp[n][m];
    }
};
```

### Key Line Explanations
- `dp[0][0] = true;` — Empty string matches empty pattern.
- `for (int j = 2; j <= m; j++) if (p[j - 1] == '*') dp[0][j] = dp[0][j - 2];` — Handles patterns like `"a*b*c*"` matching the empty string `""`.
- `dp[i][j] = dp[i - 1][j - 1];` — Consumes one character from both `s` and `p` on literal match or `'.'`.
- `dp[i][j] = dp[i][j - 2];` — Treats `x*` as **0 occurrences** (skips both `p[j - 2]` and `'*'`).
- `dp[i][j] = dp[i][j] || dp[i - 1][j];` — Treats `x*` as **1 or more occurrences** by consuming `s[i - 1]` while keeping `x*` available for earlier characters in `s`.

---

## I. Complexity Analysis

- **Time Complexity:** `O(n * m)`, where `n = s.size()` and `m = p.size()`. Every cell in the `(n + 1) x (m + 1)` table is computed in `O(1)`.
- **Space Complexity:** `O(n * m)` for the 2D `dp` table.

---

## J. Key Learnings

- **Main DSA concept:** 2D String/Pattern Dynamic Programming.
- **Key observation:** In `dp[i][j]` when `p[j - 1] == '*'`, matching "more than once" maps cleanly to `dp[i - 1][j]` (don't advance `j`!) instead of looping over all repeat counts.
- **Common mistakes:**
  - Forgetting row `0` initialization (`s = ""` can still match `"a*"`, `"a*.*"`, etc.).
  - Treating `'*'` like a wildcard matching *any* sequence on its own (that's Wildcard Matching #44, not Regex Matching #10!).
  - Overwriting `dp[i][j]` instead of OR-ing (`||`) when checking the 1+ occurrence branch.
- **When to reuse this pattern:** Two-sequence matching, edit distance, LCS, and wildcard/regex engines.
- **Similar problems:**
  - [Wildcard Matching](https://leetcode.com/problems/wildcard-matching/) (Hard)
