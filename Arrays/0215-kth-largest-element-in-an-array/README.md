# 215. Kth Largest Element in an Array

## A. Problem Overview

| Field | Value |
| :--- | :--- |
| **Problem Number** | 215 |
| **Title** | Kth Largest Element in an Array |
| **Difficulty** | Medium |
| **Topics & Patterns** | Array, Divide and Conquer, Sorting, Heap (Priority Queue), Quickselect |
| **LeetCode URL** | https://leetcode.com/problems/kth-largest-element-in-an-array/ |
| **C++ Solution** | [`0215-kth-largest-element-in-an-array.cpp`](./0215-kth-largest-element-in-an-array.cpp) |

## B. Understand the Problem

- **What is given?** An unsorted integer array `nums` and an integer `k` (`1 <= k <= nums.length`).
- **What do we need to find?** The `k`-th **largest** element when viewed in sorted order.
- **Conditions:**
  - Duplicates count separately (it is the `k`-th largest element in sorted order, **not** the `k`-th distinct element).
  - Follow-up question: Can you solve it **without** fully sorting the array?
- **Expected output:** A single integer equal to the `k`-th largest value.

## C. Examples

**Example 1:**
```text
Input: nums = [3,2,1,5,6,4], k = 2
Output: 5
```

**Example 2:**
```text
Input: nums = [3,2,3,1,2,4,5,5,6], k = 4
Output: 4
```

**Constraints:**
- `1 <= k <= nums.length <= 10^(5)`
- `-10^(4) <= nums[i] <= 10^(4)`

## D. Brute Force Approach

1. Sort `nums` in descending order using `std::sort(nums.begin(), nums.end(), greater<int>())`.
2. Return `nums[k - 1]`.

- **Time Complexity:** `O(n log n)` — sorts the entire array even though we only care about one position.
- **Space Complexity:** `O(1)`–`O(log n)` depending on sort implementation.
- **Why optimization is needed:** We don't need the exact relative ordering of the other `n - 1` elements — just the element that belongs at index `k - 1` in descending order.

## E. Optimized Approach

The submitted solution uses **Quickselect via C++ STL's `std::nth_element`**!

- **Main observation (Partitioning):** Like Quicksort, pick a pivot and partition the array into elements `>= pivot` (on the left, using `greater<int>()`) and elements `<= pivot` (on the right).
  - If the pivot lands at index `k - 1`, we are immediately done!
  - If it lands **after** `k - 1`, recurse/loop only on the **left** side.
  - If it lands **before** `k - 1`, recurse/loop only on the **right** side.
- **Why this beats full sorting:** Because we discard roughly half the array at each step instead of recursing on both halves, the work forms a geometric series: `n + n/2 + n/4 + ... ≈ 2n = O(n)` average time!
- **Why `greater<int>()` is passed:** By default `std::nth_element` uses `<` (ascending order), which finds the `k`-th *smallest* element. Passing `greater<int>()` reverses the ordering so `nums.begin() + k - 1` holds the `k`-th *largest* element.
- **Alternative approaches worth knowing:**
  - **Min-heap of size `k`:** `O(n log k)` time, `O(k)` space — ideal when `k` is much smaller than `n` or elements arrive in a stream.
  - **Counting sort:** Because `-10^4 <= nums[i] <= 10^4`, a frequency array of size `20,001` solves it in guaranteed `O(n + R)` time and `O(R)` space.

## F. Step-by-Step Dry Run

Tracing **Example 1**: `nums = [3, 2, 1, 5, 6, 4]`, `k = 2`:

| Step | Action | Target Index `k - 1` | Partition Invariant |
| :---: | :--- | :---: | :--- |
| 1 | Call `nth_element(begin, begin + 1, end, greater<int>())` | `1` | Reorders `nums` in place using `>` |
| 2 | Suppose pivot partitions around `5` | `1` | `nums[0] >= 5` (`{6}`), `nums[1] == 5`, `nums[2..5] <= 5` (`{3, 2, 1, 4}` in any order) |
| 3 | Read `nums[k - 1]` = `nums[1]` | `1` | Returns **`5`** |

