## A. Problem Overview

- **Problem:** 154. Find Minimum in Rotated Sorted Array II
- **Difficulty:** Hard
- **Topics & Patterns:** Array, Binary Search
- **LeetCode URL:** [Find Minimum in Rotated Sorted Array II](https://leetcode.com/problems/find-minimum-in-rotated-sorted-array-ii/)
- **Solution File:** [0154-find-minimum-in-rotated-sorted-array-ii.cpp](./0154-find-minimum-in-rotated-sorted-array-ii.cpp)

## B. Understand the Problem

- **What is given?** An integer array `nums` sorted in ascending order and rotated between `1` and `n` times, where **duplicates are allowed**.
- **What do we need to find?** The minimum element (its value) in `nums`, using as few operations as possible.
- **Key conditions / constraints:**
  - `n == nums.length`, `1 <= n <= 5000`
  - `-5000 <= nums[i] <= 5000`
  - `nums` may contain duplicate values.
  - Follow-up asks how duplicates affect runtime complexity and why.
- **Expected output:** A single integer — the minimum value in `nums`.

## C. Examples

Official examples from LeetCode:

Example 1:

```
Input: nums = [1,3,5]
Output: 1
```

*Why:* The array is sorted (rotated `n` times), so its minimum is `1`.

Example 2:

```
Input: nums = [2,2,2,0,1]
Output: 0
```

*Why:* Despite the leading duplicates of `2`, the smallest element in the array is `0`.

## D. Brute Force Approach

Scan every element in `nums` from left to right and return the minimum value seen.

- **Time Complexity:** `O(n)`.
- **Space Complexity:** `O(1)`.
- **Why optimize?** For arrays with mostly distinct values, binary search finds the minimum in `O(log n)` time instead of scanning every element.

## E. Optimized Approach

- **Main observation:** Extend the binary search from [Find Minimum in Rotated Sorted Array (153)](../0153-find-minimum-in-rotated-sorted-array/README.md) by comparing `nums[mid]` with `nums[right]`, now handling the **three-way** comparison:
  1. `nums[mid] < nums[right]`: The right half `[mid..right]` is sorted (non-decreasing), so the minimum is at `mid` or to its left -> `right = mid`.
  2. `nums[mid] > nums[right]`: There is a strict drop somewhere in `(mid..right]`, so the minimum must be strictly to the right of `mid` -> `left = mid + 1`.
  3. `nums[mid] == nums[right]`: **Ambiguous case!** Because duplicates exist, the minimum could lie to the left of `mid` (e.g. `[2, 0, 2, 2, 2]`) OR to the right of `mid` (e.g. `[2, 2, 2, 0, 2]`). We cannot safely discard half the array.
- **How to resolve the tie safely:** Shrink `right--`. Why is discarding `nums[right]` always safe? Because `nums[mid] == nums[right]` and `mid < right` (since `left < right`), so another copy of that exact same value still lives at index `mid` inside the remaining window `[left..right - 1]`! We can never lose the minimum value.
- **Follow-up answer (complexity impact):** Duplicates force worst-case runtime from `O(log n)` down to **`O(n)`** — for example, `[1, 1, 1, 1, 1]` hits the `right--` branch every single time, degrading to a linear scan. No algorithm can beat `O(n)` in the worst case because `[2, 2, 2, ..., 0, ..., 2]` hides a single smaller element that cannot be located without inspecting it.

## F. Step-by-Step Dry Run

**Trace 1 — Example 2:** `nums = [2, 2, 2, 0, 1]`.

| Step | `left` | `right` | `mid` | `nums[mid]` | `nums[right]` | Comparison | Action |
| :--- | :---: | :---: | :---: | :---: | :---: | :--- | :--- |
| 1 | 0 | 4 | 2 | 2 | 1 | `2 > 1` | `left = mid + 1 = 3` |
| 2 | 3 | 4 | 3 | 0 | 1 | `0 < 1` | `right = mid = 3` |
| End | 3 | 3 | — | — | — | `left == right` | Return `nums[3] = 0` |

**Trace 2 — Duplicate tie case:** `nums = [2, 2, 2, 0, 2]`.

| Step | `left` | `right` | `mid` | `nums[mid]` | `nums[right]` | Comparison | Action |
| :--- | :---: | :---: | :---: | :---: | :---: | :--- | :--- |
| 1 | 0 | 4 | 2 | 2 | 2 | `2 == 2` (ambiguous) | `right--` (`right = 3`) |
| 2 | 0 | 3 | 1 | 2 | 0 | `2 > 0` | `left = mid + 1 = 2` |
| 3 | 2 | 3 | 2 | 2 | 0 | `2 > 0` | `left = mid + 1 = 3` |
| End | 3 | 3 | — | — | — | `left == right` | Return `nums[3] = 0` |

## G. Visual Explanation

```mermaid
flowchart TD
    A["Start: left = 0, right = n - 1"] --> B{"left < right?"}
    B -- "No" --> E["Return nums[left]"]
    B -- "Yes" --> C["mid = left + (right - left) / 2"]
    C --> D{"Compare nums[mid] vs nums[right]"}
    D -- "<" --> F["right = mid"]
    D -- ">" --> G["left = mid + 1"]
    D -- "==" --> H["right-- (safe: nums[mid] is a copy)"]
    F --> B
    G --> B
    H --> B
```

*Walkthrough:* Whenever `nums[mid]` differs from `nums[right]`, we discard half the search space just like Problem 153. Only on an exact tie do we fall back to shaving off one element from the right end, preserving the minimum inside `[left..right]`.

## H. C++ Solution

```cpp
/*
 * Problem: 154. Find Minimum in Rotated Sorted Array II
 * Difficulty: Hard
 * Primary Topic: Binary Search
 * Approach: Binary search shrinking right pointer when nums[mid] == nums[right]
 * Time Complexity: O(log n) avg, O(n) worst
 * Space Complexity: O(1)
 * Link: https://leetcode.com/problems/find-minimum-in-rotated-sorted-array-ii/
 */

class Solution {
public:
    int findMin(vector<int>& nums) {
        int left = 0, right = nums.size() - 1;

        while (left < right) {
            int mid = left + (right - left) / 2;

            if (nums[mid] < nums[right]) {
                right = mid;
            }
            else if (nums[mid] > nums[right]) {
                left = mid + 1;
            }
            else {
                right--;
            }
        }

        return nums[left];
    }
};
```

**Key blocks explained:**
- `if (nums[mid] < nums[right]) right = mid;` keeps `mid` as a candidate when `[mid..right]` is non-decreasing.
- `else if (nums[mid] > nums[right]) left = mid + 1;` jumps past `mid` because a drop must exist in `(mid..right]`.
- `else right--;` handles duplicates safely by removing one copy (`nums[right]`) while retaining an equal copy at `mid`.

## I. Complexity Analysis

- **Time Complexity:**
  - **Average / Best case:** `O(log n)` when duplicates are absent or rare.
  - **Worst case:** `O(n)` when nearly all elements are equal (e.g., `[2, 2, 2, 2, 2]` or `[2, 2, 2, 0, 2]`), forcing `right--` on most iterations.
- **Space Complexity:** `O(1)` — Only three integer pointers are used.

## J. Key Learnings

- **Main DSA concept:** Binary search degradation in the presence of duplicate values.
- **Key observation:** When `nums[mid] == nums[right]`, shrinking `right--` is always safe because `nums[mid]` preserves that value inside the active interval.
- **Common mistakes:**
  - Merging `<=` together like Problem 153 (`right = mid`) — fails on `[2, 2, 2, 0, 2]` because it discards `0`!
  - Trying `left++` instead of `right--` when comparing `nums[mid]` with `nums[right]` — fails on `[1, 1, 2, 1]` or `[1, 3, 3]` if you aren't careful (`left++` can drop the unique minimum at index `0`!).
- **When to reuse this pattern:** Rotated sorted array problems where duplicates are permitted (e.g., LeetCode 81).
- **Similar problems:**
  - [Find Minimum in Rotated Sorted Array](https://leetcode.com/problems/find-minimum-in-rotated-sorted-array/) (Medium)
