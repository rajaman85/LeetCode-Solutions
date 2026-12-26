## A. Problem Overview

- **Problem:** 34. Find First and Last Position of Element in Sorted Array
- **Difficulty:** Medium
- **Topics & Patterns:** Array, Binary Search (`lower_bound` / `upper_bound`)
- **LeetCode URL:** [Find First and Last Position of Element in Sorted Array](https://leetcode.com/problems/find-first-and-last-position-of-element-in-sorted-array/)
- **Solution File:** [0034-find-first-and-last-position-of-element-in-sorted-array.cpp](./0034-find-first-and-last-position-of-element-in-sorted-array.cpp)

## B. Understand the Problem

- **What is given?** An integer array `nums` sorted in **non-decreasing** order (duplicates are allowed, and the array can be empty), plus an integer `target`.
- **What do we need to find?** The starting (first) and ending (last) 0-based indices of `target` in `nums`.
- **Key conditions / constraints:**
  - `0 <= nums.length <= 10^5`
  - `-10^9 <= nums[i], target <= 10^9`
  - If `target` is not in `nums`, return `[-1, -1]`.
  - Required runtime complexity: **O(log n)**.
- **Expected output:** A 2-element vector `[first, last]`, or `[-1, -1]`.

## C. Examples

Official examples from LeetCode:

Example 1:

```
Input: nums = [5,7,7,8,8,10], target = 8
Output: [3,4]
```

*Why:* Value `8` appears consecutively at indices `3` and `4`.

Example 2:

```
Input: nums = [5,7,7,8,8,10], target = 6
Output: [-1,-1]
```

*Why:* `6` does not exist anywhere in `nums`.

Example 3:

```
Input: nums = [], target = 0
Output: [-1,-1]
```

*Why:* The input array is empty, so `target` cannot be found.

## D. Brute Force Approach

Loop through `nums` from `0` to `n - 1`. Record the first index where `nums[i] == target` as `first`, and keep updating `last = i` whenever `nums[i] == target`. Return `{first, last}` (both initialized to `-1`).

- **Time Complexity:** `O(n)` — scans the entire array even when `nums` is sorted.
- **Space Complexity:** `O(1)`.
- **Why optimize?** We must achieve `O(log n)` time, and a single linear pass misses the sorted structure.

## E. Optimized Approach

- **Main observation:** Because `nums` is sorted, all occurrences of `target` form a single contiguous block `[first, last]`:
  - `first` is the smallest index where `nums[i] >= target` (**lower bound**).
  - `last + 1` is the smallest index where `nums[i] > target` (**upper bound**).
- **Data structures:** None; C++ STL provides `std::lower_bound` and `std::upper_bound`, both implemented via binary search on random-access iterators.
- **Validation step:** `lower_bound` always returns a valid insertion position even when `target` is absent. So before computing `last`, check `first == nums.size() || nums[first] != target` — if either holds, `target` is missing and we return `{-1, -1}`.
- **Why it works:** Subtracting `1` from `upper_bound` lands exactly on the last element `<= target`. Since we already proved `target` exists at `first`, that last element `<= target` is guaranteed to be the last occurrence of `target`.
- **Beginner intuition:** Think of finding where a word starts and ends in a dictionary: `lower_bound` flips to the first entry *at or after* the word, and `upper_bound` flips to the first entry *strictly after* the word. Stepping back one slot gives the final occurrence.
- **Alternative:** You can write two manual binary search loops (or one helper `findBound(nums, target, isFirst)`) with the exact same `O(log n)` time and `O(1)` space if STL helpers are disallowed in an interview.

## F. Step-by-Step Dry Run

Trace on Example 1: `nums = [5, 7, 7, 8, 8, 10]`, `target = 8`.

**Pass 1 — `lower_bound` (first index with `nums[i] >= 8`):**

| Step | Search Range `[l, r)` | `mid` | `nums[mid]` | Comparison | Action |
| :--- | :---: | :---: | :---: | :--- | :--- |
| 1 | `[0, 6)` | 3 | 8 | `8 >= 8` | `r = 3` |
| 2 | `[0, 3)` | 1 | 7 | `7 < 8` | `l = 2` |
| 3 | `[2, 3)` | 2 | 7 | `7 < 8` | `l = 3` |
| Done | `[3, 3)` | — | — | — | `first = 3` |

Check: `first == 6` (false) and `nums[3] == 8` (target exists!).

**Pass 2 — `upper_bound` (first index with `nums[i] > 8`):**

| Step | Search Range `[l, r)` | `mid` | `nums[mid]` | Comparison | Action |
| :--- | :---: | :---: | :---: | :--- | :--- |
| 1 | `[0, 6)` | 3 | 8 | `8 <= 8` | `l = 4` |
| 2 | `[4, 6)` | 5 | 10 | `10 > 8` | `r = 5` |
| 3 | `[4, 5)` | 4 | 8 | `8 <= 8` | `l = 5` |
| Done | `[5, 5)` | — | — | — | `upper = 5`, `last = 5 - 1 = 4` |

**Result:** `{3, 4}`.

*Empty array check (Example 3):* `nums = []`, `target = 0`. `lower_bound` returns `nums.end()`, so `first = 0 == nums.size()`. The guard immediately returns `{-1, -1}` without out-of-bounds access.

## G. Visual Explanation

```mermaid
flowchart TD
    A["Start: nums (sorted), target"] --> B["first = lower_bound(nums, target)"]
    B --> C{"first == n or nums[first] != target?"}
    C -- "Yes" --> D["Return {-1, -1}"]
    C -- "No" --> E["last = upper_bound(nums, target) - 1"]
    E --> F["Return {first, last}"]
```

*Walkthrough:* The algorithm performs two independent boundary binary searches. A short-circuit guard between them safely handles empty arrays and missing targets, and skips the second search when `target` is absent.

## H. C++ Solution

```cpp
/*
 * Problem: 34. Find First and Last Position of Element in Sorted Array
 * Difficulty: Medium
 * Primary Topic: Binary Search
 * Approach: STL lower_bound and upper_bound for target range
 * Time Complexity: O(log n)
 * Space Complexity: O(1)
 * Link: https://leetcode.com/problems/find-first-and-last-position-of-element-in-sorted-array/
 */

class Solution {
public:
    vector<int> searchRange(vector<int>& nums, int target) {
        int first = lower_bound(nums.begin(), nums.end(), target) - nums.begin();

        if (first == nums.size() || nums[first] != target)
            return {-1, -1};

        int last = upper_bound(nums.begin(), nums.end(), target) - nums.begin() - 1;

        return {first, last};
    }
};
```

**Key blocks explained:**
- `lower_bound(...) - nums.begin()` converts the returned iterator into the 0-based index of the first element `>= target`.
- `if (first == nums.size() || nums[first] != target)` relies on short-circuit `||`: `nums[first]` is only dereferenced when `first < nums.size()`, safely handling empty arrays and targets larger than all elements.
- `upper_bound(...) - nums.begin() - 1` finds the first element strictly greater than `target` and steps back one position to get the last occurrence.

## I. Complexity Analysis

- **Time Complexity:** `O(log n)` — `lower_bound` and `upper_bound` each perform at most `ceil(log2(n)) + 1` comparisons on a `std::vector` (random-access iterators).
- **Space Complexity:** `O(1)` — Only two integer variables (`first`, `last`) and the 2-element return vector are used.

## J. Key Learnings

- **Main DSA concept:** Boundary binary search (`lower_bound` and `upper_bound`).
- **Key observation:** Any range of equal elements in a sorted array is precisely `[lower_bound(target), upper_bound(target))`.
- **Common mistakes:**
  - Dereferencing `nums[first]` before checking `first == nums.size()` (causes UB on empty arrays or when `target > nums.back()`).
  - Expanding linearly left/right after finding one match — that degrades to `O(n)` when all elements equal `target`.
  - Forgetting `- 1` after `upper_bound`.
- **When to reuse this pattern:** Counting occurrences of `target` in a sorted array (`upper - lower`), finding insertion points, or locating start/end boundaries of any monotonic condition.
- **Similar problems:**
  - [First Bad Version](https://leetcode.com/problems/first-bad-version/) (Easy)
  - [Plates Between Candles](https://leetcode.com/problems/plates-between-candles/) (Medium)
  - [Find Target Indices After Sorting Array](https://leetcode.com/problems/find-target-indices-after-sorting-array/) (Easy)
