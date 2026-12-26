## A. Problem Overview

- **Problem:** 35. Search Insert Position
- **Difficulty:** Easy
- **Topics & Patterns:** Array, Binary Search
- **LeetCode URL:** [Search Insert Position](https://leetcode.com/problems/search-insert-position/)
- **Solution File:** [0035-search-insert-position.cpp](./0035-search-insert-position.cpp)

## B. Understand the Problem

- **What is given?** A sorted array `nums` of **distinct** integers in ascending order and an integer `target`.
- **What do we need to find?** The index of `target` if it exists in `nums`; otherwise, the index where `target` would be inserted so that `nums` remains sorted.
- **Key conditions / constraints:**
  - `1 <= nums.length <= 10^4`
  - `-10^4 <= nums[i], target <= 10^4`
  - All elements in `nums` are distinct and sorted ascending.
  - Required runtime complexity: **O(log n)**.
- **Expected output:** A single integer in the range `[0, nums.length]`.

## C. Examples

Official examples from LeetCode:

Example 1:

```
Input: nums = [1,3,5,6], target = 5
Output: 2
```

*Why:* `5` is already present at index `2`.

Example 2:

```
Input: nums = [1,3,5,6], target = 2
Output: 1
```

*Why:* `2` is not in the array; inserting it between `1` (index `0`) and `3` (index `1`) places it at index `1`.

Example 3:

```
Input: nums = [1,3,5,6], target = 7
Output: 4
```

*Why:* `7` is larger than every element, so it would be appended at index `4` (the length of the array).

## D. Brute Force Approach

Iterate from `i = 0` to `n - 1`. Return `i` as soon as `nums[i] >= target`. If the loop finishes without returning, `target` is larger than every element, so return `n`.

- **Time Complexity:** `O(n)`.
- **Space Complexity:** `O(1)`.
- **Why optimize?** The problem specifically asks for an `O(log n)` algorithm.

## E. Optimized Approach

- **Main observation:** The answer is simply the **first index `i` where `nums[i] >= target`** (or `n` if none exists) — the exact definition of `lower_bound`.
- **Data structures:** Just three integer variables: `left`, `right`, and `mid`.
- **Loop invariant (why returning `left` works):** Throughout the `while (left <= right)` loop:
  - Every element strictly **before** `left` is strictly **less than** `target`.
  - Every element strictly **after** `right` is strictly **greater than** `target`.
- When the target is not found, the loop ends with `left == right + 1`. At that exact moment, everything at index `< left` is `< target`, and everything at index `>= left` is `> target`. Therefore, `left` is always the exact sorted insertion position (including `0` when `target < nums[0]` and `n` when `target > nums[n - 1]`).
- **Note:** Using STL `lower_bound(nums.begin(), nums.end(), target) - nums.begin()` accomplishes the same task in one line, with identical `O(log n)` time and `O(1)` space.

## F. Step-by-Step Dry Run

Trace on Example 2: `nums = [1, 3, 5, 6]`, `target = 2`.

| Step | `left` | `right` | `mid` | `nums[mid]` | Comparison with `target = 2` | Action |
| :--- | :---: | :---: | :---: | :---: | :--- | :--- |
| 1 | 0 | 3 | 1 | 3 | `3 > 2` | `right = mid - 1 = 0` |
| 2 | 0 | 0 | 0 | 1 | `1 < 2` | `left = mid + 1 = 1` |
| End | 1 | 0 | — | — | `left > right` (loop stops) | Return `left = 1` |

*Check Example 3 (`target = 7`):*
- Step 1: `left=0, right=3, mid=1` (`3 < 7`) -> `left = 2`.
- Step 2: `left=2, right=3, mid=2` (`5 < 7`) -> `left = 3`.
- Step 3: `left=3, right=3, mid=3` (`6 < 7`) -> `left = 4`.
- Loop stops (`4 > 3`) -> Return `left = 4`.

## G. Visual Explanation

```mermaid
flowchart TD
    A["Start: left = 0, right = n - 1"] --> B{"left <= right?"}
    B -- "No" --> E["Return left (insertion index)"]
    B -- "Yes" --> C["mid = left + (right - left) / 2"]
    C --> D{"Compare nums[mid] vs target"}
    D -- "==" --> F["Return mid"]
    D -- "<" --> G["left = mid + 1"]
    D -- ">" --> H["right = mid - 1"]
    G --> B
    H --> B
```

*Walkthrough:* Binary search maintains the invariant that `left` never passes any element `>= target` and `right` never goes below any element `<= target`. When the pointers cross, `left` points directly to the insertion index.

## H. C++ Solution

```cpp
/*
 * Problem: 35. Search Insert Position
 * Difficulty: Easy
 * Primary Topic: Binary Search
 * Approach: Standard binary search returning insertion index
 * Time Complexity: O(log n)
 * Space Complexity: O(1)
 * Link: https://leetcode.com/problems/search-insert-position/
 */

class Solution {
public:
    int searchInsert(vector<int>& nums, int target) {
        int left =0, right=nums.size()-1;

        while(left<=right){
            int mid=left+(right - left)/2;

            if(nums[mid]==target) return mid;

            else if(nums[mid]<target) {
                left=mid+1;
            }else{
                right=mid-1;
            }
        }
        return left;
    }
};
```

**Key blocks explained:**
- `int mid = left + (right - left) / 2;` prevents overflow compared to `(left + right) / 2`.
- `while (left <= right)` ensures even single-element windows (`left == right`) are tested before terminating.
- `return left;` works for all miss cases: smaller than minimum (`left = 0`), in-between (`left` lands on the first element larger than `target`), and larger than maximum (`left = nums.size()`).

## I. Complexity Analysis

- **Time Complexity:** `O(log n)` — Each iteration halves the remaining search interval `[left..right]`.
- **Space Complexity:** `O(1)` — Uses only three integer variables.

## J. Key Learnings

- **Main DSA concept:** Standard binary search and its loop-termination invariant.
- **Key observation:** When a standard `while (left <= right)` binary search finishes without an exact match, `left` is always the exact `lower_bound` insertion index.
- **Common mistakes:**
  - Returning `right` or `-1` instead of `left` when `target` is absent.
  - Using `while (left < right)` without handling the case where `target` belongs at index `nums.size()`.
- **When to reuse this pattern:** Any sorted-array lookup asking for "exact match or where it would fit / first element >= target."
- **Similar problems:**
  - [First Bad Version](https://leetcode.com/problems/first-bad-version/) (Easy)
  - [Minimum Operations to Exceed Threshold Value I](https://leetcode.com/problems/minimum-operations-to-exceed-threshold-value-i/) (Easy)
