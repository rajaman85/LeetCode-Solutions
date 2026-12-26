# 2104. Sum of Subarray Ranges

## A. Problem Overview

| Field | Details |
| --- | --- |
| **Problem #** | 2104 |
| **Title** | Sum of Subarray Ranges |
| **Difficulty** | Medium |
| **Topics & Patterns** | Array, Stack, Monotonic Stack |
| **LeetCode URL** | [https://leetcode.com/problems/sum-of-subarray-ranges/](https://leetcode.com/problems/sum-of-subarray-ranges/) |
| **C++ Solution** | [2104-sum-of-subarray-ranges.cpp](./2104-sum-of-subarray-ranges.cpp) |

## B. Understand the Problem

- **What is given?** An integer array `nums` (may contain negative numbers and duplicates).
- **What do we need to find?** The sum of `(max(b) - min(b))` over every contiguous non-empty subarray `b` of `nums`.
- **Conditions:**
  - Single-element subarrays have `max - min = 0`.
  - No modulo is applied here, and the answer fits in a 64-bit signed integer (`long long`).
  - Follow-up asks for an `O(n)` solution.
- **Expected output:** A `long long` integer equal to the total sum of all subarray ranges.

### Constraints

- 1 <= nums.length <= 1000
- -10^(9) <= nums[i] <= 10^(9)

## C. Examples

**Example 1:**

- **Input:** `nums = [1,2,3]`
- **Output:** `4`
- **Explanation:** The 6 subarrays and their ranges are: `[1] -> 0`, `[2] -> 0`, `[3] -> 0`, `[1,2] -> 2-1 = 1`, `[2,3] -> 3-2 = 1`, `[1,2,3] -> 3-1 = 2`. Sum = `0+0+0+1+1+2 = 4`.

**Example 2:**

- **Input:** `nums = [1,3,3]`
- **Output:** `4`
- **Explanation:** The 6 subarrays and their ranges are: `[1] -> 0`, `[3] -> 0`, `[3] -> 0`, `[1,3] -> 2`, `[3,3] -> 0`, `[1,3,3] -> 2`. Sum = `4`.

**Example 3:**

- **Input:** `nums = [4,-2,-3,4,1]`
- **Output:** `59`
- **Explanation:** Summing `max - min` across all `5 * 6 / 2 = 15` subarrays yields `59`.

## D. Brute Force Approach

For every starting index `i`, maintain running `mn = nums[i]` and `mx = nums[i]`, expand `j` from `i` to `n - 1`, update `mn`/`mx`, and add `(mx - mn)` to a `long long` sum.

- **Time Complexity:** `O(n^2)`.
- **Space Complexity:** `O(1)`.
- **Why optimize?** Although `O(n^2)` actually passes for `n <= 1000`, the problem's follow-up specifically asks for **`O(n)` time** — and the algebraic split makes it a classic monotonic-stack extension of LeetCode 907 (Sum of Subarray Minimums).

## E. Optimized Approach

- **Main observation (Linearity of Summation):**
  `sum(max(b) - min(b)) = sum(max(b)) - sum(min(b))`
  So the problem splits cleanly into **two copies of the contribution technique**:
  1. Compute `maxSum` = sum of subarray maximums.
  2. Compute `minSum` = sum of subarray minimums (identical to [907. Sum of Subarray Minimums](../0907-sum-of-subarray-minimums/README.md)).
  3. Return `maxSum - minSum`.
- **Data structures:** Two span arrays `left(n)` and `right(n)` (reused between the max and min phases) and a single `stack<int> st`.
- **Asymmetric tie-breaking (crucial for duplicates like `[1, 3, 3]`):**
  - **For `maxSum`:**
    - Left pass (previous strictly greater): pop while `nums[st.top()] <= nums[i]`.
    - Right pass (next greater-or-equal): pop while `nums[st.top()] < nums[i]`.
  - **For `minSum`:**
    - Left pass (previous strictly smaller): pop while `nums[st.top()] >= nums[i]`.
    - Right pass (next smaller-or-equal): pop while `nums[st.top()] > nums[i]`.
  - In both cases, making the left side non-strict pop (`<=` / `>=`) and the right side strict pop (`<` / `>`) ensures that duplicate extrema are uniquely assigned to their **rightmost** occurrence.
- **Beginner intuition:** You already know how to compute `sum(min(b))` in `O(n)`. Flipping the inequality signs gives `sum(max(b))` in `O(n)`. Subtract the two and you're done!

## F. Step-by-Step Dry Run

Input: `nums = [1, 3, 3]` (`n = 3`) — highlights duplicate tie-breaking!

### Phase 1: `maxSum` (Subarray Maximums)

| `i` | `nums[i]` | `left` (pop `<=`) | `right` (pop `<`) | Contribution `nums[i] * left * right` |
| --- | --- | --- | --- | --- |
| 0 | 1 | `1` (empty stack) | `1` (stopped by idx `1`) | `1 * 1 * 1 = 1` |
| 1 | 3 | `2` (popped idx `0`) | `1` (stopped by equal idx `2`) | `3 * 2 * 1 = 6` |
| 2 | 3 | `3` (popped idx `1`) | `1` (empty stack) | `3 * 3 * 1 = 9` |

`maxSum = 1 + 6 + 9 = 16`.

*(Notice how `[3, 3]` and `[1, 3, 3]` are claimed only by index `2`, never double-counted by index `1`!)*

### Phase 2: `minSum` (Subarray Minimums)

| `i` | `nums[i]` | `left` (pop `>=`) | `right` (pop `>`) | Contribution `nums[i] * left * right` |
| --- | --- | --- | --- | --- |
| 0 | 1 | `1` (empty stack) | `3` (popped idx `1, 2`) | `1 * 1 * 3 = 3` |
| 1 | 3 | `1` (stopped by idx `0`) | `1` (stopped by equal idx `2`) | `3 * 1 * 1 = 3` |
| 2 | 3 | `2` (popped idx `1`, stopped by `0`) | `1` (empty stack) | `3 * 2 * 1 = 6` |

`minSum = 3 + 3 + 6 = 12`.

### Final Result

`maxSum - minSum = 16 - 12 =` **`4`**.

## G. Visual Explanation

```mermaid
flowchart TD
    A["Input nums of size n"] --> B["Phase 1: Monotonic decreasing stacks"]
    B --> C["Compute left/right spans (pop <= left, < right)"]
    C --> D["maxSum = sum(1LL * nums[i] * left[i] * right[i])"]
    D --> E["Phase 2: Monotonic increasing stacks"]
    E --> F["Compute left/right spans (pop >= left, > right)"]
    F --> G["minSum = sum(1LL * nums[i] * left[i] * right[i])"]
    G --> H["Return maxSum - minSum"]
```

Splitting range summation into `sum(max) - sum(min)` turns the problem into two symmetric monotonic-stack contribution passes that reuse the same `left`, `right`, and `st` containers.

## H. C++ Solution

```cpp
/*
 * Problem: 2104. Sum of Subarray Ranges
 * Difficulty: Medium
 * Primary Topic: Stack and Queue
 * Approach: Monotonic stacks summing subarray max contributions minus min contributions
 * Time Complexity: O(n)
 * Space Complexity: O(n)
 * Link: https://leetcode.com/problems/sum-of-subarray-ranges/
 */

class Solution {
public:
    long long subArrayRanges(vector<int>& nums) {
        int n = nums.size();

        vector<int> left(n), right(n);
        stack<int> st;

        long long maxSum = 0, minSum = 0;

        for (int i = 0; i < n; i++) {
            while (!st.empty() && nums[st.top()] <= nums[i]) {
                st.pop();
            }

            left[i] = st.empty() ? i + 1 : i - st.top();
            st.push(i);
        }

        while (!st.empty()) st.pop();

        for (int i = n - 1; i >= 0; i--) {
            while (!st.empty() && nums[st.top()] < nums[i]) {
                st.pop();
            }

            right[i] = st.empty() ? n - i : st.top() - i;
            st.push(i);
        }

        for (int i = 0; i < n; i++) {
            maxSum += 1LL * nums[i] * left[i] * right[i];
        }

        while (!st.empty()) st.pop();

        for (int i = 0; i < n; i++) {
            while (!st.empty() && nums[st.top()] >= nums[i]) {
                st.pop();
            }

            left[i] = st.empty() ? i + 1 : i - st.top();
            st.push(i);
        }

        while (!st.empty()) st.pop();

        for (int i = n - 1; i >= 0; i--) {
            while (!st.empty() && nums[st.top()] > nums[i]) {
                st.pop();
            }

            right[i] = st.empty() ? n - i : st.top() - i;
            st.push(i);
        }

        for (int i = 0; i < n; i++) {
            minSum += 1LL * nums[i] * left[i] * right[i];
        }

        return maxSum - minSum;
    }
};
```

### Code Walkthrough

- Reuses `left`, `right`, and `st` across four monotonic-stack passes (two for `maxSum`, two for `minSum`), clearing `st` between passes.
- `1LL * nums[i] * left[i] * right[i]` prevents 32-bit overflow. With `n <= 1000` and `|nums[i]| <= 10^9`, each sum is bounded around `5 * 10^14`, fitting comfortably inside 64-bit signed `long long` (`~9.22 * 10^18`).
- Notice how negative numbers require no special handling — the formula `maxSum - minSum` works identically across all integers.
- Standalone compilation note: omits `#include <vector>` and `<stack>` (auto-included by LeetCode).

## I. Complexity Analysis

- **Time Complexity:** `O(n)` — four linear monotonic-stack passes and two linear summation passes. Each index is pushed once and popped at most once per stack pass.
- **Space Complexity:** `O(n)` — for `left`, `right`, and `st`.

## J. Key Learnings

- **Main DSA concept:** Decomposition via linearity (`sum(max - min) = sum(max) - sum(min)`) + monotonic-stack contribution counting.
- **Key observation:** Solving for `max` and `min` independently is identical except for flipping comparison signs, and asymmetric strict/non-strict comparisons prevent double-counting duplicates.
- **Common mistakes:**
  - Using `int` instead of `long long` for `maxSum`, `minSum`, or the multiplication `1LL * ...`.
  - Using identical strictness (`<` and `<`, or `<=` and `<=`) on both left and right passes.
  - Forgetting to clear `st` between passes.
- **When to reuse this pattern:** Any problem involving sums of subarray minimums, maximums, or ranges.
- **Similar problems:**
  - [Next Greater Element I](https://leetcode.com/problems/next-greater-element-i/) (Easy)
  - [Sum of Subarray Minimums](https://leetcode.com/problems/sum-of-subarray-minimums/) (Medium)
  - [Number of Visible People in a Queue](https://leetcode.com/problems/number-of-visible-people-in-a-queue/) (Hard)
  - [Count Number of Homogenous Substrings](https://leetcode.com/problems/count-number-of-homogenous-substrings/) (Medium)
