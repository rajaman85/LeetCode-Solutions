## A. Problem Overview

- **Problem:** 493. Reverse Pairs
- **Difficulty:** Hard
- **Topics & Patterns:** Array, Binary Search, Divide and Conquer, Binary Indexed Tree, Segment Tree, Merge Sort, Ordered Set, Treap
- **LeetCode URL:** [Reverse Pairs](https://leetcode.com/problems/reverse-pairs/)
- **Solution File:** [0493-reverse-pairs.cpp](./0493-reverse-pairs.cpp)

## B. Understand the Problem

- **What is given?** An integer array `nums` of length up to `5 * 10^4`, whose values can span the entire 32-bit signed integer range.
- **What do we need to find?** The number of **reverse pairs** `(i, j)` in `nums`.
- **Conditions:** A pair `(i, j)` counts if `0 <= i < j < nums.length` and `nums[i] > 2 * nums[j]`. Notice that `2 * nums[j]` can overflow a 32-bit `int`!
- **Expected output:** A single integer giving the total count of reverse pairs.

## C. Examples

### Example 1

```
Input: nums = [1,3,2,3,1]
Output: 2
Explanation: The reverse pairs are:
(1, 4) --> nums[1] = 3, nums[4] = 1, 3 > 2 * 1
(3, 4) --> nums[3] = 3, nums[4] = 1, 3 > 2 * 1
```

### Example 2

```
Input: nums = [2,4,3,5,1]
Output: 3
Explanation: The reverse pairs are:
(1, 4) --> nums[1] = 4, nums[4] = 1, 4 > 2 * 1
(2, 4) --> nums[2] = 3, nums[4] = 1, 3 > 2 * 1
(3, 4) --> nums[3] = 5, nums[4] = 1, 5 > 2 * 1
```

### Constraints

- `1 <= nums.length <= 5 * 10^(4)`
- `-2^(31) <= nums[i] <= 2^(31) - 1`

## D. Brute Force Approach

1. Loop `i` from `0` to `n - 1`.
2. Loop `j` from `i + 1` to `n - 1`.
3. If `(long long)nums[i] > 2LL * nums[j]`, increment `count`.

- **Time Complexity:** `O(n^2)` — up to `1.25 * 10^9` comparisons for `n = 5 * 10^4`, too slow.
- **Space Complexity:** `O(1)`.
- **Why optimize?** Checking every `(i, j)` individually ignores ordering. Sorting halves lets us count many right-half partners at once in linear time per level.

## E. Optimized Approach

- **Main observation:** Unlike classic inversion counting (`nums[i] > nums[j]`), the condition here is `nums[i] > 2 * nums[j]`, so we cannot easily count *during* the merge comparison itself. Instead, we **separate the counting pass from the merge pass** inside Merge Sort.
- **Data structures & algorithm:** Top-down **Merge Sort** with a two-pointer cross-half count before each merge.
- **Why it works:**
  1. Recursively sort and count reverse pairs inside `[left, mid]` and `[mid + 1, right]`.
  2. Every element in the left half originally came before every element in the right half, so internal sorting never invalidates cross-half index order (`i < j`).
  3. Initialize `j = mid + 1`. For each `i` from `left` to `mid`:
     - Advance `j` while `j <= right && (long long)nums[i] > 2LL * nums[j]`.
     - Because `nums[left..mid]` is sorted ascending, `nums[i]` only grows, so every `nums[mid+1 .. j-1]` that worked for `i - 1` also works for `i`. We never move `j` backward!
     - Add `j - (mid + 1)` to `count`.
  4. Merge the two sorted halves back into `nums[left..right]`.
- **Beginner intuition:** Decoupling the count step from the merge step turns a tricky inequality into a clean two-pointer scan over two already-sorted lists.
- **Textbook alternatives:** Coordinate compression with a Fenwick Tree (Binary Indexed Tree) or Segment Tree also solves this in `O(n log n)` time without modifying the input array.

## F. Step-by-Step Dry Run

Input: `nums = [1, 3, 2, 3, 1]`

| Call `[left, right]` | Left (sorted) | Right (sorted) | Counting scan (`nums[i] > 2 * nums[j]`) | Cross count | Merged | Total returned |
| --- | --- | --- | --- | --- | --- | --- |
| `[0, 1]` | `[1]` | `[3]` | `i=0 (1)`: `1 > 6` false -> `j=1`, add `0` | `0` | `[1, 3]` | `0` |
| `[0, 2]` | `[1, 3]` | `[2]` | `i=0 (1)`: `1 > 4` false. `i=1 (3)`: `3 > 4` false. | `0` | `[1, 2, 3]` | `0` |
| `[3, 4]` | `[3]` | `[1]` | `i=3 (3)`: `3 > 2` true -> `j=5`, add `1` | `1` | `[1, 3]` | `1` |
| `[0, 4]` | `[1, 2, 3]` | `[1, 3]` | `i=0 (1)`: `1 > 2` false (`j=3`, +0). `i=1 (2)`: `2 > 2` false (`j=3`, +0). `i=2 (3)`: `3 > 2` true, `3 > 6` false (`j=4`, +1). | `1` | `[1, 1, 2, 3, 3]` | `0 + 1 + 1 = 2` |

Final result: **2** — matching `(1, 4)` and `(3, 4)`.

## G. Visual Explanation

```mermaid
flowchart TD
    A["nums = [1, 3, 2, 3, 1]"] --> B["[0, 2]: [1, 3, 2]"]
    A --> C["[3, 4]: [3, 1]"]
    B --> D["Cross count: 0 -> sorted [1, 2, 3]"]
    C --> E["Cross count: 1 (3 > 2*1) -> sorted [1, 3]"]
    D --> F["Two-pointer scan: i=2 (3) beats j=3 (1) -> +1"]
    E --> F
    F --> G["Merge -> [1, 1, 2, 3, 3], total = 2"]
```

Both sub-ranges are sorted and counted recursively first; then the root scans `i` across `[1, 2, 3]` against `j` in `[1, 3]` to pick up the remaining cross-half reverse pair before merging.

## H. C++ Solution

```cpp
/*
 * Problem: 493. Reverse Pairs
 * Difficulty: Hard
 * Primary Topic: Arrays
 * Approach: Merge sort counting cross-half pairs with nums[i] > 2 * nums[j]
 * Time Complexity: O(n log n)
 * Space Complexity: O(n)
 * Link: https://leetcode.com/problems/reverse-pairs/
 */

class Solution {
public:
    int mergeSort(vector<int>& nums, int left, int right) {
        if (left >= right)
            return 0;

        int mid = left + (right - left) / 2;
        int count = mergeSort(nums, left, mid) + mergeSort(nums, mid + 1, right);

        int j = mid + 1;

        for (int i = left; i <= mid; i++) {
            while (j <= right && (long long)nums[i] > 2LL * nums[j])
                j++;

            count += j - (mid + 1);
        }

        vector<int> temp;
        int i = left;
        j = mid + 1;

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

        for (int k = left; k <= right; k++)
            nums[k] = temp[k - left];

        return count;
    }

    int reversePairs(vector<int>& nums) {
        return mergeSort(nums, 0, nums.size() - 1);
    }
};
```

### Key Code Breakdown

- **Overflow protection:** `(long long)nums[i] > 2LL * nums[j]` promotes both sides to 64-bit integers so multiplying `2147483647` or `-2147483648` by `2` cannot overflow.
- **Monotonic counting pointer:** `j` starts at `mid + 1` once before the `i` loop and only moves right, contributing `j - (mid + 1)` valid pairs per `i`.
- **Caveats to note:**
  - `reversePairs` sorts `nums` in place, mutating the caller's vector (acceptable on LeetCode, worth remembering in library code).
  - `temp` is allocated fresh on every merge call without `reserve()`, keeping peak auxiliary space `O(n)` but doing more allocations than a single shared scratch buffer.

## I. Complexity Analysis

- **Time Complexity:** `O(n log n)`
  - Merge sort splits the array into `O(log n)` recursion levels.
  - At each level, the counting loop advances `i` and `j` linearly across their halves (`O(n)` total across the level), and the merge pass also takes `O(n)`.
- **Space Complexity:** `O(n)`
  - The largest `temp` buffer during merging holds `n` integers (`O(n)`).
  - Recursion call stack depth is `O(log n)`.

## J. Key Learnings

- **Main DSA concept:** Modified Merge Sort (Divide & Conquer) with decoupled counting and merging.
- **Key observation:** When a pair inequality differs from the sort comparator (like `a > 2 * b` instead of `a > b`), simply do a dedicated linear two-pointer count *before* merging the two sorted halves.
- **Common mistakes:**
  - Computing `2 * nums[j]` in 32-bit `int` (causes signed integer overflow / runtime error).
  - Trying to count inside the `if (nums[i] <= nums[j])` merge branch (fails on negative numbers and unequal scaling).
  - Resetting `j = mid + 1` inside the `for` loop (`O(n^2)` TLE).
- **When to reuse this pattern:** Counting inversions, scaled inversions, or cross-range differences where `i < j` and the condition is monotonic in sorted order.
- **Similar problems:**
  - [Count of Smaller Numbers After Self](https://leetcode.com/problems/count-of-smaller-numbers-after-self/) (Hard)
  - [Count of Range Sum](https://leetcode.com/problems/count-of-range-sum/) (Hard)
