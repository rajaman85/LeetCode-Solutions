## A. Problem Overview

- **Problem:** 2256. Minimum Average Difference
- **Difficulty:** Medium
- **Topics & Patterns:** Array, Prefix Sum
- **LeetCode URL:** [Minimum Average Difference](https://leetcode.com/problems/minimum-average-difference/)
- **Solution File:** [2256-minimum-average-difference.cpp](./2256-minimum-average-difference.cpp)

## B. Understand the Problem

- **What is given?** A 0-indexed integer array `nums` of length `n`, with non-negative integers up to `10^5`.
- **What do we need to find?** The index `i` (`0 <= i < n`) that minimizes the **average difference**:
  `|(average of first i + 1 elements) - (average of last n - i - 1 elements)|`
- **Conditions:**
  - Both averages use **integer (floor) division**.
  - The average of `0` elements (which happens on the right side when `i == n - 1`) is defined as `0`.
  - If multiple indices tie for the minimum average difference, return the **smallest** index.
- **Expected output:** A single integer index `i`.

## C. Examples

### Example 1

```
Input: nums = [2,5,3,9,5,3]
Output: 3
Explanation:
- The average difference of index 0 is: |2 / 1 - (5 + 3 + 9 + 5 + 3) / 5| = |2 / 1 - 25 / 5| = |2 - 5| = 3.
- The average difference of index 1 is: |(2 + 5) / 2 - (3 + 9 + 5 + 3) / 4| = |7 / 2 - 20 / 4| = |3 - 5| = 2.
- The average difference of index 2 is: |(2 + 5 + 3) / 3 - (9 + 5 + 3) / 3| = |10 / 3 - 17 / 3| = |3 - 5| = 2.
- The average difference of index 3 is: |(2 + 5 + 3 + 9) / 4 - (5 + 3) / 2| = |19 / 4 - 8 / 2| = |4 - 4| = 0.
- The average difference of index 4 is: |(2 + 5 + 3 + 9 + 5) / 5 - 3 / 1| = |24 / 5 - 3 / 1| = |4 - 3| = 1.
- The average difference of index 5 is: |(2 + 5 + 3 + 9 + 5 + 3) / 6 - 0| = |27 / 6 - 0| = |4 - 0| = 4.
The average difference of index 3 is the minimum average difference so return 3.
```

### Example 2

```
Input: nums = [0]
Output: 0
Explanation:
The only index is 0 so return 0.
The average difference of index 0 is: |0 / 1 - 0| = |0 - 0| = 0.
```

### Constraints

- `1 <= nums.length <= 10^(5)`
- `0 <= nums[i] <= 10^(5)`

## D. Brute Force Approach

For every split index `i` from `0` to `n - 1`:
1. Loop from `0` to `i` to sum the left side and divide by `i + 1`.
2. Loop from `i + 1` to `n - 1` to sum the right side and divide by `n - i - 1` (or `0` if `i == n - 1`).
3. Take the absolute difference and update the minimum index.

- **Time Complexity:** `O(n^2)` — for `n = 10^5`, this repeats summation ~`10^{10}` times and times out.
- **Space Complexity:** `O(1)`.
- **Why optimize?** Each split shares almost all elements with the previous split. Maintaining a running prefix sum removes the inner loop completely.

## E. Optimized Approach

- **Main observation:** If we know the `total` sum of the array and track the running `prefix` sum up to index `i`, then the right-side sum is always `total - prefix` in `O(1)` time!
- **Algorithm:**
  1. Compute `total` sum of `nums` using `long long` (since `10^5 * 10^5 = 10^{10}` overflows 32-bit `int`).
  2. Sweep `i` from `0` to `n - 1`, adding `nums[i]` to `prefix`.
  3. Compute `left = prefix / (i + 1)`.
  4. Compute `right = (i == n - 1) ? 0 : (total - prefix) / (n - i - 1)`.
  5. Compute `diff = abs(left - right)`. Update `mini` and `ans` only when `diff < mini` (strict `<` ensures the smallest index wins ties).
- **Why it works:** Integer division in C++ truncates toward zero, which matches floor division here because all `nums[i] >= 0`.
- **Beginner intuition:** Instead of re-weighing both halves every time you move a divider one slot right, just weigh the whole array once and keep track of how much weight has crossed the divider.

## F. Step-by-Step Dry Run

Input: `nums = [2, 5, 3, 9, 5, 3]`, `n = 6`, `total = 27`

| `i` | `prefix` | `left = prefix / (i + 1)` | `total - prefix` | `right` | `diff = \|left - right\|` | `mini` | `ans` |
| --- | --- | --- | --- | --- | --- | --- | --- |
| `0` | `2` | `2 / 1 = 2` | `25` | `25 / 5 = 5` | `3` | `3` | `0` |
| `1` | `7` | `7 / 2 = 3` | `20` | `20 / 4 = 5` | `2` | `2` | `1` |
| `2` | `10` | `10 / 3 = 3` | `17` | `17 / 3 = 5` | `2` | `2` | `1` (tie kept!) |
| `3` | `19` | `19 / 4 = 4` | `8` | `8 / 2 = 4` | `0` | `0` | `3` |
| `4` | `24` | `24 / 5 = 4` | `3` | `3 / 1 = 3` | `1` | `0` | `3` |
| `5` | `27` | `27 / 6 = 4` | `0` | `0` (last idx) | `4` | `0` | `3` |

Final result: **`3`**.

## G. Visual Explanation

```mermaid
flowchart LR
    T["Pass 1: total = sum(nums)"] --> S["Pass 2: i = 0 .. n - 1"]
    S --> P["prefix += nums[i]"]
    P --> L["left = prefix / (i + 1)"]
    P --> R{"i == n - 1?"}
    R -- Yes --> R0["right = 0"]
    R -- No --> R1["right = (total - prefix) / (n - i - 1)"]
    L --> D["diff = abs(left - right)"]
    R0 --> D
    R1 --> D
    D --> U["if diff < mini: update mini and ans"]
```

A single total-sum pass followed by a running prefix scan evaluates every possible split point in constant time each, guarding against division by zero on the final index.

## H. C++ Solution

```cpp
/*
 * Problem: 2256. Minimum Average Difference
 * Difficulty: Medium
 * Primary Topic: Arrays
 * Approach: Prefix sum scan comparing left and right integer averages
 * Time Complexity: O(n)
 * Space Complexity: O(1)
 * Link: https://leetcode.com/problems/minimum-average-difference/
 */

class Solution {
public:
    int minimumAverageDifference(vector<int>& nums) {
        long long total = 0, prefix = 0;

        for (int x : nums) {
            total += x;
        }

        long long mini = LLONG_MAX;
        int ans = 0;
        int n = nums.size();

        for (int i = 0; i < n; i++) {
            prefix += nums[i];

            long long left = prefix / (i + 1);
            long long right = (i == n - 1) ? 0 : (total - prefix) / (n - i - 1);

            long long diff = abs(left - right);

            if (diff < mini) {
                mini = diff;
                ans = i;
            }
        }

        return ans;
    }
};
```

### Key Code Breakdown

- **`long long` everywhere:** Max sum is `10^5 * 10^5 = 10^{10}`, which overflows 32-bit `int` (`~2.14 * 10^9`). Using `long long` eliminates overflow completely.
- **Zero-element right side guard:** `(i == n - 1) ? 0 : (total - prefix) / (n - i - 1)` prevents division by zero when the right partition is empty.
- **Tie-breaking:** `if (diff < mini)` uses strict inequality `<`, so an earlier index with the same `diff` is preserved.

## I. Complexity Analysis

- **Time Complexity:** `O(n)`
  - One loop to compute `total` (`O(n)`), followed by one loop to check all `n` split indices (`O(n)`).
- **Space Complexity:** `O(1)`
  - Only a fixed number of scalar variables (`total`, `prefix`, `mini`, `ans`, `n`, `left`, `right`, `diff`) are used; no extra prefix array is needed.

## J. Key Learnings

- **Main DSA concept:** Space-optimized running Prefix Sum (`total - prefix`).
- **Key observation:** You rarely need to store a whole `prefix[]` array when you only read `prefix[i]` sequentially — a single running variable drops space from `O(n)` to `O(1)`.
- **Common mistakes:**
  - Using `int` for `total` and `prefix` (silent overflow on large test cases).
  - Dividing by `n - i - 1` when `i == n - 1` (division by zero runtime error).
  - Using `<=` instead of `<` when updating `mini` (breaks smallest-index tie-breaking).
  - Using floating-point division instead of integer division (averages must be rounded down *before* subtracting).
- **When to reuse this pattern:** Partitioning an array into two contiguous halves to compare their sums, averages, counts, or balances.
- **Similar problems:**
  - [2270. Number of Ways to Split Array](https://leetcode.com/problems/number-of-ways-to-split-array/) (Medium)
  - [724. Find Pivot Index](https://leetcode.com/problems/find-pivot-index/) (Easy)
  - [805. Split Array With Same Average](https://leetcode.com/problems/split-array-with-same-average/) (Hard)
