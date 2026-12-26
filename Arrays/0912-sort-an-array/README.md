## A. Problem Overview

- **Problem:** 912. Sort an Array
- **Difficulty:** Medium
- **Topics & Patterns:** Array, Divide and Conquer, Sorting, Heap (Priority Queue), Merge Sort, Bucket Sort, Radix Sort, Counting Sort
- **LeetCode URL:** [Sort an Array](https://leetcode.com/problems/sort-an-array/)
- **Solution File:** [0912-sort-an-array.cpp](./0912-sort-an-array.cpp)

## B. Understand the Problem

- **What is given?** An integer array `nums` of length between `1` and `5 * 10^4`, with values in `[-5 * 10^4, 5 * 10^4]`.
- **What do we need to find?** The array sorted in non-decreasing (ascending) order.
- **Conditions:** You must **not** use built-in sorting functions, and you must guarantee `O(n log n)` time complexity with as little extra space as possible.
- **Expected output:** The sorted `vector<int>`.

## C. Examples

### Example 1

```
Input: nums = [5,2,3,1]
Output: [1,2,3,5]
Explanation: After sorting the array, the positions of some numbers are not changed (for example, 2 and 3), while the positions of other numbers are changed (for example, 1 and 5).
```

### Example 2

```
Input: nums = [5,1,1,2,0,0]
Output: [0,0,1,1,2,5]
Explanation: Note that the values of nums are not necessarily unique.
```

### Constraints

- `1 <= nums.length <= 5 * 10^(4)`
- `-5 * 10^(4) <= nums[i] <= 5 * 10^(4)`

## D. Brute Force Approach

Simple quadratic sorts like Bubble Sort, Selection Sort, or Insertion Sort repeatedly compare or shift elements until the array is sorted.

- **Time Complexity:** `O(n^2)` — for `n = 5 * 10^4`, this requires roughly `1.25 * 10^9` operations and exceeds time limits.
- **Space Complexity:** `O(1)`.
- **Why optimize?** The problem explicitly requires `O(n log n)` time complexity without built-in helpers.

## E. Optimized Approach

- **Main observation:** A single-element subarray is already sorted. If you recursively split the array into two halves until every piece has size 1, merging two sorted halves takes only linear time using two pointers.
- **Data structures & algorithm:** Recursive top-down **Merge Sort**.
- **Why it works:**
  - Always splits evenly at `mid = left + (right - left) / 2`, guaranteeing recursion depth `ceil(log2 n)` even on already-sorted, reverse-sorted, or all-duplicate inputs (avoiding the `O(n^2)` worst case of naive Quick Sort).
  - Comparing with `nums[i] <= nums[j]` makes the sort **stable** — equal elements preserve their original relative order.
- **Beginner intuition:** Imagine splitting a messy deck of cards in half over and over until you hold single cards, then repeatedly zipping pairs of sorted piles together by always picking the smaller top card.
- **Space trade-off note:** The problem asks for the "smallest space complexity possible." This submitted Merge Sort uses `O(n)` auxiliary space (plus `O(log n)` call stack). If strict `O(1)` auxiliary space is preferred while keeping guaranteed `O(n log n)` worst-case time, **Heap Sort** is the textbook alternative (though it is not stable). Given the bounded value range `[-50000, 50000]`, Counting Sort is also fast in `O(n + K)` time and `O(K)` space.

## F. Step-by-Step Dry Run

Input: `nums = [5, 2, 3, 1]`

| Step | Range `[left, right]` | Action | Array after step |
| --- | --- | --- | --- |
| 1 | `[0, 3]` | Split at `mid = 1` -> `[0, 1]` and `[2, 3]` | `[5, 2, 3, 1]` |
| 2 | `[0, 1]` | Split at `mid = 0` -> `[0, 0]` (`5`) and `[1, 1]` (`2`) | `[5, 2, 3, 1]` |
| 3 | `[0, 1]` | Merge `[5]` and `[2]` -> pick `2`, then `5` | `[2, 5, 3, 1]` |
| 4 | `[2, 3]` | Split at `mid = 2` -> `[2, 2]` (`3`) and `[3, 3]` (`1`) | `[2, 5, 3, 1]` |
| 5 | `[2, 3]` | Merge `[3]` and `[1]` -> pick `1`, then `3` | `[2, 5, 1, 3]` |
| 6 | `[0, 3]` | Merge `[2, 5]` and `[1, 3]` -> compare `2,1` (`1`), `2,3` (`2`), `5,3` (`3`), tail (`5`) | `[1, 2, 3, 5]` |

Final result: **`[1, 2, 3, 5]`**.

## G. Visual Explanation

```mermaid
flowchart TD
    A["[5, 2, 3, 1]"] --> B["[5, 2]"]
    A --> C["[3, 1]"]
    B --> D["[5]"]
    B --> E["[2]"]
    D --> F["Merge -> [2, 5]"]
    E --> F
    C --> G["[3]"]
    C --> H["[1]"]
    G --> I["Merge -> [1, 3]"]
    H --> I
    F --> J["Merge -> [1, 2, 3, 5]"]
    I --> J
```

Top-down recursion breaks the array down to singletons, then each `merge` call zips two sorted halves upward into a single sorted range.

## H. C++ Solution

```cpp
/*
 * Problem: 912. Sort an Array
 * Difficulty: Medium
 * Primary Topic: Arrays
 * Approach: Recursive top-down merge sort
 * Time Complexity: O(n log n)
 * Space Complexity: O(n)
 * Link: https://leetcode.com/problems/sort-an-array/
 */

class Solution {
public:
    void merge(vector<int>& nums, int left, int mid, int right) {
        vector<int> temp;
        int i = left, j = mid + 1;

        while (i <= mid && j <= right) {
            if (nums[i] <= nums[j])
                temp.push_back(nums[i++]);
            else
                temp.push_back(nums[j++]);
        }

        while (i <= mid)
            temp.push_back(nums[i++]);

        while (j <= right)
            temp.push_back(nums[j++]);

        for (int k = 0; k < temp.size(); k++)
            nums[left + k] = temp[k];
    }

    void sort(vector<int>& nums, int left, int right) {
        if (left >= right)
            return;

        int mid = left + (right - left) / 2;

        sort(nums, left, mid);
        sort(nums, mid + 1, right);

        merge(nums, left, mid, right);
    }

    vector<int> sortArray(vector<int>& nums) {
        sort(nums, 0, nums.size() - 1);
        return nums;
    }
};
```

### Key Code Breakdown

- **`sort` (divide):** Base case `left >= right` stops at subarrays of length 0 or 1. Computes overflow-safe `mid = left + (right - left) / 2`, sorts both halves, then merges them.
- **`merge` (conquer):** Uses two pointers `i` and `j` over `[left, mid]` and `[mid + 1, right]`. Copies the smaller front element into `temp` (using `<=` for stability), drains whichever half still has leftovers, and writes `temp` back to `nums[left..right]`.
- **Minor notes:**
  - The member function name `sort` shadows `std::sort` inside class scope (harmless here since no built-in is used).
  - `temp` is allocated per `merge` call; reusing a single `vector<int>` buffer of size `n` (with `reserve`) would reduce repeated heap allocations while keeping the same `O(n)` asymptotic space.

## I. Complexity Analysis

- **Time Complexity:** `O(n log n)` — best, average, and worst case.
  - The recursion tree always has `O(log n)` levels because the split is exact.
  - Across each level, every element is moved into `temp` and copied back once, totaling `O(n)` work per level.
- **Space Complexity:** `O(n)`
  - Auxiliary `temp` vector reaches size `n` during the final top-level merge.
  - Recursion call stack depth is `O(log n)`.

## J. Key Learnings

- **Main DSA concept:** Top-down Merge Sort (Divide and Conquer).
- **Key observation:** Evenly halving guarantees `O(n log n)` worst-case runtime regardless of input distribution (unlike deterministic Quick Sort).
- **Common mistakes:**
  - Using `left == right` as the base case without guarding empty subarrays (`left >= right` is safer).
  - Writing `nums[left + k]` wrong (forgetting the `left` offset when copying `temp` back).
  - Computing `mid = (left + right) / 2` instead of `left + (right - left) / 2`.
- **When to reuse this pattern:** Anytime you need a reliable, stable `O(n log n)` sort or want to augment sorting to count cross-half relationships (like LeetCode 327 and 493).
- **Related problems:**
  - [327. Count of Range Sum](https://leetcode.com/problems/count-of-range-sum/) (Hard)
  - [493. Reverse Pairs](https://leetcode.com/problems/reverse-pairs/) (Hard)
  - [315. Count of Smaller Numbers After Self](https://leetcode.com/problems/count-of-smaller-numbers-after-self/) (Hard)
