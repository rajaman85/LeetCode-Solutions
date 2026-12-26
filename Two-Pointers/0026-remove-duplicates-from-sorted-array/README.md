# 26. Remove Duplicates from Sorted Array

## A. Problem Overview

- **Problem #:** 26
- **Title:** Remove Duplicates from Sorted Array
- **Difficulty:** Easy
- **Topics & Patterns:** Array, Two Pointers
- **LeetCode URL:** https://leetcode.com/problems/remove-duplicates-from-sorted-array/
- **C++ Solution:** [0026-remove-duplicates-from-sorted-array.cpp](./0026-remove-duplicates-from-sorted-array.cpp)

## B. Understand the Problem

- **What is given?** An integer array `nums` sorted in non-decreasing order.
- **What do we need to find?** The count `k` of distinct elements, while modifying `nums` **in-place** so that its first `k` elements hold each distinct value once in sorted order.
- **Conditions:**
  - Elements beyond index `k - 1` can be anything.
  - Do not need to resize the array.
  - Relative sorted order of distinct elements must be preserved.
- **Expected output:** Return the integer `k` (the custom judge checks `nums[0..k-1]`).

**Constraints:**

- `1 <= nums.length <= 3 * 10^(4)`
- `-100 <= nums[i] <= 100`
- `nums` is sorted in non-decreasing order.

## C. Examples

### Example 1

- **Input:** `nums = [1,1,2]`
- **Output:** `2, nums = [1,2,_]`
- **Explanation:** Your function should return `k = 2`, with the first two elements of `nums` being `1` and `2` respectively. It does not matter what you leave beyond the returned `k` (hence they are underscores).

### Example 2

- **Input:** `nums = [0,0,1,1,1,2,2,3,3,4]`
- **Output:** `5, nums = [0,1,2,3,4,_,_,_,_,_]`
- **Explanation:** Your function should return `k = 5`, with the first five elements of `nums` being `0`, `1`, `2`, `3`, and `4` respectively. It does not matter what you leave beyond the returned `k` (hence they are underscores).

## D. Brute Force Approach

Use an auxiliary ordered set or extra vector:

1. Insert every element of `nums` into a `std::set<int>` (or push into a temporary `vector<int>` whenever the value differs from the last pushed element).
2. Copy the `k` unique elements back into `nums[0..k-1]`.
3. Return `k`.

- **Time Complexity:** `O(n log n)` with `std::set` (or `O(n)` with a temporary vector).
- **Space Complexity:** `O(n)` extra memory.
- **Why optimization is needed:** The problem asks for **in-place** deduplication with `O(1)` extra space.

## E. Optimized Approach

**Main Observation (Slow / Fast Two Pointers):**

Because `nums` is already sorted, **duplicates are always adjacent**. We can maintain two pointers moving left to right:

- `i` (**slow / write pointer**): marks the index of the **last unique element** placed in the deduplicated prefix `nums[0..i]`.
- `j` (**fast / read pointer**): scans every element from `1` to `n - 1`.

Whenever `nums[j] != nums[i]`, we have discovered a new unique value:
1. Advance `i` by `1`.
2. Overwrite `nums[i] = nums[j]`.

When `nums[j] == nums[i]`, it is a duplicate, so simply skip it and let `j` move on.

**Data Structures Used:** None beyond two integer indices `i` and `j`.

**Beginner Intuition:** Think of `nums[0..i]` as your "clean tray" containing unique items seen so far. `j` inspects each item down the conveyor belt; whenever `j` finds something different from the last item on the tray, you place it next on the tray.

## F. Step-by-Step Dry Run

Trace on **Example 2**: `nums = [0, 0, 1, 1, 1, 2, 2, 3, 3, 4]`.

Initially: `i = 0` (`nums[0] = 0`).

