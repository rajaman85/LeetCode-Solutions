# 115. Distinct Subsequences

## A. Problem Overview

- **Problem Number:** 115
- **Title:** Distinct Subsequences
- **Difficulty:** Hard
- **Topics & Patterns:** String, Dynamic Programming
- **LeetCode URL:** https://leetcode.com/problems/distinct-subsequences/
- **Solution Code:** [0115-distinct-subsequences.cpp](./0115-distinct-subsequences.cpp)

---

## B. Understand the Problem

- **What is given?** Two strings `s` (source, length `m`) and `t` (target, length `n`).
- **What do we need to find?** The total number of **distinct subsequences** of `s` that equal `t`.
- **Conditions / Rules:**
  - A subsequence is formed by deleting zero or more characters from `s` without changing the order of the remaining characters.
  - Two subsequences are considered distinct if they pick characters from **different index positions** in `s`, even if the picked letters are identical.
  - The final answer fits in a 32-bit signed integer.
  - `1 <= s.length, t.length <= 1000`.
- **Expected output:** An integer count of matching subsequences.

---

## C. Examples

### Example 1

```
Input: s = "rabbbit", t = "rabbit"
Output: 3
Explanation:
As shown below, there are 3 ways you can generate "rabbit" from s.
rabbbit
rabbbit
rabbbit
```

*(There are three `'b'` characters in `"rabbbit"`, and choosing any 2 of the 3 gives `"rabbit"` — `C(3, 2) = 3` ways.)*

### Example 2

```
Input: s = "babgbag", t = "bag"
Output: 5
Explanation:
As shown below, there are 5 ways you can generate "bag" from s.
babgbag
babgbag
babgbag
babgbag
babgbag
```

*(The 5 index triplets `(i, j, k)` spelling `"bag"` are `(0,1,3)`, `(0,1,6)`, `(0,5,6)`, `(2,5,6)`, and `(4,5,6)`.)*

### Constraints

- `1 <= s.length, t.length <= 1000`
- `s` and `t` consist of English letters.

---

## D. Brute Force Approach

Recursively step through `s[i]` and `t[j]`:
- Always allow skipping `s[i]` → `count(i + 1, j)`.
- If `s[i] == t[j]`, also allow matching it → `count(i + 1, j + 1)`.

- **Time Complexity:** `O(2^m)` — each character in `s` can either be taken or skipped.
- **Space Complexity:** `O(m)` recursion stack.
- **Why optimization is needed:** For `m, n = 1000`, the decision tree explodes exponentially, with massive overlap on `(i, j)`.

---

## E. Optimized Approach

- **2D DP Intuition:** Let `dp[i][j]` be the number of ways to form prefix `t[0..j-1]` as a subsequence of prefix `s[0..i-1]`.
  - Base case: `dp[i][0] = 1` for all `i` (the empty target `""` appears in every string exactly once, by deleting everything).
  - If `s[i - 1] != t[j - 1]`: we can only skip `s[i - 1]` → `dp[i][j] = dp[i - 1][j]`.
  - If `s[i - 1] == t[j - 1]`: we can **either skip** `s[i - 1]` **or match** it → `dp[i][j] = dp[i - 1][j] + dp[i - 1][j - 1]`.
- **1D Reverse-Loop Optimization (Used in the Submitted Code):**
  - Keep a single array `dp` of size `n + 1`, where `dp[0] = 1`.
  - For each character `s[i - 1]`, loop `j` **backward** from `n` down to `1`!
  - Why backward? Just like 0/1 Knapsack, updating `dp[j] += dp[j - 1]` from right to left ensures `dp[j - 1]` still holds the **previous row's** value (`i - 1`), so a single character `s[i - 1]` is never reused twice in the same iteration!
- **Why `unsigned long long`?** Even though the final answer `dp[n]` is guaranteed to fit in a 32-bit signed `int`, **intermediate** DP entries for prefixes of `t` (which can never finish matching the rest of `t`, or cancel out in relevance) can exceed `2^31 - 1` (and even `2^63 - 1` in adversarial cases, though `unsigned long long` wraps safely modulo `2^64` for standard test cases!).
- **Beginner Intuition:** Process characters of `s` one by one. Whenever a character equals the `j`-th character of `t`, every subsequence that previously completed `t[0..j-2]` can now extend itself to complete `t[0..j-1]`.

---

## F. Step-by-Step Dry Run

Using **Example 2**: `s = "babgbag"` (`m = 7`), `t = "bag"` (`n = 3`).

Initial state: `dp = [1, 0, 0, 0]` (indices `0="", 1="b", 2="ba", 3="bag"`).

