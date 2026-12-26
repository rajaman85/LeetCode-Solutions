# 53. Maximum Subarray

## A. Problem Overview

- **Problem #:** 53
- **Title:** Maximum Subarray
- **Difficulty:** Medium
- **Topics & Patterns:** Array, Divide and Conquer, Dynamic Programming (Kadane's Algorithm)
- **LeetCode URL:** [https://leetcode.com/problems/maximum-subarray/](https://leetcode.com/problems/maximum-subarray/)
- **C++ Solution:** [0053-maximum-subarray.cpp](./0053-maximum-subarray.cpp)
- **Interactive Visualization:** [Open interactive visualization](./visualization.html)

---

## B. Understand the Problem

- **What is given?**
  - An integer array `nums` of length `n >= 1` (values can be positive, zero, or negative).
- **What do we need to find?**
  - A **contiguous, non-empty** subarray of `nums` whose elements add up to the largest possible sum.
- **Important edge case:**
  - If *all* numbers are negative (e.g., `[-5, -2, -8]`), you cannot pick an empty subarray — the answer is the largest single element (`-2`).
- **Expected output:**
  - A single integer: that maximum subarray sum.

---

## C. Examples

### Example 1
```text
Input: nums = [-2,1,-3,4,-1,2,1,-5,4]
Output: 6
```
**Explanation:** The subarray `[4, -1, 2, 1]` has the largest sum `6`.

### Example 2
```text
Input: nums = [1]
Output: 1
```
**Explanation:** The subarray `[1]` has the largest sum `1`.

### Example 3
```text
Input: nums = [5,4,-1,7,8]
Output: 23
```
**Explanation:** The subarray `[5, 4, -1, 7, 8]` has the largest sum `23`.

### Constraints
- `1 <= nums.length <= 10^(5)`
- `-10^(4) <= nums[i] <= 10^(4)`

**Follow up:** If you have figured out the `O(n)` solution, try coding another solution using the divide and conquer approach, which is more subtle.

---

## D. Brute Force Approach

1. Try every possible starting index `i` (`0..n-1`) and ending index `j` (`i..n-1`).
2. Maintain a running sum from `i` to `j` and update `best = max(best, currentSum)`.

- **Time Complexity:** `O(n^2)` (or `O(n^3)` if re-summing `i..j` from scratch each time).
- **Space Complexity:** `O(1)`.
- **Why optimization is needed:** With `n <= 10^5`, `O(n^2)` runs up to `~10^10` operations and hits Time Limit Exceeded.

---

## E. Optimized Approach

- **Main observation (Kadane's Algorithm):**
  - As you scan left to right, ask: *"Does the sum of the subarray ending before me **help** or **hurt** me?"*
  - If the running prefix `sum` is **negative**, carrying it forward can only *reduce* any future subarray sum! Dropping it (resetting `sum = 0`) and starting fresh at the next element is always at least as good.
- **How it handles all-negative arrays cleanly:**
  - Initialize `maxi = nums[0]` (NOT `0`!).
  - Update `maxi = max(maxi, sum)` **before** checking `if (sum < 0) sum = 0;`.
  - That guarantees even if every number is negative, `maxi` captures the least-negative single element.
- **Beginner intuition:** Imagine walking with a backpack of points. Whenever your backpack balance drops below `0`, it's pure dead weight — drop the bag and start fresh at the next step (after recording your high score!).
- **Follow-up alternative:** Divide and Conquer splits `nums` in half, computing `(totalSum, maxPrefix, maxSuffix, maxSubarray)` per half in `O(n)` time (or `O(n log n)` scanning across the midpoint). Useful when extending to range-query segment trees!

---

## F. Step-by-Step Dry Run

Tracing **Example 1**: `nums = [-2, 1, -3, 4, -1, 2, 1, -5, 4]`

Initial: `sum = 0`, `maxi = nums[0] = -2`.

| `i` | `nums[i]` | `sum += nums[i]` | `maxi = max(maxi, sum)` | Reset `sum < 0`? | Active Subarray Hint |
| :---: | :---: | :---: | :---: | :---: | :--- |
| `0` | `-2` | `-2` | `-2` | Yes → `0` | `[-2]` then drop |
| `1` | `1` | `1` | `1` | No (`1`) | `[1]` |
| `2` | `-3` | `-2` | `1` | Yes → `0` | `[1, -3]` then drop |
| `3` | `4` | `4` | `4` | No (`4`) | `[4]` |
| `4` | `-1` | `3` | `4` | No (`3`) | `[4, -1]` |
| `5` | `2` | `5` | `5` | No (`5`) | `[4, -1, 2]` |
| `6` | `1` | **`6`** | **`6`** | No (`6`) | **`[4, -1, 2, 1]`** |
| `7` | `-5` | `1` | `6` | No (`1`) | `[4, -1, 2, 1, -5]` |
| `8` | `4` | `5` | `6` | No (`5`) | `[4, -1, 2, 1, -5, 4]` |

Final answer returned: **`6`**.

---

## G. Visual Explanation

```mermaid
flowchart LR
    S["Start: sum = 0, maxi = nums[0]"] --> A["Add nums[i] to sum"]
    A --> B["maxi = max(maxi, sum)"]
    B --> C{"sum < 0?"}
    C -->|"Yes (dead weight)"| D["Reset sum = 0"]
    C -->|"No (helpful prefix)"| E["Keep sum for i + 1"]
    D --> F{"More elements?"}
    E --> F
    F -->|"Yes"| A
    F -->|"No"| G["Return maxi"]
```

Updating `maxi` before the negative-reset check ensures non-empty subarrays are always respected, even when every element in `nums` is negative.

[Open interactive visualization](./visualization.html)

---

## H. C++ Solution

```cpp
/*
 * Problem: 53. Maximum Subarray
 * Difficulty: Medium
 * Primary Topic: Dynamic Programming
 * Approach: Kadane's algorithm resetting running sum when negative
 * Time Complexity: O(n)
 * Space Complexity: O(1)
 * Link: https://leetcode.com/problems/maximum-subarray/
 */

class Solution {
public:
    int maxSubArray(vector<int>& nums) {
        int sum = 0;
        int maxi = nums[0];

        for (int i = 0; i < nums.size(); i++) {
            sum += nums[i];

            maxi = max(maxi, sum);

            if (sum < 0)
                sum = 0;
        }

        return maxi;
    }
};
```

### Key Line Explanations
- `int maxi = nums[0];` — Initializes best answer to the first element (crucial for all-negative arrays!).
- `sum += nums[i];` — Extends the current candidate subarray by including `nums[i]`.
- `maxi = max(maxi, sum);` — Records the best subarray ending at `i` *before* possibly discarding a negative sum.
- `if (sum < 0) sum = 0;` — Discards any negative prefix because starting fresh at `i + 1` will always beat carrying negative debt.

---

## I. Complexity Analysis

- **Time Complexity:** `O(n)`. Makes a single pass over the array doing constant work per element.
- **Space Complexity:** `O(1)`. Uses only two integer variables (`sum` and `maxi`).

*(Overflow note: `n <= 10^5` and `|nums[i]| <= 10^4`, so `|sum| <= 10^9`, safely inside 32-bit signed `int`.)*

---

## J. Key Learnings

- **Main DSA concept:** Space-optimized 1D Dynamic Programming (Kadane's Algorithm).
- **Key observation:** A negative running sum can never help a future element — reset it to `0` after updating the global max.
- **Common mistakes:**
  - Initializing `maxi = 0` (returns `0` instead of `-2` for `[-5, -2, -8]`).
  - Resetting `sum = 0` *before* updating `maxi`.
  - Resetting when encountering any negative *element* (wrong! In `[4, -1, 2, 1]`, the `-1` keeps `sum = 3 > 0`, which is still helpful!).
- **When to reuse this pattern:** Maximum contiguous sum, circular max subarray, 2D max submatrix, or any greedy prefix-reset DP.
- **Similar problems:**
  - [Best Time to Buy and Sell Stock](https://leetcode.com/problems/best-time-to-buy-and-sell-stock/) (Easy)
  - [Maximum Product Subarray](https://leetcode.com/problems/maximum-product-subarray/) (Medium)
  - [Degree of an Array](https://leetcode.com/problems/degree-of-an-array/) (Easy)
  - [Longest Turbulent Subarray](https://leetcode.com/problems/longest-turbulent-subarray/) (Medium)
