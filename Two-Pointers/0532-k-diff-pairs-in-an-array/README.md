# 532. K-diff Pairs in an Array

## A. Problem Overview

- **Problem #:** 532
- **Title:** K-diff Pairs in an Array
- **Difficulty:** Medium
- **Topics & Patterns:** Array, Hash Table, Two Pointers, Binary Search, Sorting
- **LeetCode URL:** https://leetcode.com/problems/k-diff-pairs-in-an-array/
- **C++ Solution:** [0532-k-diff-pairs-in-an-array.cpp](./0532-k-diff-pairs-in-an-array.cpp)

## B. Understand the Problem

- **What is given?** An integer array `nums` and a non-negative integer `k`.
- **What do we need to find?** The number of **unique** `k`-diff pairs `(nums[i], nums[j])`.
- **Conditions:**
  - `0 <= i, j < nums.length`
  - `i != j` (two distinct positions — crucial when `k == 0`)
  - `|nums[i] - nums[j]| == k`
  - Pairs are counted by **unique values**, so duplicates like `(1, 3)` appearing multiple times count only once.
- **Expected output:** An integer count of unique `k`-diff pairs.

**Constraints:**

- `1 <= nums.length <= 10^(4)`
- `-10^(7) <= nums[i] <= 10^(7)`
- `0 <= k <= 10^(7)`

## C. Examples

### Example 1

- **Input:** `nums = [3,1,4,1,5], k = 2`
- **Output:** `2`
- **Explanation:** There are two 2-diff pairs in the array, `(1, 3)` and `(3, 5)`. Although we have two `1`s in the input, we should only return the number of unique pairs.

### Example 2

- **Input:** `nums = [1,2,3,4,5], k = 1`
- **Output:** `4`
- **Explanation:** There are four 1-diff pairs in the array, `(1, 2)`, `(2, 3)`, `(3, 4)` and `(4, 5)`.

### Example 3

- **Input:** `nums = [1,3,1,5,4], k = 0`
- **Output:** `1`
- **Explanation:** There is one 0-diff pair in the array, `(1, 1)`.

## D. Brute Force Approach

Check every pair of indices `(i, j)` with `0 <= i < j < n`:

1. If `abs(nums[i] - nums[j]) == k`, normalize as `(min(nums[i], nums[j]), max(nums[i], nums[j]))` and insert into a set.
2. Return `set.size()`.

- **Time Complexity:** `O(n^2)`.
- **Space Complexity:** `O(n)` (or `O(u)` for unique pairs).
- **Why optimization is needed:** For `n = 10^4`, `C(n, 2) ≈ 5 * 10^7` pair checks plus set insertions is slow and unnecessary.

## E. Optimized Approach

**Main Observation (Sort + Same-Direction Two Pointers):**

Sorting `nums` allows us to drop the absolute value: with `i < j`, we always have `nums[j] >= nums[i]`, so we simply search for `nums[j] - nums[i] == k`.

Maintain two pointers starting at `i = 0, j = 1`:

1. Defensive check: if `k < 0`, return `0` immediately (an absolute difference can never be negative).
2. If `i == j`, increment `j` so we always compare two **distinct indices** (critical for `k == 0`!).
3. Let `diff = nums[j] - nums[i]`:
   - If `diff < k`: the gap is too small, so advance `j++` to increase `nums[j]`.
   - If `diff > k`: the gap is too large, so advance `i++` to increase `nums[i]` (shrinking the gap).
   - If `diff == k`: found a valid unique pair! Increment `ans`, save `a = nums[i], b = nums[j]`, and skip **all** duplicate occurrences of `a` (with `i`) and `b` (with `j`).

**Data Structures Used:** Only the sorted input array and integer pointers (`i`, `j`, `ans`).

**Textbook Alternative Note:** Using an `unordered_map<int, int>` frequency table solves this in **`O(n)` average time** and **`O(n)` space** (for each unique key `x`, check if `k == 0 && freq[x] > 1`, or `k > 0 && freq.count(x + k)`). The submitted two-pointer approach trades a `log n` factor in time for `O(log n)` auxiliary space (no hash table needed).

## F. Step-by-Step Dry Run

Trace on **Example 1**: `nums = [3, 1, 4, 1, 5]`, `k = 2`.
Sorted: `nums = [1, 1, 3, 4, 5]` (`n = 5`).

| Step | `i` | `j` | `nums[i]` | `nums[j]` | `diff` | Action | `ans` |
| :---: | :---: | :---: | :---: | :---: | :---: | :--- | :---: |
| 1 | 0 | 1 | 1 | 1 | 0 | `0 < 2` -> `j++` (to 2) | 0 |
| 2 | 0 | 2 | 1 | 3 | **2** | Match `(1, 3)`! `ans=1`, skip `1`s (`i->2`), skip `3`s (`j->3`) | 1 |
| 3 | 2 | 3 | 3 | 4 | 1 | `1 < 2` -> `j++` (to 4) | 1 |
| 4 | 2 | 4 | 3 | 5 | **2** | Match `(3, 5)`! `ans=2`, skip `3`s (`i->3`), skip `5`s (`j->5`) | 2 |
| Stop | 3 | 5 | — | — | — | `j < 5` is false | **2** |