| `j` | `nums[j]` | `nums[i]` | `nums[j] != nums[i]`? | Action | `i` | Prefix `nums[0..i]` |
| :---: | :---: | :---: | :---: | :--- | :---: | :--- |
| 1 | 0 | 0 | No | Skip duplicate | 0 | `[0]` |
| 2 | 1 | 0 | Yes | `i++` (1), `nums[1] = 1` | 1 | `[0, 1]` |
| 3 | 1 | 1 | No | Skip duplicate | 1 | `[0, 1]` |
| 4 | 1 | 1 | No | Skip duplicate | 1 | `[0, 1]` |
| 5 | 2 | 1 | Yes | `i++` (2), `nums[2] = 2` | 2 | `[0, 1, 2]` |
| 6 | 2 | 2 | No | Skip duplicate | 2 | `[0, 1, 2]` |
| 7 | 3 | 2 | Yes | `i++` (3), `nums[3] = 3` | 3 | `[0, 1, 2, 3]` |
| 8 | 3 | 3 | No | Skip duplicate | 3 | `[0, 1, 2, 3]` |
| 9 | 4 | 3 | Yes | `i++` (4), `nums[4] = 4` | 4 | `[0, 1, 2, 3, 4]` |

Return `i + 1 = 4 + 1 = 5`. First 5 elements are `[0, 1, 2, 3, 4]`.

## G. Visual Explanation

```mermaid
flowchart TD
    A["Initialize i = 0, j = 1"] --> B{"j < nums.size()?"}
    B -- "No" --> F["Return i + 1"]
    B -- "Yes" --> C{"nums[j] != nums[i]?"}
    C -- "No (duplicate)" --> E["j++"]
    C -- "Yes (new unique)" --> D["i++, nums[i] = nums[j]"]
    D --> E
    E --> B
```

`i` trails behind `j`, never moving past it, so overwriting `nums[i]` only replaces already-inspected values (duplicates) and never destroys unread elements.

## H. C++ Solution

```cpp
/*
 * Problem: 26. Remove Duplicates from Sorted Array
 * Difficulty: Easy
 * Primary Topic: Two Pointers
 * Approach: Slow/fast pointers overwriting duplicates in place
 * Time Complexity: O(n)
 * Space Complexity: O(1)
 * Link: https://leetcode.com/problems/remove-duplicates-from-sorted-array/
 */

class Solution {
public:
    int removeDuplicates(vector<int>& nums) {
        int i = 0;

        for (int j = 1; j < nums.size(); j++) {
            if (nums[j] != nums[i]) {
                i++;
                nums[i] = nums[j];
            }
        }

        return i + 1;
    }
};
```

**Key Lines Explained:**

- `int i = 0;` — the first element is always unique, so it starts the clean prefix.
- `for (int j = 1; j < nums.size(); j++)` — scans remaining elements in a single pass.
- `if (nums[j] != nums[i])` — compares against the last accepted unique value; works only because `nums` is sorted.
- `return i + 1;` — converts the 0-based last index into the count of unique elements.
- **Minor Edge-Case Note:** Because constraints guarantee `nums.length >= 1`, returning `i + 1` is always exact. If called outside these constraints on an empty array, an explicit `if (nums.empty()) return 0;` guard would be needed.

## I. Complexity Analysis

- **Time Complexity:** `O(n)`
  - The fast pointer `j` visits each element from `1` to `n - 1` exactly once, doing `O(1)` work per element.
- **Space Complexity:** `O(1)`
  - Modifies `nums` in-place using only two integer pointers.

## J. Key Learnings

- **Main DSA Concept:** Same-direction slow/fast two pointers (read/write compaction).
- **Key Observation:** In a sorted array, checking whether `nums[j]` is new only requires comparing it with `nums[i]` (the last kept element).
- **Common Mistakes:**
  - Returning `i` instead of `i + 1`.
  - Trying to erase duplicates with `nums.erase(...)` inside a loop (causes `O(n^2)` shifting time).
  - Forgetting that this trick only works when the input is sorted.
- **When to Reuse This Pattern:** Anytime you filter or compact an array in-place while maintaining relative order (e.g., Remove Element, Move Zeroes, Remove Duplicates II).
- **Similar Problems:**
  - [Remove Element](https://leetcode.com/problems/remove-element/) (Easy)
  - [Remove Duplicates from Sorted Array II](https://leetcode.com/problems/remove-duplicates-from-sorted-array-ii/) (Medium)
  - [Apply Operations to an Array](https://leetcode.com/problems/apply-operations-to-an-array/) (Easy)
  - [Sum of Distances](https://leetcode.com/problems/sum-of-distances/) (Medium)
