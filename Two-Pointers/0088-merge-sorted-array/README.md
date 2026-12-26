# 88. Merge Sorted Array

## A. Problem Overview

- **Problem #:** 88
- **Title:** Merge Sorted Array
- **Difficulty:** Easy
- **Topics & Patterns:** Array, Two Pointers, Sorting
- **LeetCode URL:** https://leetcode.com/problems/merge-sorted-array/
- **C++ Solution:** [0088-merge-sorted-array.cpp](./0088-merge-sorted-array.cpp)

## B. Understand the Problem

- **What is given?** Two sorted (non-decreasing) integer arrays `nums1` and `nums2`, with lengths of valid elements `m` and `n` respectively. `nums1` has total size `m + n` with `n` trailing zeros reserved as buffer space.
- **What do we need to find?** Merge all `m` elements of `nums1` and all `n` elements of `nums2` into a single non-decreasing sequence stored **inside `nums1`**.
- **Conditions:**
  - Modify `nums1` in-place; do not return a new array.
  - Only the first `m` entries of `nums1` contain real data initially.
- **Expected output:** None (`void`), `nums1` holds the merged sorted array.

**Constraints:**

- `nums1.length == m + n`
- `nums2.length == n`
- `0 <= m, n <= 200`
- `1 <= m + n <= 200`
- `-10^(9) <= nums1[i], nums2[j] <= 10^(9)`

## C. Examples

### Example 1

- **Input:** `nums1 = [1,2,3,0,0,0], m = 3, nums2 = [2,5,6], n = 3`
- **Output:** `[1,2,2,3,5,6]`
- **Explanation:** The arrays we are merging are `[1,2,3]` and `[2,5,6]`. The result of the merge is `[1,2,2,3,5,6]`.

### Example 2

- **Input:** `nums1 = [1], m = 1, nums2 = [], n = 0`
- **Output:** `[1]`
- **Explanation:** The arrays we are merging are `[1]` and `[]`. The result of the merge is `[1]`.

### Example 3

- **Input:** `nums1 = [0], m = 0, nums2 = [1], n = 1`
- **Output:** `[1]`
- **Explanation:** The arrays we are merging are `[]` and `[1]`. Because `m = 0`, there are no elements in `nums1`; the `0` is only placeholder space.

## D. Brute Force Approach

Copy `nums2` into the trailing slots of `nums1` and call `std::sort`:

1. For `j` from `0` to `n - 1`, set `nums1[m + j] = nums2[j]`.
2. Call `sort(nums1.begin(), nums1.end())`.

- **Time Complexity:** `O((m + n) log(m + n))`.
- **Space Complexity:** `O(log(m + n))` for `std::sort`'s recursion stack.
- **Why optimization is needed:** It ignores the fact that both arrays are already sorted. We can achieve `O(m + n)` time and `O(1)` space.

## E. Optimized Approach

**Main Observation (Merge Backwards):**

If we try to merge **forward** (smallest first) into `nums1`, we would overwrite unread elements of `nums1` unless we allocate an extra copy array.

Instead, notice that the **back** of `nums1` (`m .. m + n - 1`) is empty buffer space! So merge **from right to left** (largest first):

- `i = m - 1`: last unread element of `nums1`
- `j = n - 1`: last unread element of `nums2`
- `k = m + n - 1`: next write position at the back of `nums1`

At each step, compare `nums1[i]` and `nums2[j]`, write the larger one at `nums1[k]`, and decrement both `k` and the winning pointer.

**Why `k >= i` always holds:** There are always `j + 1 >= 0` slots between `i` and `k` (specifically `k = i + j + 1`), so writing to `nums1[k]` **never overwrites** an unread element of `nums1`!

**After the main loop:**
- If `nums2` runs out first (`j < 0`), all remaining elements in `nums1[0..i]` are **already in their final sorted positions**.
- If `nums1` runs out first (`i < 0`), simply copy the remaining elements of `nums2[0..j]` into `nums1[0..k]`.

**Data Structures Used:** Three integer pointers (`i`, `j`, `k`).

## F. Step-by-Step Dry Run

Trace on **Example 1**: `nums1 = [1, 2, 3, 0, 0, 0]`, `m = 3`, `nums2 = [2, 5, 6]`, `n = 3`.

Initially: `i = 2`, `j = 2`, `k = 5`.

