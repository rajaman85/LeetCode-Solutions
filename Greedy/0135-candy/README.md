## A. Problem Overview

| Field | Details |
| :--- | :--- |
| **Problem Number** | 135 |
| **Title** | Candy |
| **Difficulty** | Hard |
| **Topics & Patterns** | Array, Greedy |
| **LeetCode URL** | [Candy](https://leetcode.com/problems/candy/) |
| **C++ Solution** | [0135-candy.cpp](./0135-candy.cpp) |
| **Interactive Visualization** | [Open interactive visualization](./visualization.html) |

## B. Understand the Problem

- **What is given?** An integer array `ratings` of length `n`, where `ratings[i]` is the rating of the `i`-th child standing in a line.
- **What to find?** The **minimum total number of candies** you must hand out.
- **Conditions:**
  1. Every child gets **at least 1 candy**.
  2. Any child with a **strictly higher rating** than an immediate neighbor (left `i - 1` or right `i + 1`) must receive **strictly more candies** than that neighbor.
  3. Neighbors with **equal ratings** have no ordering restriction between them — one can get fewer candies than the other (down to 1).
- **Expected output:** An integer equal to the minimum sum of candies across all `n` children.

## C. Examples

Official examples from LeetCode:

**Example 1:**

```
Input: ratings = [1,0,2]
Output: 5
Explanation: You can allocate to the first, second and third child with 2, 1, 2 candies respectively.
```

**Example 2:**

```
Input: ratings = [1,2,2]
Output: 4
Explanation: You can allocate to the first, second and third child with 1, 2, 1 candies respectively.
The third child gets 1 candy because it satisfies the above two conditions.
```

**Constraints:**

- `1 <= n == ratings.length <= 5 * 10^(4)`
- `0 <= ratings[i] <= 5 * 10^(4)`

## D. Brute Force Approach

1. Initialize `candies[i] = 1` for every child.
2. Repeatedly scan the entire array:
   - If `ratings[i] > ratings[i - 1]` and `candies[i] <= candies[i - 1]`, set `candies[i] = candies[i - 1] + 1`.
   - If `ratings[i] > ratings[i + 1]` and `candies[i] <= candies[i + 1]`, set `candies[i] = candies[i + 1] + 1`.
3. Stop when a full pass makes zero changes, then return the sum.
4. **Complexity:** In a strictly decreasing array `[n, n-1, ..., 1]`, each sweep only fixes one element per step, leading to **`O(n^2)` time** and `O(n)` space.
5. **Why optimization is needed:** With `n <= 5 * 10^4`, `O(n^2)` takes up to `2.5 * 10^9` steps and times out.

## E. Optimized Approach

- **Main observation:** A child's candy count depends on **two independent directional constraints**:
  1. **Left-neighbor rule:** If `ratings[i] > ratings[i - 1]`, then `candies[i] > candies[i - 1]`.
  2. **Right-neighbor rule:** If `ratings[i] > ratings[i + 1]`, then `candies[i] > candies[i + 1]`.
  Instead of fighting both rules simultaneously, satisfy them in **two separate linear passes**:
  - **Pass 1 (Left → Right):** Start every child with `1` candy. For `i` from `1` to `n - 1`, if `ratings[i] > ratings[i - 1]`, set `candies[i] = candies[i - 1] + 1`.
  - **Pass 2 (Right → Left):** For `i` from `n - 2` down to `0`, if `ratings[i] > ratings[i + 1]`, set `candies[i] = max(candies[i], candies[i + 1] + 1)`.
- **Why `max(...)` in Pass 2 is crucial:** Taking the maximum guarantees we **never break** the left-neighbor rule established in Pass 1 while keeping the value as small as possible to satisfy the right-neighbor rule.
- **Note on textbook alternative:** There is also a famous **O(1) space** one-pass slope-counting solution that tracks lengths of ascending and descending runs (`up`, `down`, `peak`). The two-pass greedy array used here is far easier to verify, less error-prone, and runs in optimal linear `O(n)` time.
- **Beginner intuition:** Think of standing in line and looking only left first to climb uphill slopes (`+1` per step). Then look only right to climb downhill slopes from the back (`+1` per step). At any peak, you simply keep whichever uphill count is taller.

## F. Step-by-Step Dry Run

**Trace 1 — Example 1: `ratings = [1, 0, 2]`**

| Phase | Index `i` | Comparison | Action | `candies` array |
| :--- | :---: | :--- | :--- | :---: |
| Init | — | All children >= 1 | Fill with `1` | `[1, 1, 1]` |
| Pass 1 (L→R) | `1` | `ratings[1]=0 > ratings[0]=1`? No | Keep `1` | `[1, 1, 1]` |
| Pass 1 (L→R) | `2` | `ratings[2]=2 > ratings[1]=0`? Yes | `candies[2] = candies[1] + 1 = 2` | `[1, 1, 2]` |
| Pass 2 (R→L) | `1` | `ratings[1]=0 > ratings[2]=2`? No | Keep `1` | `[1, 1, 2]` |
| Pass 2 (R→L) | `0` | `ratings[0]=1 > ratings[1]=0`? Yes | `candies[0] = max(1, candies[1] + 1) = 2` | `[2, 1, 2]` |
| Sum | — | `2 + 1 + 2` | Return `5` | `[2, 1, 2]` |

**Trace 2 — Example 2: `ratings = [1, 2, 2]`**

| Phase | Index `i` | Comparison | Action | `candies` array |
| :--- | :---: | :--- | :--- | :---: |
| Init | — | All children >= 1 | Fill with `1` | `[1, 1, 1]` |
| Pass 1 (L→R) | `1` | `2 > 1`? Yes | `candies[1] = 2` | `[1, 2, 1]` |
| Pass 1 (L→R) | `2` | `2 > 2`? No | Keep `1` | `[1, 2, 1]` |
| Pass 2 (R→L) | `1` | `2 > 2`? No | Keep `2` | `[1, 2, 1]` |
| Pass 2 (R→L) | `0` | `1 > 2`? No | Keep `1` | `[1, 2, 1]` |
| Sum | — | `1 + 2 + 1` | Return `4` | `[1, 2, 1]` |

## G. Visual Explanation

[Open interactive visualization](./visualization.html)

```mermaid
flowchart TD
    A["Initialize candies[0..n-1] = 1"] --> B["Pass 1: i from 1 to n - 1"]
    B --> C{"ratings[i] > ratings[i - 1]?"}
    C -- "Yes" --> D["candies[i] = candies[i - 1] + 1"]
    C -- "No" --> E["Leave candies[i] unchanged"]
    D --> F["Pass 2: i from n - 2 down to 0"]
    E --> F
    F --> G{"ratings[i] > ratings[i + 1]?"}
    G -- "Yes" --> H["candies[i] = max(candies[i], candies[i + 1] + 1)"]
    G -- "No" --> I["Leave candies[i] unchanged"]
    H --> J["Return sum of candies"]
    I --> J
```

Decomposing a bidirectional neighbor constraint into a left-to-right pass followed by a right-to-left `max` merge guarantees every child gets the minimum valid count.

## H. C++ Solution

```cpp
/*
 * Problem: 135. Candy
 * Difficulty: Hard
 * Primary Topic: Greedy
 * Approach: Two-pass greedy sweep (left-to-right then right-to-left)
 * Time Complexity: O(n)
 * Space Complexity: O(n)
 * Link: https://leetcode.com/problems/candy/
 */

class Solution {
public:
    int candy(vector<int>& ratings) {
        int n = ratings.size();

        vector<int> candies(n, 1);

        for (int i = 1; i < n; i++) {
            if (ratings[i] > ratings[i - 1]) {
                candies[i] = candies[i - 1] + 1;
            }
        }

        for (int i = n - 2; i >= 0; i--) {
            if (ratings[i] > ratings[i + 1]) {
                candies[i] = max(candies[i], candies[i + 1] + 1);
            }
        }

        return accumulate(candies.begin(), candies.end(), 0);
    }
};
```

**Line-by-line breakdown:**

- `vector<int> candies(n, 1);`: Satisfies the base rule that every child gets at least 1 candy.
- First `for` loop (`i = 1` to `n - 1`): Fixes all ascending left-to-right neighbor constraints.
- Second `for` loop (`i = n - 2` down to `0`): Fixes all descending right-to-left neighbor constraints using `max(...)` so previously satisfied left constraints are never shrunk.
- `accumulate(candies.begin(), candies.end(), 0);`: Sums the final array. (With `n <= 5 * 10^4`, the worst-case sum is `n*(n+1)/2 = ~1.25 * 10^9`, which still fits inside a signed 32-bit `int` whose max is `2,147,483,647`!)

## I. Complexity Analysis

- **Time Complexity: `O(n)`**
  We make three linear passes over the array of size `n`: left-to-right sweep, right-to-left sweep, and `accumulate`.
- **Space Complexity: `O(n)`**
  We store the `candies` vector of size `n`. (As noted in Section E, a slope-counting alternative reduces space to `O(1)`.)

## J. Key Learnings

- **Main DSA concept:** Two-pass greedy sweep for coupled left/right constraints.
- **Key observation:** Any time an element depends on both its left and right neighbors, try solving the left constraint in a forward pass and the right constraint in a backward pass, merging with `max` (or `min`).
- **Common mistakes:**
  - Overwriting `candies[i] = candies[i + 1] + 1` in the second pass without `max(...)`, which breaks peaks where the left slope was steeper than the right slope.
  - Using `>=` instead of `>` for equal ratings (giving extra candies unnecessarily).
- **When to reuse this pattern:** Product of Array Except Self (prefix + suffix passes), Trapping Rain Water (prefix max + suffix max), and peak/valley greedy allocations.
- **Similar problems:**
  - [Minimize Maximum Value in a Grid](https://leetcode.com/problems/minimize-maximum-value-in-a-grid/) (Hard)
  - [Minimum Number of Operations to Satisfy Conditions](https://leetcode.com/problems/minimum-number-of-operations-to-satisfy-conditions/) (Medium)
  - [Check if Grid Satisfies Conditions](https://leetcode.com/problems/check-if-grid-satisfies-conditions/) (Easy)
