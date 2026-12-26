# 1143. Longest Common Subsequence

## A. Problem Overview

| Field | Details |
| :--- | :--- |
| **Problem #** | 1143 |
| **Title** | Longest Common Subsequence |
| **Difficulty** | Medium |
| **Topics & Patterns** | String, Dynamic Programming, Longest Common Subsequence, Space Optimization |
| **LeetCode URL** | [Longest Common Subsequence](https://leetcode.com/problems/longest-common-subsequence/) |
| **C++ Solution** | [1143-longest-common-subsequence.cpp](./1143-longest-common-subsequence.cpp) |
| **Interactive Visualization** | [Open interactive visualization](./visualization.html) |

---

## B. Understand the Problem

- **What is given?** Two strings `text1` and `text2` consisting of lowercase English letters (`1 <= length <= 1000`).
- **What to find?** The length of the **longest common subsequence (LCS)** shared by both strings (or `0` if none exists).
- **Conditions:**
  - A subsequence is obtained by deleting some (or zero) characters **without changing the relative order** of the remaining characters.
  - Characters do not need to appear consecutively.
- **Expected output:** A single integer giving the length of the LCS.

---

## C. Examples

### Example 1
```text
Input: text1 = "abcde", text2 = "ace"
Output: 3
Explanation: The longest common subsequence is "ace" and its length is 3.
```

### Example 2
```text
Input: text1 = "abc", text2 = "abc"
Output: 3
Explanation: The longest common subsequence is "abc" and its length is 3.
```

### Example 3
```text
Input: text1 = "abc", text2 = "def"
Output: 0
Explanation: There is no such common subsequence, so the result is 0.
```

### Constraints
- `1 <= text1.length, text2.length <= 1000`
- `text1` and `text2` consist of only lowercase English characters.

---

## D. Brute Force Approach

1. Generate all $2^m$ subsequences of `text1` (where `m = text1.length`).
2. For each subsequence, check in $O(n)$ time (with two pointers) whether it is also a subsequence of `text2`.
3. Keep track of the longest matching subsequence found.

- **Time Complexity:** $O(n \cdot 2^m)$
- **Space Complexity:** $O(m)$
- **Why optimization is needed:** With strings up to length `1000`, $2^{1000}$ is impossible to enumerate. Notice that comparing prefixes `text1[0..i-1]` and `text2[0..j-1]` creates heavily overlapping subproblems.

---

## E. Optimized Approach

- **Main Observation (2D Prefix DP):**
  Define `dp[i][j]` as the LCS length of the first `i` characters of `text1` and the first `j` characters of `text2`.
  - Base case: `dp[0][j] = 0` and `dp[i][0] = 0` (empty string shares nothing with any string).
  - Transition for `i >= 1, j >= 1`:
    - If `text1[i - 1] == text2[j - 1]`: both characters match, so extend the diagonal:
      `dp[i][j] = dp[i - 1][j - 1] + 1`
    - Otherwise: skip one character from either string and take the best:
      `dp[i][j] = max(dp[i - 1][j], dp[i][j - 1])`
- **Space Optimization to 1D:**
  Each row `i` depends only on row `i - 1` and the cell immediately to the left (`dp[j - 1]`).
  - Maintain one 1D array `dp` of size `n + 1` initialized to `0`.
  - Save `temp = dp[j]` (the old `dp[i - 1][j]` from the previous row) before overwriting `dp[j]`.
  - Keep `prev` equal to the old `dp[i - 1][j - 1]` (the top-left diagonal).
  - Reset `prev = 0` at the start of every row `i` (representing `dp[i - 1][0] = 0`).
- **Data Structures:** A single `vector<int> dp(n + 1, 0)` and two scalar integers `prev` and `temp`.
- **Minor Note on Space:** Swapping `text1` and `text2` when `m < n` would reduce space from $O(n)$ to $O(\min(m, n))$.

---

## F. Step-by-Step Dry Run

Trace on **Example 1**: `text1 = "abcde"` (`m = 5`), `text2 = "ace"` (`n = 3`).
Initial `dp = [0, 0, 0, 0]`.

| `i` | `text1[i-1]` | `j` | `text2[j-1]` | `prev` (in) | `temp = dp[j]` | Match? | New `dp[j]` | `prev` (out) | `dp[0..3]` |
| :---: | :---: | :---: | :---: | :---: | :---: | :---: | :--- | :---: | :--- |
| 1 | `'a'` | 1 | `'a'` | 0 | 0 | Yes | `0 + 1 = 1` | 0 | `[0, 1, 0, 0]` |
| 1 | `'a'` | 2 | `'c'` | 0 | 0 | No | `max(0, 1) = 1` | 0 | `[0, 1, 1, 0]` |
| 1 | `'a'` | 3 | `'e'` | 0 | 0 | No | `max(0, 1) = 1` | 0 | `[0, 1, 1, 1]` |
| 2 | `'b'` | 1 | `'a'` | 0 | 1 | No | `max(1, 0) = 1` | 1 | `[0, 1, 1, 1]` |
| 2 | `'b'` | 2 | `'c'` | 1 | 1 | No | `max(1, 1) = 1` | 1 | `[0, 1, 1, 1]` |
| 2 | `'b'` | 3 | `'e'` | 1 | 1 | No | `max(1, 1) = 1` | 1 | `[0, 1, 1, 1]` |
| 3 | `'c'` | 1 | `'a'` | 0 | 1 | No | `max(1, 0) = 1` | 1 | `[0, 1, 1, 1]` |
| 3 | `'c'` | 2 | `'c'` | 1 | 1 | Yes | `1 + 1 = 2` | 1 | `[0, 1, 2, 1]` |
| 3 | `'c'` | 3 | `'e'` | 1 | 1 | No | `max(1, 2) = 2` | 1 | `[0, 1, 2, 2]` |
| 4 | `'d'` | 1 | `'a'` | 0 | 1 | No | `max(1, 0) = 1` | 1 | `[0, 1, 2, 2]` |
| 4 | `'d'` | 2 | `'c'` | 1 | 2 | No | `max(2, 1) = 2` | 2 | `[0, 1, 2, 2]` |
| 4 | `'d'` | 3 | `'e'` | 2 | 2 | No | `max(2, 2) = 2` | 2 | `[0, 1, 2, 2]` |
| 5 | `'e'` | 1 | `'a'` | 0 | 1 | No | `max(1, 0) = 1` | 1 | `[0, 1, 2, 2]` |
| 5 | `'e'` | 2 | `'c'` | 1 | 2 | No | `max(2, 1) = 2` | 2 | `[0, 1, 2, 2]` |
| 5 | `'e'` | 3 | `'e'` | 2 | 2 | Yes | `2 + 1 = 3` | 2 | `[0, 1, 2, 3]` |

- Final answer: `dp[n] = dp[3] = 3` (matching `"ace"`).

---

## G. Visual Explanation

[Open interactive visualization](./visualization.html)

```mermaid
flowchart TD
    A["Initialize dp[0..n] = 0"] --> B["Loop i from 1 to m"]
    B --> C["Set prev = 0 (top-left diagonal)"]
    C --> D["Loop j from 1 to n"]
    D --> E["Save temp = dp[j] (top cell)"]
    E --> F{"text1[i - 1] == text2[j - 1]?"}
    F -->|Yes| G["dp[j] = prev + 1"]
    F -->|No| H["dp[j] = max(dp[j], dp[j - 1])"]
    G --> I["prev = temp"]
    H --> I
    I --> D
    D -->|"j finished"| B
    B -->|"i finished"| J["Return dp[n]"]
```

**Walkthrough:** Notice how structurally identical this is to Problem 516's rolling-row pattern. One 1D array holds the previous row, `temp` captures the cell directly above before overwrite, and `prev` carries the diagonal across each inner iteration.

---

## H. C++ Solution

```cpp
/*
 * Problem: 1143. Longest Common Subsequence
 * Difficulty: Medium
 * Primary Topic: Dynamic Programming
 * Approach: Space-optimized 1D bottom-up LCS DP
 * Time Complexity: O(m * n)
 * Space Complexity: O(n)
 * Link: https://leetcode.com/problems/longest-common-subsequence/
 */

class Solution {
public:
    int longestCommonSubsequence(string text1, string text2) {
        int m = text1.size(), n = text2.size();

        vector<int> dp(n + 1, 0);

        for (int i = 1; i <= m; i++) {
            int prev = 0;

            for (int j = 1; j <= n; j++) {
                int temp = dp[j];

                if (text1[i - 1] == text2[j - 1])
                    dp[j] = prev + 1;
                else
                    dp[j] = max(dp[j], dp[j - 1]);

                prev = temp;
            }
        }

        return dp[n];
    }
};
```

### Code Breakdown
- **`vector<int> dp(n + 1, 0);`** — Initializes row 0 (empty `text1` prefix) with all zeros. Index `0` stays `0` throughout to represent the empty `text2` prefix.
- **`int prev = 0;`** — Holds `dp[i - 1][j - 1]`; at `j = 1`, that is `dp[i - 1][0] = 0`.
- **`int temp = dp[j];`** — Stores the old `dp[i - 1][j]` before modifying `dp[j]`, so it becomes `prev` for the next column `j + 1`.
- **`if (text1[i - 1] == text2[j - 1]) dp[j] = prev + 1;`** — Matching characters extend the LCS of the two shorter prefixes.
- **`else dp[j] = max(dp[j], dp[j - 1]);`** — Non-matching characters keep the longer LCS from skipping either `text1[i - 1]` (above: `dp[j]`) or `text2[j - 1]` (left: `dp[j - 1]`).
- **`return dp[n];`** — Holds the LCS length for the complete strings.

---

## I. Complexity Analysis

- **Time Complexity: $O(m \cdot n)$**
  Two nested loops compute `m * n` transitions in $O(1)$ time each.
- **Space Complexity: $O(n)$**
  Uses a single `dp` array of length `n + 1` plus scalar variables. (Swapping the strings if `m < n` can tighten this to $O(\min(m, n))$.)

---

## J. Key Learnings

- **Main DSA Concept:** 2D String Prefix DP compressed to 1D with a diagonal `prev` register.
- **Key Observation:** Saving `temp = dp[j]` before modifying `dp[j]` eliminates the entire second row while keeping the transition identical to the 2D table.
- **Common Mistakes:**
  - Using `dp[j - 1] + 1` instead of `prev + 1` when characters match (which allows reusing the same character multiple times!).
  - Indexing `text1[i]` instead of `text1[i - 1]` (off-by-one error).
  - Forgetting to reset `prev = 0` at the beginning of each outer row `i`.
- **When to Reuse This Pattern:** Edit Distance, Delete Operation for Two Strings, Shortest Common Supersequence, Longest Palindromic Subsequence, and any two-sequence alignment DP.
- **Similar Problems:**
  - [Longest Palindromic Subsequence](https://leetcode.com/problems/longest-palindromic-subsequence/) (Medium)
  - [Delete Operation for Two Strings](https://leetcode.com/problems/delete-operation-for-two-strings/) (Medium)
  - [Shortest Common Supersequence](https://leetcode.com/problems/shortest-common-supersequence/) (Hard)
  - [Maximize Number of Subsequences in a String](https://leetcode.com/problems/maximize-number-of-subsequences-in-a-string/) (Medium)
