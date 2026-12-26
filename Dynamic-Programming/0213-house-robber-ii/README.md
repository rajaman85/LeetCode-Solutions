# 213. House Robber II

## A. Problem Overview

| Field | Details |
| :--- | :--- |
| **Problem Number** | 213 |
| **Title** | House Robber II |
| **Difficulty** | Medium |
| **Topics & Patterns** | Array, Dynamic Programming (Circular Street → Two Linear DP Passes) |
| **LeetCode URL** | [https://leetcode.com/problems/house-robber-ii/](https://leetcode.com/problems/house-robber-ii/) |
| **C++ Solution** | [0213-house-robber-ii.cpp](./0213-house-robber-ii.cpp) |

## B. Understand the Problem

- **What is given?** An integer array `nums` representing the money in houses arranged in a **circle** (house `0` and house `n - 1` are neighbors).
- **What do we need to find?** The maximum money you can rob without triggering any alarm.
- **Constraints & rules:**
  - No two adjacent houses can be robbed — including the pair `(0, n - 1)`.
  - `1 <= nums.length <= 100`
  - `0 <= nums[i] <= 1000`
- **Expected output:** A single integer: the maximum loot achievable.

## C. Examples

### Example 1

```text
Input: nums = [2,3,2]
Output: 3
Explanation: You cannot rob house 1 (money = 2) and then rob house 3 (money = 2), because they are adjacent houses.
```

### Example 2

```text
Input: nums = [1,2,3,1]
Output: 4
Explanation: Rob house 1 (money = 1) and then rob house 3 (money = 3).
Total amount you can rob = 1 + 3 = 4.
```

### Example 3

```text
Input: nums = [1,2,3]
Output: 3
```

**Why Example 3 gives 3:** Because all three houses form a triangle, every pair is adjacent. You can rob at most one house, and house 3 (`3`) has the most money.

## D. Brute Force Approach

Enumerate all subsets of houses via recursion/backtracking, forbidding any pair of adjacent indices (including `0` and `n - 1`), and return the largest sum.

- **Time Complexity:** `O(2^n)` — exponentially many subsets to explore.
- **Space Complexity:** `O(n)` — recursion depth.
- **Why optimize?** With `n` up to `100`, exploring every valid subset is completely infeasible.

## E. Optimized Approach

### Main Observation

In a circle, the **only** new restriction compared to [198. House Robber](../0198-house-robber/) is that house `0` and house `n - 1` cannot **both** be robbed.

That splits every valid plan into two overlapping linear cases:
1. **Exclude the last house:** Run standard linear House Robber DP on indices `[0 .. n - 2]`.
2. **Exclude the first house:** Run standard linear House Robber DP on indices `[1 .. n - 1]`.

The answer is simply `max(case1, case2)`. (Note that plans excluding *both* house `0` and house `n - 1` are automatically covered inside both cases.)

### Edge Case

If `n == 1`, both ranges `[0 .. -1]` and `[1 .. 0]` would be empty! So we explicitly return `nums[0]` first.

### Beginner Intuition

Break the circle by temporarily cutting out one endpoint. If you promise not to touch the last house, the remaining houses form a plain straight street. Do the same while promising not to touch the first house, and pick whichever promise pays better.

## F. Step-by-Step Dry Run

Trace on **Example 2**: `nums = [1, 2, 3, 1]` (`n = 4`)

### Pass 1: `solve(nums, 0, 2)` → subarray `[1, 2, 3]`

| Index `i` | `nums[i]` | `prev2` (before) | `prev1` (before) | `curr = max(prev1, prev2 + nums[i])` | `prev2` (after) | `prev1` (after) |
| :--- | :--- | :--- | :--- | :--- | :--- | :--- |
| `0` | `1` | `0` | `0` | `max(0, 0 + 1) = 1` | `0` | `1` |
| `1` | `2` | `0` | `1` | `max(1, 0 + 2) = 2` | `1` | `2` |
| `2` | `3` | `1` | `2` | `max(2, 1 + 3) = 4` | `2` | `4` |

Pass 1 result: `4`.

### Pass 2: `solve(nums, 1, 3)` → subarray `[2, 3, 1]`

| Index `i` | `nums[i]` | `prev2` (before) | `prev1` (before) | `curr = max(prev1, prev2 + nums[i])` | `prev2` (after) | `prev1` (after) |
| :--- | :--- | :--- | :--- | :--- | :--- | :--- |
| `1` | `2` | `0` | `0` | `max(0, 0 + 2) = 2` | `0` | `2` |
| `2` | `3` | `0` | `2` | `max(2, 0 + 3) = 3` | `2` | `3` |
| `3` | `1` | `2` | `3` | `max(3, 2 + 1) = 3` | `3` | `3` |

Pass 2 result: `3`.

Final answer: `max(4, 3) = 4`.

## G. Visual Explanation

```mermaid
flowchart TD
    In["Circular Houses: nums = [1, 2, 3, 1]"] --> Check{"n == 1?"}
    Check -->|"Yes"| Single["Return nums[0]"]
    Check -->|"No"| Split["Break circle at endpoints"]
    Split --> C1["Case 1: range [0..n-2] = [1, 2, 3]"]
    Split --> C2["Case 2: range [1..n-1] = [2, 3, 1]"]
    C1 --> R1["Linear DP -> 4"]
    C2 --> R2["Linear DP -> 3"]
    R1 --> Best["Return max(4, 3) = 4"]
    R2 --> Best
```

Splitting the circular constraint into two linear subproblems guarantees houses `0` and `n - 1` are never selected together while still considering every other valid combination.

## H. C++ Solution

```cpp
/*
 * Problem: 213. House Robber II
 * Difficulty: Medium
 * Primary Topic: Dynamic Programming
 * Approach: Run linear House Robber DP on [0..n-2] and [1..n-1]
 * Time Complexity: O(n)
 * Space Complexity: O(1)
 * Link: https://leetcode.com/problems/house-robber-ii/
 */

class Solution {
public:
    int solve(vector<int>& nums, int start, int end) {
        int prev2 = 0, prev1 = 0;

        for (int i = start; i <= end; i++) {
            int curr = max(prev1, prev2 + nums[i]);
            prev2 = prev1;
            prev1 = curr;
        }

        return prev1;
    }

    int rob(vector<int>& nums) {
        int n = nums.size();

        if (n == 1) return nums[0];

        return max(solve(nums, 0, n - 2),
                   solve(nums, 1, n - 1));
    }
};
```

### Code Breakdown

- `solve(nums, start, end)` is the exact rolling-state DP from House Robber I, parameterized by an inclusive index range so no subarray copy is needed.
- `if (n == 1) return nums[0];` protects against empty ranges when there is only one house.
- `max(solve(nums, 0, n - 2), solve(nums, 1, n - 1))` evaluates both linear slices in place and picks the better loot.

## I. Complexity Analysis

- **Time Complexity:** `O(n)` — `solve` executes twice, each scanning `n - 1` elements in constant time per step (`O(2n) = O(n)`).
- **Space Complexity:** `O(1)` — we pass index bounds instead of slicing `nums`, and each pass uses only three integer variables.

## J. Key Learnings

- **Main DSA Concept:** Problem reduction — turning a circular DP problem into two linear DP problems.
- **Key Observation:** Two endpoints cannot both be chosen ⇒ every valid solution lies inside `[0..n-2]`, `[1..n-1]`, or both.
- **Common Mistakes:**
  - Forgetting the `n == 1` base case (which returns `0` instead of `nums[0]`!).
  - Unnecessarily copying `nums` into two new vectors (wastes `O(n)` space).
- **When to Reuse This Pattern:** Any circular array problem where the wrap-around constraint only couples the first and last element (e.g., circular non-adjacent selection, circular painting problems).
- **Similar Problems:**
  - [House Robber](https://leetcode.com/problems/house-robber/) (Medium)
  - [Paint House](https://leetcode.com/problems/paint-house/) (Medium)
  - [Paint Fence](https://leetcode.com/problems/paint-fence/) (Medium)
  - [House Robber III](https://leetcode.com/problems/house-robber-iii/) (Medium)