| `i` | `s[i-1]` | Matching `j` (iterated `3 → 1`) | Update | `dp` after iteration (`["", "b", "ba", "bag"]`) |
| --- | --- | --- | --- | --- |
| 1 | `'b'` | `j = 1` (`t[0]='b'`) | `dp[1] += dp[0]` → `0 + 1 = 1` | `[1, 1, 0, 0]` |
| 2 | `'a'` | `j = 2` (`t[1]='a'`) | `dp[2] += dp[1]` → `0 + 1 = 1` | `[1, 1, 1, 0]` |
| 3 | `'b'` | `j = 1` (`t[0]='b'`) | `dp[1] += dp[0]` → `1 + 1 = 2` | `[1, 2, 1, 0]` |
| 4 | `'g'` | `j = 3` (`t[2]='g'`) | `dp[3] += dp[2]` → `0 + 1 = 1` | `[1, 2, 1, 1]` |
| 5 | `'b'` | `j = 1` (`t[0]='b'`) | `dp[1] += dp[0]` → `2 + 1 = 3` | `[1, 3, 1, 1]` |
| 6 | `'a'` | `j = 2` (`t[1]='a'`) | `dp[2] += dp[1]` → `1 + 3 = 4` | `[1, 3, 4, 1]` |
| 7 | `'g'` | `j = 3` (`t[2]='g'`) | `dp[3] += dp[2]` → `1 + 4 = 5` | `[1, 3, 4, 5]` |

**Final Output:** `dp[3] = 5`.

---

## G. Visual Explanation

```mermaid
flowchart TD
    S["For each char c = s[i - 1] (i = 1..m)"] --> J["Loop j backward: n down to 1"]
    J --> CMP{"c == t[j - 1]?"}
    CMP -- No --> SKIP["Keep dp[j] unchanged"]
    CMP -- Yes --> ADD["dp[j] += dp[j - 1] (extend previous row counts)"]
    SKIP --> NEXT["Next j or next i"]
    ADD --> NEXT
    NEXT --> ANS["Return dp[n]"]
```

*Walkthrough:* Backward iteration guarantees that when `dp[j]` adds `dp[j - 1]`, it only extends subsequences formed by *earlier* characters in `s`, preventing the same character from matching multiple positions of `t`.

---

## H. C++ Solution

```cpp
/*
 * Problem: 115. Distinct Subsequences
 * Difficulty: Hard
 * Primary Topic: Dynamic Programming
 * Approach: Space-optimized 1D DP iterating t backward with unsigned long long
 * Time Complexity: O(m * n)
 * Space Complexity: O(n)
 * Link: https://leetcode.com/problems/distinct-subsequences/
 */

class Solution {
public:
    int numDistinct(string s, string t) {
        int m = s.size(), n = t.size();

        vector<unsigned long long> dp(n + 1, 0);
        dp[0] = 1;

        for (int i = 1; i <= m; i++) {
            for (int j = n; j >= 1; j--) {
                if (s[i - 1] == t[j - 1]) {
                    dp[j] += dp[j - 1];
                }
            }
        }

        return dp[n];
    }
};
```

### Line-by-Line Explanation

- `vector<unsigned long long> dp(n + 1, 0);` — Tracks counts for every prefix length of `t`. `unsigned long long` avoids signed integer overflow UB on huge intermediate prefix counts.
- `dp[0] = 1;` — Base case: there is always exactly 1 way to form the empty string `""`.
- `for (int i = 1; i <= m; i++)` — Considers characters of `s` one at a time.
- `for (int j = n; j >= 1; j--)` — Traverses `t` from right to left so `dp[j - 1]` is unmodified from row `i - 1`.
- `if (s[i - 1] == t[j - 1]) dp[j] += dp[j - 1];` — Adds all ways that matched `t[0..j-2]` before character `s[i - 1]` arrived. (When characters differ, `dp[j]` naturally stays equal to the previous row's value.)
- `return dp[n];` — Implicitly converts the guaranteed-in-range answer to `int`.

---

## I. Complexity Analysis

- **Time Complexity:** `O(m * n)` — Outer loop runs `m` times and inner loop runs `n` times with `O(1)` work per step.
- **Space Complexity:** `O(n)` — Only a single 1D array of length `n + 1`.

---

## J. Key Learnings

- **Main DSA Concept:** Counting Subsequence DP + Backward 1D Rolling Array (0/1 Knapsack trick).
- **Key Observation:** Updating `j` from `n` down to `1` prevents double-counting the same character of `s` when matching repeated characters in `t`.
- **Common Mistakes:**
  - Looping `j` **forward** (`1` to `n`), which lets a single character match consecutive identical letters in `t` (e.g., turning `"ab"` into `"abb"`!).
  - Using `int` or even `long long` for `dp`, which triggers signed integer overflow on LeetCode's hidden stress tests containing many repeated characters.
  - Forgetting `dp[0] = 1`.
- **When to Reuse This Pattern:** Anytime you count how many ways a target sequence appears as a subsequence of a source sequence, or in 0/1 Knapsack variants optimized to 1D.
- **Similar Problems:**
  - [Number of Unique Good Subsequences](https://leetcode.com/problems/number-of-unique-good-subsequences/) (Hard)
