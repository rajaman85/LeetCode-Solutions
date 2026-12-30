# 2091. Removing Minimum and Maximum From Array

## A. Problem Overview

- **Problem:** 2091. Removing Minimum and Maximum From Array
- **Difficulty:** Medium
- **Topics / Patterns:** Array, Greedy
- **Language:** C++
- **LeetCode Link:** [https://leetcode.com/problems/removing-minimum-and-maximum-from-array/](https://leetcode.com/problems/removing-minimum-and-maximum-from-array/)
- **Solution File:** [2091-removing-minimum-and-maximum-from-array.cpp](./2091-removing-minimum-and-maximum-from-array.cpp)

## B. Understand the Problem

Given an array `nums` of distinct integers, you may repeatedly delete an element from either the **front** or the **back**. Return the minimum number of deletions required to remove both the minimum and maximum elements.

## C. Examples

- **Example 1:** `nums = [2,10,7,5,4,1,8,6]` → **`5`** (`max` at `1`, `min` at `5`: 2 from front + 3 from back).
- **Example 2:** `nums = [0,-4,19,1,8,-2,-3,5]` → **`3`** (remove first 3 elements).
- **Example 3:** `nums = [101]` → **`1`**.

## D. Brute Force Approach

The problem directly reduces to 3 mathematical cases — no search is needed.

## E. Optimized Approach

Find the indices `mn` and `mx` in one pass, then sort them as `left = min(mn, mx)` and `right = max(mn, mx)`. There are exactly 3 ways to remove both:
1. **Both from front:** `right + 1` deletions.
2. **Both from back:** `n - left` deletions.
3. **One from each end:** `(left + 1) + (n - right)` deletions.

Return `min({a, b, c})`.

## F. Step-by-Step Dry Run

`nums = [2, 10, 7, 5, 4, 1, 8, 6]` (`n = 8`):
- `mn = 5` (`1`), `mx = 1` (`10`) → `left = 1, right = 5`.
- Both front: `5 + 1 = 6`.
- Both back: `8 - 1 = 7`.
- Split ends: `(1 + 1) + (8 - 5) = 2 + 3 =` **`5`**.

## G. Visual Explanation

```mermaid
flowchart TD
    A["Find left = min(mn, mx), right = max(mn, mx)"] --> B["Front only: right + 1"]
    A --> C["Back only: n - left"]
    A --> D["Split: (left + 1) + (n - right)"]
    B --> E["Return min(a, b, c)"]
    C --> E
    D --> E
```

## H. C++ Solution

```cpp
class Solution {
public:
    int minimumDeletions(vector<int>& nums) {
        int n = nums.size();
        int mn = 0, mx = 0;

        for (int i = 1; i < n; i++) {
            if (nums[i] < nums[mn]) mn = i;
            if (nums[i] > nums[mx]) mx = i;
        }

        int left = min(mn, mx);
        int right = max(mn, mx);

        int a = right + 1;
        int b = n - left;
        int c = left + 1 + n - right;

        return min({a, b, c});
    }
};
```

- When `n == 1`, `left = right = 0`, so `a = 1`, `b = 1`, `c = 2`, returning `1` automatically.

## I. Complexity Analysis

- **Time Complexity:** `O(n)` — single pass to locate `mn` and `mx`.
- **Space Complexity:** `O(1)`.

## J. Key Learnings

- **Main Concept:** Enumerating all structural removal patterns turns a two-ended deletion problem into a clean `min` of 3 formulas.
- **Common Mistake:** Forgetting to normalize `left = min(mn, mx)` and `right = max(mn, mx)`.
