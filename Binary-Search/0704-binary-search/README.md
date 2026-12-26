## A. Problem Overview

- **Problem:** 704. Binary Search
- **Difficulty:** Easy
- **Topics & Patterns:** Array, Binary Search
- **LeetCode URL:** [Binary Search](https://leetcode.com/problems/binary-search/)
- **Solution File:** [0704-binary-search.cpp](./0704-binary-search.cpp)
- **Interactive Visualization:** [visualization.html](./visualization.html)

## B. Understand the Problem

- **What is given?** An integer array `nums` of **unique** values sorted in ascending order, and an integer `target`.
- **What do we need to find?** The 0-based index of `target` in `nums`, or `-1` if it does not exist.
- **Key conditions / constraints:**
  - `1 <= nums.length <= 10^4`
  - `-10^4 < nums[i], target < 10^4`
  - All values in `nums` are unique and sorted ascending.
  - Required runtime complexity: **O(log n)**.
- **Expected output:** A single integer — the index of `target`, or `-1`.

## C. Examples

Official examples from LeetCode:

Example 1:

```
Input: nums = [-1,0,3,5,9,12], target = 9
Output: 4
Explanation: 9 exists in nums and its index is 4
```

*Why:* `nums[4]` equals `9`.

Example 2:

```
Input: nums = [-1,0,3,5,9,12], target = 2
Output: -1
Explanation: 2 does not exist in nums so return -1
```

*Why:* `2` falls between `0` (index `1`) and `3` (index `2`) and is not present in the array.

## D. Brute Force Approach

Scan `nums` sequentially from index `0` to `n - 1` and return `i` when `nums[i] == target`; otherwise return `-1`.

- **Time Complexity:** `O(n)`.
- **Space Complexity:** `O(1)`.
- **Why optimize?** Scanning ignores the sorted order and violates the required `O(log n)` runtime.

## E. Optimized Approach

- **Main observation:** Because `nums` is sorted ascending, comparing `target` against the middle element `nums[mid]` tells us with certainty which half cannot contain `target`:
  - If `nums[mid] == target`: found it — return `mid`.
  - If `nums[mid] < target`: `target` can only be strictly to the right -> `left = mid + 1`.
  - If `nums[mid] > target`: `target` can only be strictly to the left -> `right = mid - 1`.
- **Data structures:** Just three integer variables (`left`, `right`, `mid`).
- **Beginner intuition:** Just like looking up a word in a paper dictionary, you open to the middle page and immediately eliminate half of the remaining pages based on alphabetical order.
- **Why `left + (right - left) / 2`?** Mathematically identical to `(left + right) / 2`, yet prevents signed integer overflow when `left + right` exceeds `INT_MAX` on huge arrays.
- **Note:** Iterative binary search is preferred over recursive binary search here because it uses `O(1)` space instead of `O(log n)` call-stack space.

## F. Step-by-Step Dry Run

**Trace 1 — Example 1 (found):** `nums = [-1, 0, 3, 5, 9, 12]`, `target = 9`.

| Step | `left` | `right` | `mid` | `nums[mid]` | Comparison | Action |
| :--- | :---: | :---: | :---: | :---: | :--- | :--- |
| 1 | 0 | 5 | 2 | 3 | `3 < 9` | `left = mid + 1 = 3` |
| 2 | 3 | 5 | 4 | 9 | `9 == 9` | Return `4` |

**Trace 2 — Example 2 (not found):** `nums = [-1, 0, 3, 5, 9, 12]`, `target = 2`.

| Step | `left` | `right` | `mid` | `nums[mid]` | Comparison | Action |
| :--- | :---: | :---: | :---: | :---: | :--- | :--- |
| 1 | 0 | 5 | 2 | 3 | `3 > 2` | `right = mid - 1 = 1` |
| 2 | 0 | 1 | 0 | -1 | `-1 < 2` | `left = mid + 1 = 1` |
| 3 | 1 | 1 | 1 | 0 | `0 < 2` | `left = mid + 1 = 2` |
| End | 2 | 1 | — | — | `left > right` | Return `-1` |

## G. Visual Explanation

[Open interactive visualization](./visualization.html)

```mermaid
flowchart TD
    A["Start: left = 0, right = n - 1"] --> B{"left <= right?"}
    B -- "No" --> Z["Return -1"]
    B -- "Yes" --> C["mid = left + (right - left) / 2"]
    C --> D{"Compare nums[mid] vs target"}
    D -- "==" --> Y["Return mid"]
    D -- "<" --> E["left = mid + 1"]
    D -- ">" --> F["right = mid - 1"]
    E --> B
    F --> B
```

*Walkthrough:* The closed search window `[left..right]` is halved on every iteration until either `nums[mid]` matches `target` or the window becomes empty (`left > right`).

## H. C++ Solution

```cpp
/*
 * Problem: 704. Binary Search
 * Difficulty: Easy
 * Primary Topic: Binary Search
 * Approach: Classic iterative binary search
 * Time Complexity: O(log n)
 * Space Complexity: O(1)
 * Link: https://leetcode.com/problems/binary-search/
 */

class Solution {
public:
    int search(vector<int>& nums, int target) {
        int left = 0, right = nums.size() - 1;

        while (left <= right) {
            int mid = left + (right - left) / 2;

            if (nums[mid] == target)
                return mid;
            else if (nums[mid] < target)
                left = mid + 1;
            else
                right = mid - 1;
        }

        return -1;
    }
};
```

**Key blocks explained:**
- `int left = 0, right = nums.size() - 1;` defines a **closed** interval `[left..right]` where both endpoints are valid candidate indices.
- `while (left <= right)` continues as long as at least one candidate remains (including `left == right`).
- Updating to `mid + 1` or `mid - 1` guarantees strict progress every step and avoids infinite loops, since `mid` has already been tested and eliminated.

## I. Complexity Analysis

- **Time Complexity:** `O(log n)` — Each iteration reduces the remaining candidates by half, so at most `floor(log2(n)) + 1` comparisons are performed (e.g., for `n = 10^4`, at most 14 comparisons).
- **Space Complexity:** `O(1)` — Iterative implementation uses only three integer variables.

## J. Key Learnings

- **Main DSA concept:** Classic iterative binary search over a closed interval `[left, right]`.
- **Key observation:** Eliminating half of the sorted search space per comparison gives logarithmic scaling.
- **Common mistakes:**
  - Using `while (left < right)` when checking an exact match with `return -1` (misses the single remaining element when `left == right`).
  - Writing `left = mid` or `right = mid` with `while (left <= right)` (causes an infinite loop).
  - Computing `(left + right) / 2` instead of overflow-safe `left + (right - left) / 2`.
- **When to reuse this pattern:** Every exact-match lookup on sorted data, and as the foundation for all binary search variants (bounds, rotated arrays, binary search on answer).
- **Similar problems:**
  - [Search in a Sorted Array of Unknown Size](https://leetcode.com/problems/search-in-a-sorted-array-of-unknown-size/) (Medium)
  - [Maximum Count of Positive Integer and Negative Integer](https://leetcode.com/problems/maximum-count-of-positive-integer-and-negative-integer/) (Easy)
