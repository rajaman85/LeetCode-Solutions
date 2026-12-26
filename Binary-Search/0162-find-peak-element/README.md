## A. Problem Overview

- **Problem:** 162. Find Peak Element
- **Difficulty:** Medium
- **Topics & Patterns:** Array, Binary Search (Slope / Gradient Search)
- **LeetCode URL:** [Find Peak Element](https://leetcode.com/problems/find-peak-element/)
- **Solution File:** [0162-find-peak-element.cpp](./0162-find-peak-element.cpp)

## B. Understand the Problem

- **What is given?** A 0-indexed integer array `nums` where no two adjacent elements are equal (`nums[i] != nums[i + 1]`). Conceptually, `nums[-1] = nums[n] = -∞`.
- **What do we need to find?** The **index** of *any* peak element — an element strictly greater than both of its neighbors.
- **Key conditions / constraints:**
  - `1 <= nums.length <= 1000`
  - `-2^31 <= nums[i] <= 2^31 - 1`
  - `nums[i] != nums[i + 1]` for all valid `i`.
  - Required runtime complexity: **O(log n)**.
- **Expected output:** Any valid 0-based peak index (if multiple peaks exist, any one is accepted).

## C. Examples

Official examples from LeetCode:

Example 1:

```
Input: nums = [1,2,3,1]
Output: 2
Explanation: 3 is a peak element and your function should return the index number 2.
```

*Why:* `nums[2] = 3` is strictly greater than both neighbors `2` and `1`.

Example 2:

```
Input: nums = [1,2,1,3,5,6,4]
Output: 5
Explanation: Your function can return either index number 1 where the peak element is 2, or index number 5 where the peak element is 6.
```

*Why:* Both index `1` (`1 < 2 > 1`) and index `5` (`5 < 6 > 4`) are valid peaks; the algorithm returns `5`.

## D. Brute Force Approach

Loop `i` from `0` to `n - 1` and check if `(i == 0 || nums[i] > nums[i - 1]) && (i == n - 1 || nums[i] > nums[i + 1])`. Return the first index that satisfies this (or simply find the global maximum, which is guaranteed to be a peak).

- **Time Complexity:** `O(n)`.
- **Space Complexity:** `O(1)`.
- **Why optimize?** The problem explicitly requires `O(log n)` time.

## E. Optimized Approach

- **Main observation:** You do **not** need a globally sorted array to apply binary search! All you need is a reliable rule that guarantees a peak exists in the half you keep.
- **Slope intuition (climbing uphill):** Picture `nums` as a mountain range where both outer cliffs plunge to `-∞`. Stand at `mid` and look at your right neighbor `mid + 1`:
  - If `nums[mid] > nums[mid + 1]` (going **downhill**): You are either *on* a peak or there is a peak somewhere to your **left** (because either values keep rising toward `left`, or the left edge drops to `-∞`). So keep `[left..mid]` by setting `right = mid`.
  - If `nums[mid] < nums[mid + 1]` (going **uphill**): Climbing right guarantees you must eventually hit a peak — either the array turns downward, or you hit the right edge which drops to `-∞`. So keep `[mid + 1..right]` by setting `left = mid + 1`.
- **Safety of `nums[mid + 1]`:** Because the loop condition is `while (left < right)` and `mid = left + (right - left) / 2` rounds down, `mid < right <= n - 1`, so `mid + 1` is **always** in bounds.
- **Why it works:** The invariant is: *"at least one peak exists inside `[left..right]`"* (specifically, `nums[left - 1] < nums[left]` and `nums[right] > nums[right + 1]` when treating out-of-bounds as `-∞`). When `left == right`, `nums[left]` is strictly greater than both neighbors — a peak!

## F. Step-by-Step Dry Run

Trace on Example 2: `nums = [1, 2, 1, 3, 5, 6, 4]`.

| Step | `left` | `right` | `mid` | `nums[mid]` | `nums[mid + 1]` | Slope | Action |
| :--- | :---: | :---: | :---: | :---: | :---: | :--- | :--- |
| 1 | 0 | 6 | 3 | 3 | 5 | Rising (`3 < 5`) | `left = mid + 1 = 4` |
| 2 | 4 | 6 | 5 | 6 | 4 | Falling (`6 > 4`) | `right = mid = 5` |
| 3 | 4 | 5 | 4 | 5 | 6 | Rising (`5 < 6`) | `left = mid + 1 = 5` |
| End | 5 | 5 | — | — | — | `left == right` | Return `5` (`nums[5] = 6`) |

*Single-element check:* `nums = [10]`. `left = 0, right = 0`. Loop never runs -> returns `0`.

## G. Visual Explanation

```mermaid
flowchart TD
    A["Start: left = 0, right = n - 1"] --> B{"left < right?"}
    B -- "No" --> E["Return left (peak index)"]
    B -- "Yes" --> C["mid = left + (right - left) / 2"]
    C --> D{"nums[mid] > nums[mid + 1]?"}
    D -- "Yes (falling slope)" --> F["right = mid"]
    D -- "No (rising slope)" --> G["left = mid + 1"]
    F --> B
    G --> B
```

*Walkthrough:* At every step, comparing `mid` with `mid + 1` reveals the local slope. Following the uphill direction preserves the invariant that a peak lies inside `[left..right]` until the window narrows to a single peak index.

## H. C++ Solution

```cpp
/*
 * Problem: 162. Find Peak Element
 * Difficulty: Medium
 * Primary Topic: Binary Search
 * Approach: Binary search ascending toward peak neighbor
 * Time Complexity: O(log n)
 * Space Complexity: O(1)
 * Link: https://leetcode.com/problems/find-peak-element/
 */

class Solution {
public:
    int findPeakElement(vector<int>& nums) {
        int left = 0, right = nums.size() - 1;

        while (left < right) {
            int mid = left + (right - left) / 2;

            if (nums[mid] > nums[mid + 1])
                right = mid;
            else
                left = mid + 1;
        }

        return left;
    }
};
```

**Key blocks explained:**
- `while (left < right)` guarantees `mid < right`, preventing `nums[mid + 1]` from ever going out of bounds.
- `if (nums[mid] > nums[mid + 1]) right = mid;` keeps `mid` because `mid` itself might be the peak.
- `else left = mid + 1;` skips `mid` safely because `nums[mid + 1]` is strictly larger (since adjacent duplicates cannot exist).

## I. Complexity Analysis

- **Time Complexity:** `O(log n)` — Each comparison cuts the active search window roughly in half.
- **Space Complexity:** `O(1)` — Only three integer variables are used.

## J. Key Learnings

- **Main DSA concept:** Binary search on a non-sorted array using a local elimination invariant (binary search on slope).
- **Key observation:** Adjacent elements are strictly unequal and boundaries act as `-∞`, so walking uphill from any midpoint is guaranteed to reach a peak.
- **Common mistakes:**
  - Checking `nums[mid - 1]` and `nums[mid + 1]` directly and hitting index-out-of-bounds bugs at `0` or `n - 1`.
  - Writing `right = mid - 1` instead of `right = mid` when `nums[mid] > nums[mid + 1]`, which can skip the peak itself.
  - Using `while (left <= right)`, which risks out-of-bounds `nums[mid + 1]` when `mid == n - 1`.
- **When to reuse this pattern:** Finding local extrema, mountain peaks, or any problem where one side of `mid` is *guaranteed* to contain a valid answer even if the array isn't sorted.
- **Similar problems:**
  - [Peak Index in a Mountain Array](https://leetcode.com/problems/peak-index-in-a-mountain-array/) (Medium)
  - [Find a Peak Element II](https://leetcode.com/problems/find-a-peak-element-ii/) (Medium)
  - [Pour Water Between Buckets to Make Water Levels Equal](https://leetcode.com/problems/pour-water-between-buckets-to-make-water-levels-equal/) (Medium)
  - [Count Hills and Valleys in an Array](https://leetcode.com/problems/count-hills-and-valleys-in-an-array/) (Easy)
