# 474. Ones and Zeroes

## A. Problem Overview

| Field | Details |
| :--- | :--- |
| **Problem Number** | 474 |
| **Title** | Ones and Zeroes |
| **Difficulty** | Medium |
| **Topics & Patterns** | Array, String, Dynamic Programming (2D 0/1 Knapsack) |
| **LeetCode URL** | [https://leetcode.com/problems/ones-and-zeroes/](https://leetcode.com/problems/ones-and-zeroes/) |
| **C++ Solution** | [0474-ones-and-zeroes.cpp](./0474-ones-and-zeroes.cpp) |

## B. Understand the Problem

- **What is given?**
  - An array `strs` of binary strings (only `'0'` and `'1'`).
  - Two integer budgets: `m` (max allowed `'0'`s) and `n` (max allowed `'1'`s).
- **What do we need to find?** The size (number of strings) of the **largest subset** of `strs` using **at most `m` zeroes** and **at most `n` ones** in total.
- **Constraints & rules:**
  - Each string can be picked **at most once** (subset, not multiset).
  - `1 <= strs.length <= 600`
  - `1 <= strs[i].length <= 100`
  - `strs[i]` consists only of `'0'` and `'1'`.
  - `1 <= m, n <= 100`
- **Expected output:** A single integer — maximum subset size.

## C. Examples

### Example 1

```text
Input: strs = ["10","0001","111001","1","0"], m = 5, n = 3
Output: 4
Explanation: The largest subset with at most 5 0's and 3 1's is {"10", "0001", "1", "0"}, so the answer is 4.
Other valid but smaller subsets include {"0001", "1"} and {"10", "1", "0"}.
{"111001"} is an invalid subset because it contains 4 1's, greater than the maximum of 3.
```

### Example 2

```text
Input: strs = ["10","0","1"], m = 1, n = 1
Output: 2
Explanation: The largest subset is {"0", "1"}, so the answer is 2.
```

**Why Example 2 gives 2:** `"10"` uses up the entire `(1, 1)` budget for just `1` string, whereas picking `"0"` and `"1"` separately uses the exact same `(1, 1)` budget for `2` strings.

## D. Brute Force Approach

For every string in `strs`, branch on two choices: **pick it** (if remaining zero/one budgets allow) or **skip it**. Return the largest count of picked strings.

- **Time Complexity:** `O(2^len)` — where `len = strs.length` (up to `600`).
- **Space Complexity:** `O(len)` — recursion depth.
- **Why optimize?** `2^600` is impossible, whereas the budget grid `(m + 1) × (n + 1)` has at most `101 × 101 = 10,201` states!

## E. Optimized Approach

### Main Observation (2D 0/1 Knapsack)

This is standard **0/1 Knapsack** with **two weights** instead of one:
- Each string `s` is an item with:
  - weight 1 = `zeros` (count of `'0'`s in `s`)
  - weight 2 = `ones` (count of `'1'`s in `s`)
  - value = `1` (picking it adds `1` string to the subset)
- Knapsack capacities = `(m, n)`.

Define `dp[i][j]` = *"maximum number of strings we can pick using at most `i` zeroes and at most `j` ones."*

For each string `s`, loop **both** `i` and `j` **backwards**:

```text
for i from m down to zeros:
    for j from n down to ones:
        dp[i][j] = max(dp[i][j], 1 + dp[i - zeros][j - ones])
```

### Why Loop Both Dimensions Backwards?

Just like 1D 0/1 Knapsack ([416. Partition Equal Subset Sum](../0416-partition-equal-subset-sum/)), iterating backwards guarantees `dp[i - zeros][j - ones]` comes from the **previous** string layer, preventing the same string from being counted more than once. That also compresses a 3D `dp[len][m+1][n+1]` table down to 2D `dp[m+1][n+1]`.

### Beginner Intuition

Think of a shop where you have two separate wallets: `m` zero-coins and `n` one-coins. Every string costs `(zeros, ones)` coins and gives you `1` item. Update your best-items table from the largest budgets down to the smallest so you never buy the exact same string twice.

## F. Step-by-Step Dry Run

Trace on **Example 1**: `strs = ["10", "0001", "111001", "1", "0"]`, `m = 5`, `n = 3`.

| String `s` | `(zeros, ones)` | Key `dp[i][j]` updates (rows `i = 0..5`, cols `j = 0..3`) | `dp[5][3]` |
| :--- | :--- | :--- | :--- |
| Init | — | All `0`s | `0` |
| `"10"` | `(1, 1)` | All cells with `i >= 1, j >= 1` become `1` | `1` |
| `"0001"` | `(3, 1)` | Cells with `i >= 4, j >= 2` update via `1 + dp[i-3][j-1] = 2` | `2` |
| `"111001"` | `(2, 4)` | `ones = 4 > n = 3` → inner `j` loop skipped completely | `2` |
| `"1"` | `(0, 1)` | Row `0`: `[0,1,1,1]`; rows `1..3`: `[0,1,2,2]`; rows `4..5`: `[0,1,2,3]` | `3` |
| `"0"` | `(1, 0)` | `dp[5][3] = max(3, 1 + dp[4][3]) = max(3, 1 + 3) = 4` | **`4`** |

Final `dp` table (after `"0"`):

| `i \ j` | `0` | `1` | `2` | `3` |
| :--- | :--- | :--- | :--- | :--- |
| `0` | `0` | `1` | `1` | `1` |
| `1` | `1` | `2` | `2` | `2` |
| `2` | `1` | `2` | `3` | `3` |
| `3` | `1` | `2` | `3` | `3` |
| `4` | `1` | `2` | `3` | `3` |
| `5` | `1` | `2` | `3` | **`4`** |

Return `dp[5][3] = 4` (corresponding to `{"10", "0001", "1", "0"}`).

## G. Visual Explanation

```mermaid
flowchart TD
    Init["dp[m+1][n+1] initialized to 0"] --> Outer["For each string s in strs"]
    Outer --> Count["Count zeros and ones in s"]
    Count --> RevI["For i = m DOWN TO zeros"]
    RevI --> RevJ["For j = n DOWN TO ones"]
    RevJ --> Trans["dp[i][j] = max(dp[i][j], 1 + dp[i - zeros][j - ones])"]
    Trans --> Ans["Return dp[m][n]"]
```

Both loops run strictly in reverse so every transition reads values from before the current string `s` was added.

## H. C++ Solution

```cpp
/*
 * Problem: 474. Ones and Zeroes
 * Difficulty: Medium
 * Primary Topic: Dynamic Programming
 * Approach: 2D 0/1 knapsack DP over zero and one budgets
 * Time Complexity: O(len * m * n)
 * Space Complexity: O(m * n)
 * Link: https://leetcode.com/problems/ones-and-zeroes/
 */

class Solution {
public:
    int findMaxForm(vector<string>& strs, int m, int n) {
        vector<vector<int>> dp(m + 1, vector<int>(n + 1, 0));

        for (string s : strs) {
            int zeros = 0, ones = 0;

            for (char c : s) {
                if (c == '0') zeros++;
                else ones++;
            }

            for (int i = m; i >= zeros; i--) {
                for (int j = n; j >= ones; j--) {
                    dp[i][j] = max(dp[i][j],
                                   1 + dp[i - zeros][j - ones]);
                }
            }
        }

        return dp[m][n];
    }
};
```

### Code Breakdown

- `vector<vector<int>> dp(m + 1, vector<int>(n + 1, 0));` allocates the 2D budget table; `0` means zero strings chosen so far.
- `for (string s : strs)` processes one binary string at a time. *(Minor note: `const string& s` avoids copying each string.)*
- Counting `zeros` and `ones` converts each string into a `(weight1, weight2)` cost pair.
- If `zeros > m` or `ones > n`, the corresponding loop condition (`i >= zeros` or `j >= ones`) is immediately false, cleanly skipping oversized strings.
- The reverse double loop updates `dp[i][j]` with the better of skipping vs. taking `s`.

## I. Complexity Analysis

- **Time Complexity:** `O(len * m * n + total_chars)` — for each of the `len` strings, counting characters takes `O(|s|)` and updating the 2D DP takes `O(m * n)`.
- **Space Complexity:** `O(m * n)` — only the compressed 2D `dp` table is stored (down from `O(len * m * n)`).

## J. Key Learnings

- **Main DSA Concept:** Multi-dimensional (2D) 0/1 Knapsack DP.
- **Key Observation:** Two independent capacity constraints simply add one extra dimension to the classic knapsack table — and backward iteration keeps the 0/1 "use at most once" rule intact.
- **Common Mistakes:**
  - Iterating `i` or `j` forwards (allows reusing the same string multiple times!).
  - Sorting greedily by shortest string length (fails when short strings waste one tight budget, e.g., `["000", "01", "11"]`, `m = 3, n = 2`).
- **When to Reuse This Pattern:** Knapsack problems with two resource constraints (e.g., weight + volume, zeros + ones, cost + time).
- **Similar Problems:**
  - [Count Subarrays With More Ones Than Zeros](https://leetcode.com/problems/count-subarrays-with-more-ones-than-zeros/) (Medium)
  - [Non-negative Integers without Consecutive Ones](https://leetcode.com/problems/non-negative-integers-without-consecutive-ones/) (Hard)
  - [All Divisions With the Highest Score of a Binary Array](https://leetcode.com/problems/all-divisions-with-the-highest-score-of-a-binary-array/) (Medium)