Also verify **`k == 0`** on **Example 3**: sorted `[1, 1, 3, 4, 5]`, `k = 0`:
- `i=0, j=1`: `diff = 0 == 0` -> match `(1, 1)`, `ans = 1`, skip `1`s so `i=2, j=2`.
- `i=2, j=2`: `i == j` -> `j++` (to 3).
- `i=2, j=3`: `diff = 4 - 3 = 1 > 0` -> `i++` (to 3).
- `i=3, j=3`: `i == j` -> `j++` (to 4).
- `i=3, j=4`: `diff = 5 - 4 = 1 > 0` -> `i++` (to 4).
- `i=4, j=4`: `i == j` -> `j++` (to 5), stop. Returns **`1`**.

## G. Visual Explanation

```mermaid
flowchart TD
    A["If k < 0 return 0; Sort nums"] --> B["i = 0, j = 1, ans = 0"]
    B --> C{"j < n?"}
    C -- "No" --> H["Return ans"]
    C -- "Yes" --> D{"i == j?"}
    D -- "Yes" --> E["j++"]
    E --> C
    D -- "No" --> F["diff = nums[j] - nums[i]"]
    F --> G{"Compare diff vs k"}
    G -- "diff < k" --> E
    G -- "diff > k" --> I["i++"]
    G -- "diff == k" --> J["ans++, skip all equal nums[i] and nums[j]"]
    I --> C
    J --> C
```

Because both `i` and `j` only move forward, every element is visited at most once by each pointer during the sweep after sorting.

## H. C++ Solution

```cpp
/*
 * Problem: 532. K-diff Pairs in an Array
 * Difficulty: Medium
 * Primary Topic: Two Pointers
 * Approach: Sort array and sweep two pointers skipping duplicate values
 * Time Complexity: O(n log n)
 * Space Complexity: O(log n)
 * Link: https://leetcode.com/problems/k-diff-pairs-in-an-array/
 */

class Solution {
public:
    int findPairs(vector<int>& nums, int k) {
        if (k < 0) return 0;

        sort(nums.begin(), nums.end());

        int i = 0, j = 1, ans = 0;
        int n = nums.size();

        while (j < n) {
            if (i == j) {
                j++;
                continue;
            }

            int diff = nums[j] - nums[i];

            if (diff < k) {
                j++;
            }
            else if (diff > k) {
                i++;
            }
            else {
                ans++;

                int a = nums[i], b = nums[j];

                while (i < n && nums[i] == a) i++;
                while (j < n && nums[j] == b) j++;
            }
        }

        return ans;
    }
};
```

**Key Lines Explained:**

- `if (k < 0) return 0;` — defensive guard (even though constraints state `k >= 0`, it handles general callers cleanly).
- `if (i == j) { j++; continue; }` — guarantees `i < j` so an element is never paired with itself when `k == 0`.
- `int diff = nums[j] - nums[i];` — with `-10^7 <= nums[i] <= 10^7`, the max difference is `2 * 10^7`, safely inside 32-bit `int`.
- `while (i < n && nums[i] == a) i++;` and `while (j < n && nums[j] == b) j++;` — cleanly skips duplicate values so each unique pair is counted exactly once. Note that for `k == 0` (`a == b`), both `i` and `j` jump past the block of `a`s and land on the same index, which `if (i == j)` then separates on the next iteration.

## I. Complexity Analysis

- **Time Complexity:** `O(n log n)`
  - Sorting takes `O(n log n)`.
  - The two-pointer sweep takes `O(n)` because neither `i` nor `j` ever moves backward.
- **Space Complexity:** `O(log n)`
  - Auxiliary stack space used by `std::sort` (introsort). Only constant extra variables are declared.

## J. Key Learnings

- **Main DSA Concept:** Same-direction two pointers for target **difference** on a sorted array.
- **Key Observation:** For a target **sum**, pointers move **inward**; for a target **difference**, both pointers move **in the same direction** (advance `j` to increase diff, advance `i` to decrease diff).
- **Common Mistakes:**
  - Forgetting `if (i == j)` and wrongly counting `(nums[i], nums[i])` when `k == 0`.
  - Only incrementing `i` and `j` by `1` after a match, which double-counts duplicate pairs like `(1, 3)` in `[1, 1, 3, 3]`.
- **When to Reuse This Pattern:** Any sorted pair-difference problem where you want `O(1)` extra data structure overhead. If `O(n)` time is preferred over sorting, reach for a frequency hash map.
- **Similar Problems:**
  - [Minimum Absolute Difference in BST](https://leetcode.com/problems/minimum-absolute-difference-in-bst/) (Easy)
  - [Count Number of Pairs With Absolute Difference K](https://leetcode.com/problems/count-number-of-pairs-with-absolute-difference-k/) (Easy)
  - [Kth Smallest Product of Two Sorted Arrays](https://leetcode.com/problems/kth-smallest-product-of-two-sorted-arrays/) (Hard)
  - [Count Number of Bad Pairs](https://leetcode.com/problems/count-number-of-bad-pairs/) (Medium)