*(The exact internal pivot choices of `std::nth_element` vary across standard library implementations; only the partition guarantee around `nums[k - 1]` is fixed.)*

On **Example 2** (`nums = [3, 2, 3, 1, 2, 4, 5, 5, 6]`, `k = 4`): descending sorted order is `[6, 5, 5, 4, 3, 3, 2, 2, 1]`, so index `k - 1 = 3` holds **`4`**.

## G. Visual Explanation

```mermaid
flowchart TD
    A["Input: nums, k"] --> B["Call std::nth_element targeting index k - 1 with greater<int>()"]
    B --> C["Left slice [0 .. k - 2]: all elements >= nums[k - 1]"]
    B --> D["Target slot nums[k - 1]: exact kth largest value"]
    B --> E["Right slice [k .. n - 1]: all elements <= nums[k - 1]"]
    D --> F["Return nums[k - 1]"]
```

Unlike full sorting, `std::nth_element` only guarantees the partial partition around index `k - 1`, leaving both halves unsorted and saving the `log n` factor on average.

## H. C++ Solution

```cpp
/*
 * Problem: 215. Kth Largest Element in an Array
 * Difficulty: Medium
 * Primary Topic: Arrays
 * Approach: Quickselect using STL std::nth_element
 * Time Complexity: O(n) avg, O(n^2) worst
 * Space Complexity: O(1)
 * Link: https://leetcode.com/problems/kth-largest-element-in-an-array/
 */

class Solution {
public:
    int findKthLargest(vector<int>& nums, int k) {
        nth_element(nums.begin(), nums.begin() + k - 1, nums.end(), greater<int>());
        return nums[k - 1];
    }
};
```

**Line-by-line walkthrough:**
- `nums.begin() + k - 1` converts 1-indexed `k` into a 0-indexed iterator pointing to the target slot.
- `greater<int>()` switches comparison from ascending to descending order.
- After `nth_element` finishes, `nums[k - 1]` is guaranteed to be the exact element that would occupy position `k - 1` if `nums` were fully sorted descending.
- `return nums[k - 1];` returns that value directly.

## I. Complexity Analysis

- **Time Complexity:** `O(n)` average
  - The C++ standard guarantees `std::nth_element` runs in **`O(n)` time on average**.
  - Textbook naive Quickselect is `O(n^2)` in the worst case (poor pivots on adversarial or duplicate-heavy inputs). Note that modern STL implementations like GCC's `libstdc++` implement **Introselect** (falling back to median-of-medians / heap-based selection), giving guaranteed `O(n)` worst-case time in practice.
- **Space Complexity:** `O(1)` auxiliary (or `O(log n)` recursion stack inside Introselect, depending on the library implementation; note `nums` is modified in place).

## J. Key Learnings

- **Main DSA concept:** **Quickselect / Partial Selection** (`std::nth_element` / Introselect).
- **Key observation:** Asking for the `k`-th largest element does **not** require sorting the entire array — partitioning around a single rank suffices.
- **Common mistakes:**
  - Off-by-one error: passing `nums.begin() + k` instead of `nums.begin() + k - 1`.
  - Forgetting `greater<int>()` (returning the `k`-th smallest instead of `k`-th largest — alternatively use index `n - k` with default ascending order).
  - Using a set and accidentally discarding duplicates.
- **Interview caveat:** Some interviewers expect you to implement Quickselect (using 3-way Dutch National Flag partition to handle duplicates cleanly!) or a size-`k` min-heap manually instead of calling `std::nth_element`.
- **When to reuse this pattern:** Finding medians, percentiles, top-`k` cutoffs, or `k` closest points where full order isn't needed.
- **Similar problems:**
  - [Wiggle Sort II](https://leetcode.com/problems/wiggle-sort-ii/) (Medium)
  - [Top K Frequent Elements](https://leetcode.com/problems/top-k-frequent-elements/) (Medium)
  - [Third Maximum Number](https://leetcode.com/problems/third-maximum-number/) (Easy)
  - [Kth Largest Element in a Stream](https://leetcode.com/problems/kth-largest-element-in-a-stream/) (Easy)
