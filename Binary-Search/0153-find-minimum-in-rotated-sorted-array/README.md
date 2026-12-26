## A. Problem Overview

- **Problem:** 153. Find Minimum in Rotated Sorted Array
- **Difficulty:** Medium
- **Topics & Patterns:** Array, Binary Search
- **LeetCode URL:** [Find Minimum in Rotated Sorted Array](https://leetcode.com/problems/find-minimum-in-rotated-sorted-array/)
- **Solution File:** [0153-find-minimum-in-rotated-sorted-array.cpp](./0153-find-minimum-in-rotated-sorted-array.cpp)

## B. Understand the Problem

- **What is given?** An integer array `nums` of **unique** elements that was originally sorted in ascending order and then rotated between `1` and `n` times (note that rotating `n` times returns the array to its original sorted order).
- **What do we need to find?** The **minimum element** (its value, not its index) in `nums`.
- **Key conditions / constraints:**
  - `n == nums.length`, `1 <= n <= 5000`
  - `-5000 <= nums[i] <= 5000`
  - All integers in `nums` are unique.
  - Required runtime complexity: **O(log n)**.
- **Expected output:** A single integer — the smallest value in `nums`.

## C. Examples

Official examples from LeetCode:

Example 1:

```
Input: nums = [3,4,5,1,2]
Output: 1
Explanation: The original array was [1,2,3,4,5] rotated 3 times.
```

*Why:* `1` is the smallest value (the pivot point where the array drops from `5` to `1`).

Example 2:

```
Input: nums = [4,5,6,7,0,1,2]
Output: 0
Explanation: The original array was [0,1,2,4,5,6,7] and it was rotated 4 times.
```

*Why:* `0` is the smallest element in the rotated array.

Example 3:

```
Input: nums = [11,13,15,17]
Output: 11
Explanation: The original array was [11,13,15,17] and it was rotated 4 times.
```

*Why:* Rotating `n` times leaves the array completely sorted, so the minimum is the first element `11`.

## D. Brute Force Approach

Scan the entire array while tracking `minVal = min(minVal, nums[i])`.

- **Time Complexity:** `O(n)`.
- **Space Complexity:** `O(1)`.
- **Why optimize?** Linear search fails the problem's `O(log n)` requirement and ignores the rotated sorted structure.

## E. Optimized Approach

- **Main observation:** Comparing `nums[mid]` with `nums[right]` cleanly tells us which side contains the drop (the minimum):
  - If `nums[mid] > nums[right]`: The right side wraps around past the maximum down to the minimum, so the minimum must lie **strictly to the right** of `mid` (`left = mid + 1`).
  - Otherwise (`nums[mid] <= nums[right]`): Since values are distinct (and `mid < right` inside `while (left < right)`), `nums[mid] < nums[right]`. The subarray `[mid..right]` is strictly increasing, so the minimum cannot be to the right of `mid` — it is either `mid` itself or to its left (`right = mid`).
- **Why compare against `nums[right]` instead of `nums[left]`?** Because comparing with `nums[right]` handles the **unrotated** case (Example 3: `[11,13,15,17]`) automatically without an extra `if (nums[left] < nums[right])` check! When already sorted, `nums[mid] < nums[right]` is always true, so `right` smoothly shrinks to `0`.
- **Why `right = mid` (not `mid - 1`)?** Because when `nums[mid] <= nums[right]`, `mid` itself could be the minimum element (for example, `nums[4] = 0` in `[4,5,6,7,0,1,2]`). Discarding `mid` would skip the answer.
- **Why `while (left < right)`?** We converge on a single element rather than searching for a target that might be absent. The loop guarantees termination because `mid = floor((left + right) / 2)` is strictly less than `right`: either `left` strictly increases (`mid + 1`) or `right` strictly decreases (`mid`).

## F. Step-by-Step Dry Run

Trace on Example 2: `nums = [4, 5, 6, 7, 0, 1, 2]`.

| Step | `left` | `right` | `mid` | `nums[mid]` | `nums[right]` | `nums[mid] > nums[right]`? | Action |
| :--- | :---: | :---: | :---: | :---: | :---: | :---: | :--- |
| 1 | 0 | 6 | 3 | 7 | 2 | Yes (`7 > 2`) | `left = mid + 1 = 4` |
| 2 | 4 | 6 | 5 | 1 | 2 | No (`1 <= 2`) | `right = mid = 5` |
| 3 | 4 | 5 | 4 | 0 | 1 | No (`0 <= 1`) | `right = mid = 4` |
| End | 4 | 4 | — | — | — | `left == right` | Return `nums[4] = 0` |

*Check Example 3 (unrotated):* `nums = [11, 13, 15, 17]`.
- Step 1: `l=0, r=3, mid=1` (`13 <= 17`) -> `r = 1`.
- Step 2: `l=0, r=1, mid=0` (`11 <= 13`) -> `r = 0`.
- End: `l == r == 0` -> Return `nums[0] = 11`.

## G. Visual Explanation

```mermaid
flowchart TD
    A["Start: left = 0, right = n - 1"] --> B{"left < right?"}
    B -- "No" --> E["Return nums[left]"]
    B -- "Yes" --> C["mid = left + (right - left) / 2"]
    C --> D{"nums[mid] > nums[right]?"}
    D -- "Yes (drop is right of mid)" --> F["left = mid + 1"]
    D -- "No (mid..right is sorted)" --> G["right = mid"]
    F --> B
    G --> B
```

*Walkthrough:* At every step, the minimum element remains inside `[left..right]`. Because `nums[mid]` is guaranteed less than `nums[right]` in the `else` branch, the interval strictly shrinks until `left == right` pins down the minimum.

## H. C++ Solution

```cpp
/*
 * Problem: 153. Find Minimum in Rotated Sorted Array
 * Difficulty: Medium
 * Primary Topic: Binary Search
 * Approach: Binary search comparing mid with right boundary
 * Time Complexity: O(log n)
 * Space Complexity: O(1)
 * Link: https://leetcode.com/problems/find-minimum-in-rotated-sorted-array/
 */

class Solution {
public:
    int findMin(vector<int>& nums) {
        int left=0, right= nums.size()-1;

        while (left<right){
            int mid= left + (right-left)/2;

            if (nums[mid]>nums[right])
                left= mid+1;
            else
                right= mid;
        }

        return nums[left];
    }
};
```

**Key blocks explained:**
- `while (left < right)` stops when the search window collapses to a single index (`left == right`), which is guaranteed to hold the minimum.
- `left = mid + 1` discards `mid` safely because `nums[mid] > nums[right]` proves `nums[mid]` cannot be the minimum.
- `right = mid` keeps `mid` inside the candidate window because `nums[mid]` could itself be the minimum.
- `return nums[left];` returns the minimum **value** (note: `nums[right]` equals `nums[left]` at exit).

## I. Complexity Analysis

- **Time Complexity:** `O(log n)` — Each iteration halves the interval `[left..right]`.
- **Space Complexity:** `O(1)` — Only three integer variables are used.

## J. Key Learnings

- **Main DSA concept:** Binary search for a structural inflection point (pivot/minimum) rather than a target value.
- **Key observation:** Comparing `nums[mid]` against `nums[right]` cleanly distinguishes whether `mid` sits in the rotated "high" segment or the "low" segment — even when the array is unrotated.
- **Common mistakes:**
  - Using `right = mid - 1` instead of `right = mid` (accidentally discards the minimum).
  - Using `while (left <= right)` with `right = mid` (causes an infinite loop when `left == right`).
  - Returning `left` (index) instead of `nums[left]` (value).
  - Comparing with `nums[left]` and forgetting the already-sorted edge case.
- **When to reuse this pattern:** Finding the minimum/pivot in rotated arrays, or locating the first index where a monotonic boolean predicate flips from `false` to `true`.
- **Similar problems:**
  - [Search in Rotated Sorted Array](https://leetcode.com/problems/search-in-rotated-sorted-array/) (Medium)
  - [Find Minimum in Rotated Sorted Array II](https://leetcode.com/problems/find-minimum-in-rotated-sorted-array-ii/) (Hard)