| Step | `i` (`nums1[i]`) | `j` (`nums2[j]`) | `k` | Comparison | Write | `nums1` State |
| :---: | :---: | :---: | :---: | :--- | :--- | :--- |
| 1 | 2 (3) | 2 (6) | 5 | `3 > 6` false | `nums1[5] = 6`, `j=1, k=4` | `[1, 2, 3, 0, 0, 6]` |
| 2 | 2 (3) | 1 (5) | 4 | `3 > 5` false | `nums1[4] = 5`, `j=0, k=3` | `[1, 2, 3, 0, 5, 6]` |
| 3 | 2 (3) | 0 (2) | 3 | `3 > 2` true | `nums1[3] = 3`, `i=1, k=2` | `[1, 2, 3, 3, 5, 6]` |
| 4 | 1 (2) | 0 (2) | 2 | `2 > 2` false | `nums1[2] = 2`, `j=-1, k=1` | `[1, 2, 2, 3, 5, 6]` |
| Stop | 1 | -1 | 1 | `j >= 0` is false | Remaining `nums1[0..1]` already placed! | **`[1, 2, 2, 3, 5, 6]`** |

## G. Visual Explanation

```mermaid
flowchart TD
    A["i = m - 1, j = n - 1, k = m + n - 1"] --> B{"i >= 0 and j >= 0?"}
    B -- "Yes" --> C{"nums1[i] > nums2[j]?"}
    C -- "Yes" --> D["nums1[k--] = nums1[i--]"]
    C -- "No" --> E["nums1[k--] = nums2[j--]"]
    D --> B
    E --> B
    B -- "No" --> F{"j >= 0?"}
    F -- "Yes" --> G["nums1[k--] = nums2[j--]"]
    G --> F
    F -- "No" --> H["Done (nums1 is sorted)"]
```

Filling from the back exploits the trailing buffer space so every element moves directly to its final index in a single pass with zero extra memory.

## H. C++ Solution

```cpp
/*
 * Problem: 88. Merge Sorted Array
 * Difficulty: Easy
 * Primary Topic: Two Pointers
 * Approach: Merge backwards from the end of nums1 in place
 * Time Complexity: O(m + n)
 * Space Complexity: O(1)
 * Link: https://leetcode.com/problems/merge-sorted-array/
 */

class Solution {
public:
    void merge(vector<int>& nums1, int m, vector<int>& nums2, int n) {
        int i = m - 1;
        int j = n - 1;
        int k = m + n - 1;

        while (i >= 0 && j >= 0) {
            if (nums1[i] > nums2[j])
                nums1[k--] = nums1[i--];
            else
                nums1[k--] = nums2[j--];
        }

        while (j >= 0)
            nums1[k--] = nums2[j--];
    }
};
```

**Key Lines Explained:**

- `int i = m - 1; int j = n - 1; int k = m + n - 1;` — starts at the largest element of each array and the very end of `nums1`.
- `while (i >= 0 && j >= 0)` — places the larger of the two tail elements at `nums1[k]`.
- `while (j >= 0)` — finishes copying any leftover elements from `nums2` (crucial for cases like Example 3 where `m == 0`). No `while (i >= 0)` loop is needed because leftover `nums1` elements are already in place.

## I. Complexity Analysis

- **Time Complexity:** `O(m + n)`
  - Each loop iteration decrements `k` by `1` and writes one element into its final position. At most `m + n` writes occur total.
- **Space Complexity:** `O(1)`
  - Only three integer index variables (`i`, `j`, `k`) are allocated.

## J. Key Learnings

- **Main DSA Concept:** Backward two-pointer merge.
- **Key Observation:** When an array has free buffer space at its **end**, iterating **backwards** prevents overwriting unread values.
- **Common Mistakes:**
  - Merging forward without an extra array (overwrites elements of `nums1`).
  - Forgetting the second loop `while (j >= 0)` (fails when `nums2` has smaller elements than all of `nums1`, or when `m == 0`).
- **When to Reuse This Pattern:** Anytime you modify or merge sorted data in-place into a buffer with trailing space (e.g., expanding characters in a string, merging two arrays).
- **Similar Problems:**
  - [Merge Two Sorted Lists](https://leetcode.com/problems/merge-two-sorted-lists/) (Easy)
  - [Squares of a Sorted Array](https://leetcode.com/problems/squares-of-a-sorted-array/) (Easy)
  - [Interval List Intersections](https://leetcode.com/problems/interval-list-intersections/) (Medium)
  - [Take K of Each Character From Left and Right](https://leetcode.com/problems/take-k-of-each-character-from-left-and-right/) (Medium)
