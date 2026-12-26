## A. Problem Overview

- **Problem:** 33. Search in Rotated Sorted Array
- **Difficulty:** Medium
- **Topics & Patterns:** Array, Binary Search (Modified Binary Search)
- **LeetCode URL:** [Search in Rotated Sorted Array](https://leetcode.com/problems/search-in-rotated-sorted-array/)
- **Solution File:** [0033-search-in-rotated-sorted-array.cpp](./0033-search-in-rotated-sorted-array.cpp)
- **Interactive Visualization:** [visualization.html](./visualization.html)

## B. Understand the Problem

- **What is given?** An integer array `nums` of **distinct** values that was originally sorted in ascending order, then possibly left-rotated at some unknown pivot index `k` (`1 <= k < nums.length`), plus an integer `target`.
- **What do we need to find?** The 0-based index of `target` in `nums`, or `-1` if it does not exist.
- **Key conditions / constraints:**
  - `1 <= nums.length <= 5000`
  - `-10^4 <= nums[i], target <= 10^4`
  - All elements in `nums` are unique.
  - Required runtime complexity: **O(log n)**.
- **Expected output:** A single integer — the index of `target` if present, otherwise `-1`.

## C. Examples

Official examples from LeetCode:

Example 1:

```
Input: nums = [4,5,6,7,0,1,2], target = 0
Output: 4
```

*Why:* `0` appears at index `4` after the sorted array `[0,1,2,4,5,6,7]` was rotated left by 4 positions (note: the statement illustrates rotating by 3 indices as an example; here index 0 holds `4` and `0` sits at index 4).

Example 2:

```
Input: nums = [4,5,6,7,0,1,2], target = 3
Output: -1
```

*Why:* `3` is not present anywhere in `nums`, so we return `-1`.

Example 3:

```
Input: nums = [1], target = 0
Output: -1
```

*Why:* The single-element array contains only `1`, which does not equal `0`.

## D. Brute Force Approach

Scan the array linearly from index `0` to `n - 1` and return the index `i` as soon as `nums[i] == target`. If the loop completes without finding `target`, return `-1`.

- **Time Complexity:** `O(n)` — checks up to every element.
- **Space Complexity:** `O(1)` — only a loop variable is needed.
- **Why optimize?** The problem explicitly requires `O(log n)` runtime, and linear search ignores the fact that the array is composed of two sorted halves.

## E. Optimized Approach

- **Main observation:** When you cut a rotated sorted array with **distinct** elements at any midpoint `mid`, **at least one half** — either `[left..mid]` or `[mid..right]` — is guaranteed to be strictly sorted.
- **Data structures:** None beyond three integer pointers (`left`, `right`, `mid`).
- **How to identify the sorted half:**
  - Compare `nums[left] <= nums[mid]`.
    - If **true**, the left half `[left..mid]` is sorted (the `<=` also handles the case `left == mid`, when the left half has length 1).
    - If **false**, the pivot lies in `[left..mid]`, so the right half `[mid..right]` must be sorted.
- **How to decide which half to discard:**
  - If the **left half** is sorted, check whether `target` lies inside `[nums[left], nums[mid])`. If so, move `right = mid - 1`; otherwise discard the left half with `left = mid + 1`.
  - If the **right half** is sorted, check whether `target` lies inside `(nums[mid], nums[right]]`. If so, move `left = mid + 1`; otherwise discard the right half with `right = mid - 1`.
- **Why it works:** Because one half is strictly ordered, a simple range check reliably tells us whether `target` *can* live in that sorted half. If it cannot, `target` can only be in the other half, letting us cut the search space in half every iteration.
- **Alternative approach:** A two-pass solution first finds the rotation pivot (as in LeetCode 153) in `O(log n)`, then runs standard binary search on the appropriate sorted segment. Both are `O(log n)` time and `O(1)` space; the single-pass approach used here is shorter and avoids an extra loop.

## F. Step-by-Step Dry Run

Trace on Example 1: `nums = [4, 5, 6, 7, 0, 1, 2]`, `target = 0`.

| Step | `left` | `right` | `mid` | `nums[left]` | `nums[mid]` | `nums[right]` | Sorted Half | Range Check | Action |
| :--- | :---: | :---: | :---: | :---: | :---: | :---: | :---: | :--- | :--- |
| 1 | 0 | 6 | 3 | 4 | 7 | 2 | Left (`4 <= 7`) | `0 in [4, 7)`? No | `left = mid + 1 = 4` |
| 2 | 4 | 6 | 5 | 0 | 1 | 2 | Left (`0 <= 1`) | `0 in [0, 1)`? Yes | `right = mid - 1 = 4` |
| 3 | 4 | 4 | 4 | 0 | 0 | 0 | Match | `nums[4] == 0` | Return `4` |

Let's also quickly check Example 2 (`target = 3`):
- Step 1: `left=0, right=6, mid=3` (`7`). Left half `[4,7]` sorted; `3` not in `[4,7)` -> `left = 4`.
- Step 2: `left=4, right=6, mid=5` (`1`). Left half `[0,1]` sorted; `3` not in `[0,1)` -> `left = 6`.
- Step 3: `left=6, right=6, mid=6` (`2`). Left half `[2,2]` sorted; `3` not in `[2,2)` -> `left = 7`.
- Loop terminates (`7 > 6`) -> Return `-1`.

## G. Visual Explanation

[Open interactive visualization](./visualization.html)

```mermaid
flowchart TD
    A["Start: left = 0, right = n - 1"] --> B{"left <= right?"}
    B -- "No" --> Z["Return -1"]
    B -- "Yes" --> C["mid = left + (right - left) / 2"]
    C --> D{"nums[mid] == target?"}
    D -- "Yes" --> Y["Return mid"]
    D -- "No" --> E{"nums[left] <= nums[mid]?"}
    E -- "Yes (left sorted)" --> F{"nums[left] <= target < nums[mid]?"}
    F -- "Yes" --> G["right = mid - 1"]
    F -- "No" --> H["left = mid + 1"]
    E -- "No (right sorted)" --> I{"nums[mid] < target <= nums[right]?"}
    I -- "Yes" --> H
    I -- "No" --> G
    G --> B
    H --> B
```

*Walkthrough:* Each loop iteration inspects `mid`, checks for an exact hit, determines which side of `mid` is monotonically sorted, and tests whether `target` falls within that sorted range to safely discard half the array.

## H. C++ Solution

```cpp
/*
 * Problem: 33. Search in Rotated Sorted Array
 * Difficulty: Medium
 * Primary Topic: Binary Search
 * Approach: Modified binary search identifying the sorted half each step
 * Time Complexity: O(log n)
 * Space Complexity: O(1)
 * Link: https://leetcode.com/problems/search-in-rotated-sorted-array/
 */

class Solution {
public:
    int search(vector<int>& nums, int target) {
        int left = 0, right = nums.size() - 1;

        while (left <= right) {
            int mid = left + (right - left) / 2;

            if (nums[mid] == target)
                return mid;

            if (nums[left] <= nums[mid]) {
                if (target >= nums[left] && target < nums[mid])
                    right = mid - 1;
                else
                    left = mid + 1;
            }
            else {
                if (target > nums[mid] && target <= nums[right])
                    left = mid + 1;
                else
                    right = mid - 1;
            }
        }

        return -1;
    }
};
```

**Key blocks explained:**
- `int mid = left + (right - left) / 2;` computes the midpoint safely without potential signed integer overflow.
- `if (nums[left] <= nums[mid])` checks whether `[left..mid]` is sorted. Using `<=` (not `<`) is essential when `left == mid` (a 1- or 2-element window) so we treat that single element as the sorted left half instead of mistakenly jumping into the `else` branch.
- The inner range checks use inclusive bounds on `nums[left]` / `nums[right]` and strict bounds on `nums[mid]` because `nums[mid] == target` was already ruled out.

## I. Complexity Analysis

- **Time Complexity:** `O(log n)` — Every iteration discards roughly half of the remaining `[left..right]` search interval using constant-time comparisons, so the loop executes at most `floor(log2(n)) + 1` times.
- **Space Complexity:** `O(1)` — Only three integer variables (`left`, `right`, `mid`) are allocated regardless of input size.

## J. Key Learnings

- **Main DSA concept:** Modified binary search on a partially sorted (rotated) array.
- **Key observation:** Rotation creates at most one break in monotonicity, so splitting at any `mid` leaves at least one half completely sorted.
- **Common mistakes:**
  - Writing `nums[left] < nums[mid]` instead of `<=`, which fails when `left == mid` (e.g., `nums = [3, 1], target = 1`).
  - Forgetting `>=` on `nums[left]` or `<=` on `nums[right]` in the range checks, accidentally skipping boundary targets.
  - Using this logic directly when duplicates exist (duplicates can make `nums[left] == nums[mid] == nums[right]`, requiring Problem 81's extra shrink step).
- **When to reuse this pattern:** Whenever a sorted array is shifted/rotated once, or whenever a binary search decision can be rescued by identifying one guaranteed-monotonic half.
- **Similar problems:**
  - [Search in Rotated Sorted Array II](https://leetcode.com/problems/search-in-rotated-sorted-array-ii/) (Medium)
  - [Find Minimum in Rotated Sorted Array](https://leetcode.com/problems/find-minimum-in-rotated-sorted-array/) (Medium)
  - [Pour Water Between Buckets to Make Water Levels Equal](https://leetcode.com/problems/pour-water-between-buckets-to-make-water-levels-equal/) (Medium)
