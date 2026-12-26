# 907. Sum of Subarray Minimums

## A. Problem Overview

| Field | Details |
| --- | --- |
| **Problem #** | 907 |
| **Title** | Sum of Subarray Minimums |
| **Difficulty** | Medium |
| **Topics & Patterns** | Array, Dynamic Programming, Stack, Monotonic Stack |
| **LeetCode URL** | [https://leetcode.com/problems/sum-of-subarray-minimums/](https://leetcode.com/problems/sum-of-subarray-minimums/) |
| **C++ Solution** | [0907-sum-of-subarray-minimums.cpp](./0907-sum-of-subarray-minimums.cpp) |

## B. Understand the Problem

- **What is given?** An array of positive integers `arr`.
- **What do we need to find?** The sum of `min(b)` across every contiguous subarray `b` of `arr`, returned modulo `10^9 + 7`.
- **Conditions:**
  - Subarrays must be contiguous and non-empty (there are `n * (n + 1) / 2` subarrays total).
  - Duplicate values may appear in `arr` — every subarray's minimum must be counted **exactly once**.
  - Final answer can be large, so compute modulo `10^9 + 7`.
- **Expected output:** A single integer: `(sum of all subarray minimums) % (10^9 + 7)`.

### Constraints

- 1 <= arr.length <= 3 * 10^(4)
- 1 <= arr[i] <= 3 * 10^(4)

## C. Examples

**Example 1:**

- **Input:** `arr = [3,1,2,4]`
- **Output:** `17`
- **Explanation:** The 10 subarrays are `[3], [1], [2], [4], [3,1], [1,2], [2,4], [3,1,2], [1,2,4], [3,1,2,4]`. Their minimums are `3, 1, 2, 4, 1, 1, 2, 1, 1, 1`. Sum = `17`.

**Example 2:**

- **Input:** `arr = [11,81,94,43,3]`
- **Output:** `444`
- **Explanation:** Summing the minimum of all `5 * 6 / 2 = 15` contiguous subarrays gives `444`.

## D. Brute Force Approach

Enumerate every subarray `[i..j]` by fixing start `i`, maintaining a running minimum `currMin = min(currMin, arr[j])` as `j` moves right, and adding `currMin` modulo `10^9 + 7`.

- **Time Complexity:** `O(n^2)` — iterates over all `n * (n + 1) / 2` subarrays.
- **Space Complexity:** `O(1)`.
- **Why optimize?** With `n <= 3 * 10^4`, there are roughly `4.5 * 10^8` subarrays, which exceeds typical time limits. Instead of computing the minimum of each subarray, flip the question around!

## E. Optimized Approach

- **Main observation (Contribution Technique):** Instead of asking "what is the minimum of each subarray?", ask: **"for how many subarrays is `arr[i]` the minimum?"**
  - If `left[i]` is the number of choices for the subarray's **start** (including `i` itself) before hitting a blocking smaller element on the left, and `right[i]` is the number of choices for the subarray's **end** (including `i` itself) before hitting a blocking smaller element on the right, then `arr[i]` is the minimum of exactly **`left[i] * right[i]`** subarrays.
  - Its total contribution to the answer is `arr[i] * left[i] * right[i]`.
- **Critical tie-breaking rule (duplicates!):**
  - Suppose `arr = [2, 2]`. Which `2` should "own" the subarray `[2, 2]`? If both used strict `<`, both would claim `[2, 2]` (double counting!). If both used `<=`, neither would claim it (undercounting!).
  - Fix: make **one side non-strict** and the **other side strict**:
    - **Left pass (Previous Strictly Smaller):** pop while `arr[st.top()] >= arr[i]` -> stops only at an element strictly `< arr[i]`.
    - **Right pass (Next Smaller or Equal):** pop while `arr[st.top()] > arr[i]` -> stops at an element `<= arr[i]`.
  - This guarantees that in any subarray with duplicate minimums, the **rightmost** occurrence of the minimum uniquely owns that subarray!
- **Data structures:** Two integer arrays `left(n)`, `right(n)` and a monotonic increasing stack `stack<int> st`.
- **Beginner intuition:** Think of each element `arr[i]` as expanding its territory left and right until it hits a shorter neighbor (or equal neighbor on the right to break ties cleanly). Every subarray starting in its left territory and ending in its right territory belongs to `arr[i]`.

## F. Step-by-Step Dry Run

Input: `arr = [3, 1, 2, 4]` (`n = 4`).

### Pass 1: Compute `left[i]` (pop while `arr[st.top()] >= arr[i]`)

| `i` | `arr[i]` | Popped | `st.top()` after pop | `left[i]` | `st` after push |
| --- | --- | --- | --- | --- | --- |
| 0 | 3 | none | empty | `0 + 1 = 1` | `[0]` |
| 1 | 1 | `0` (`3 >= 1`) | empty | `1 + 1 = 2` | `[1]` |
| 2 | 2 | none (`1 < 2`) | `1` | `2 - 1 = 1` | `[1, 2]` |
| 3 | 4 | none (`2 < 4`) | `2` | `3 - 2 = 1` | `[1, 2, 3]` |

`left = [1, 2, 1, 1]`

### Pass 2: Compute `right[i]` (right-to-left, pop while `arr[st.top()] > arr[i]`)

| `i` | `arr[i]` | Popped | `st.top()` after pop | `right[i]` | `st` after push |
| --- | --- | --- | --- | --- | --- |
| 3 | 4 | none | empty | `4 - 3 = 1` | `[3]` |
| 2 | 2 | `3` (`4 > 2`) | empty | `4 - 2 = 2` | `[2]` |
| 1 | 1 | `2` (`2 > 1`) | empty | `4 - 1 = 3` | `[1]` |
| 0 | 3 | none (`1 <= 3`) | `1` | `1 - 0 = 1` | `[1, 0]` |

`right = [1, 3, 2, 1]`

### Pass 3: Sum Contributions

| `i` | `arr[i]` | `left[i]` | `right[i]` | Contribution `arr[i] * left[i] * right[i]` | Running `ans` |
| --- | --- | --- | --- | --- | --- |
| 0 | 3 | 1 | 1 | `3 * 1 * 1 = 3` | `3` |
| 1 | 1 | 2 | 3 | `1 * 2 * 3 = 6` | `9` |
| 2 | 2 | 1 | 2 | `2 * 1 * 2 = 4` | `13` |
| 3 | 4 | 1 | 1 | `4 * 1 * 1 = 4` | **`17`** |

Final returned value: **`17`**.

## G. Visual Explanation

```mermaid
flowchart TD
    A["Initialize left(n), right(n), stack st"] --> B["Left-to-Right Pass: pop >= arr[i]"]
    B --> C["left[i] = st.empty() ? i + 1 : i - st.top()"]
    C --> D["Clear stack st"]
    D --> E["Right-to-Left Pass: pop > arr[i]"]
    E --> F["right[i] = st.empty() ? n - i : st.top() - i"]
    F --> G["Sum (1LL * arr[i] * left[i] * right[i]) % MOD"]
    G --> H["Return ans"]
```

Asymmetric comparisons (`>=` on the left, `>` on the right) partition every subarray cleanly so duplicate minimums are counted exactly once.

## H. C++ Solution

```cpp
/*
 * Problem: 907. Sum of Subarray Minimums
 * Difficulty: Medium
 * Primary Topic: Stack and Queue
 * Approach: Monotonic stacks computing previous/next smaller spans per element
 * Time Complexity: O(n)
 * Space Complexity: O(n)
 * Link: https://leetcode.com/problems/sum-of-subarray-minimums/
 */

class Solution {
public:
    int sumSubarrayMins(vector<int>& arr) {
        const int MOD = 1e9 + 7;
        int n = arr.size();

        vector<int> left(n), right(n);
        stack<int> st;

        for (int i = 0; i < n; i++) {
            while (!st.empty() && arr[st.top()] >= arr[i]) {
                st.pop();
            }

            left[i] = st.empty() ? i + 1 : i - st.top();
            st.push(i);
        }

        while (!st.empty()) st.pop();

        for (int i = n - 1; i >= 0; i--) {
            while (!st.empty() && arr[st.top()] > arr[i]) {
                st.pop();
            }

            right[i] = st.empty() ? n - i : st.top() - i;
            st.push(i);
        }

        long long ans = 0;

        for (int i = 0; i < n; i++) {
            long long contribution = (1LL * arr[i] * left[i] * right[i]) % MOD;
            ans = (ans + contribution) % MOD;
        }

        return ans;
    }
};
```

### Code Walkthrough

- **Left pass:** `arr[st.top()] >= arr[i]` pops greater-or-equal elements, so the remaining `st.top()` is strictly smaller than `arr[i]`. Thus `left[i]` counts distance to the previous strictly smaller element.
- `while (!st.empty()) st.pop();` resets the same stack before reusing it for the right pass.
- **Right pass:** `arr[st.top()] > arr[i]` pops strictly greater elements, so the remaining `st.top()` is smaller-or-equal to `arr[i]`. Thus `right[i]` counts distance to the next smaller-or-equal element.
- `1LL * arr[i] * left[i] * right[i]` promotes multiplication to 64-bit `long long` before taking `% MOD`. Under constraints (`n, arr[i] <= 3 * 10^4`), the maximum product is `2.7 * 10^13`, well within `long long` (`~9.22 * 10^18`).
- Standalone compilation note: omits `#include <vector>` and `<stack>` (provided by LeetCode).

## I. Complexity Analysis

- **Time Complexity:** `O(n)` — two linear passes with a monotonic stack (each index pushed once and popped at most once per pass), plus one `O(n)` pass to sum contributions.
- **Space Complexity:** `O(n)` — for `left`, `right`, and `st`.

## J. Key Learnings

- **Main DSA concept:** Contribution technique + asymmetric monotonic stacks (Previous Strictly Less + Next Less-or-Equal).
- **Key observation:** Flip "aggregate per subarray" into "count how many subarrays each element dominates."
- **Common mistakes:**
  - Using `>=` on both passes (misses duplicate-minimum subarrays) or `>` on both passes (double-counts them).
  - Forgetting `1LL *` before multiplying `arr[i] * left[i] * right[i]` (32-bit `int` overflow!).
  - Forgetting `% MOD` inside the summation loop.
- **When to reuse this pattern:** Problems asking for the sum of min/max/range over all subarrays.
- **Similar problems:**
  - [Sum of Subarray Ranges](https://leetcode.com/problems/sum-of-subarray-ranges/) (Medium)
  - [Sum of Total Strength of Wizards](https://leetcode.com/problems/sum-of-total-strength-of-wizards/) (Hard)
