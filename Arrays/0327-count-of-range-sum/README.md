## A. Problem Overview

- **Problem:** 327. Count of Range Sum
- **Difficulty:** Hard
- **Topics & Patterns:** Array, Binary Search, Divide and Conquer, Binary Indexed Tree, Segment Tree, Merge Sort, Ordered Set, Treap
- **LeetCode URL:** [Count of Range Sum](https://leetcode.com/problems/count-of-range-sum/)
- **Solution File:** [0327-count-of-range-sum.cpp](./0327-count-of-range-sum.cpp)

## B. Understand the Problem

- **What is given?** An integer array `nums` (which may contain negative numbers, zeros, and very large 32-bit values) and two integers `lower` and `upper`.
- **What do we need to find?** The total number of contiguous subarrays `nums[i..j]` (`i <= j`) whose sum `S(i, j)` lies in the inclusive range `[lower, upper]`.
- **Conditions:** Every valid pair `(i, j)` must satisfy `0 <= i <= j < nums.length` and `lower <= S(i, j) <= upper`. Values can be as extreme as `-2^31` to `2^31 - 1`, so intermediate sums can easily overflow a 32-bit `int`.
- **Expected output:** A single 32-bit integer count (guaranteed to fit in an `int`).

## C. Examples

### Example 1

```
Input: nums = [-2,5,-1], lower = -2, upper = 2
Output: 3
Explanation: The three ranges are: [0,0], [2,2], and [0,2] and their respective sums are: -2, -1, 2.
```

- Subarray `[0,0]` (`[-2]`): sum `-2` (in `[-2, 2]`) — valid
- Subarray `[0,1]` (`[-2, 5]`): sum `3` (above `2`) — invalid
- Subarray `[0,2]` (`[-2, 5, -1]`): sum `2` (in `[-2, 2]`) — valid
- Subarray `[1,1]` (`[5]`): sum `5` (above `2`) — invalid
- Subarray `[1,2]` (`[5, -1]`): sum `4` (above `2`) — invalid
- Subarray `[2,2]` (`[-1]`): sum `-1` (in `[-2, 2]`) — valid

### Example 2

```
Input: nums = [0], lower = 0, upper = 0
Output: 1
```

- Only one subarray `[0,0]` exists, and its sum `0` lies inside `[0, 0]`.

### Constraints

- `1 <= nums.length <= 10^(5)`
- `-2^(31) <= nums[i] <= 2^(31) - 1`
- `-10^(5) <= lower <= upper <= 10^(5)`
- The answer is guaranteed to fit in a 32-bit integer.

## D. Brute Force Approach

1. Try every possible start index `i` from `0` to `n - 1`.
2. Maintain a running sum as `j` sweeps from `i` to `n - 1` (using `long long` to prevent overflow).
3. Whenever `lower <= sum && sum <= upper`, increment the answer.

- **Time Complexity:** `O(n^2)` — for `n = 10^5`, this checks about `5 * 10^9` subarrays and times out.
- **Space Complexity:** `O(1)`.
- **Why optimize?** Recomputing or scanning every `(i, j)` pair repeats work. Rewriting range sums with prefix sums turns the problem into counting ordered pairs in an array, which divide-and-conquer solves in `O(n log n)`.

## E. Optimized Approach

- **Main observation:** Build a prefix sum array `prefix` of length `n + 1`, where `prefix[0] = 0` and `prefix[t] = nums[0] + ... + nums[t - 1]`. Then the sum of `nums[i..j]` is simply:
  `S(i, j) = prefix[j + 1] - prefix[i]`
  Finding valid subarrays is now equivalent to counting index pairs `(a, b)` with `0 <= a < b <= n` such that:
  `lower <= prefix[b] - prefix[a] <= upper`
- **Data structures & algorithm:** Top-down **Merge Sort** on the `prefix` array (using `long long` throughout).
- **Why it works:**
  When `mergeSort(left, right)` splits the subarray into `[left, mid]` and `[mid + 1, right]`:
  1. Recursively count valid pairs wholly inside the left half and wholly inside the right half. As a side effect, **both halves are now sorted ascending**.
  2. Now count **cross-half pairs** where `i` is in `[left, mid]` and the second index is in `[mid + 1, right]`. Changing the relative order inside each half does **not** change which pairs cross between them — every element in the left half still had an original index smaller than every element in the right half.
  3. Because both halves are sorted, as `i` moves right, `prefix[i]` only increases. Therefore:
     - The first index `k` with `prefix[k] - prefix[i] >= lower` only moves right.
     - The first index `j` with `prefix[j] - prefix[i] > upper` only moves right.
     - Every index in `[k, j - 1]` forms a valid range sum with `prefix[i]`, contributing `j - k` pairs.
  4. Finally, merge the two sorted halves into one sorted range `[left, right]` for the parent call.
- **Beginner intuition:** Think of it as sorting while keeping score. You never lose track of "earlier vs later" during the cross-half count because the left half holds *all* earlier prefix sums and the right half holds *all* later prefix sums.
- **Textbook alternatives:** Coordinate compression with a Fenwick Tree (Binary Indexed Tree) or Segment Tree, or an order-statistic tree / Treap, also achieve `O(n log n)` time.

## F. Step-by-Step Dry Run

Input: `nums = [-2, 5, -1]`, `lower = -2`, `upper = 2`

First build `prefix`:
`prefix = [0, -2, 3, 2]` (indices `0, 1, 2, 3`).

| Call `[left, right]` | Left half (sorted) | Right half (sorted) | Cross-half counting (`i` in left, `[k, j)` in right) | Cross count | Merged array | Total returned |
| --- | --- | --- | --- | --- | --- | --- |
| `[0, 1]` | `[0]` | `[-2]` | `i=0 (0)`: `prefix[1]-0 = -2` in `[-2,2]` -> `k=1, j=2`, add `1` | `1` | `[-2, 0]` | `1` |
| `[2, 3]` | `[3]` | `[2]` | `i=2 (3)`: `prefix[3]-3 = -1` in `[-2,2]` -> `k=3, j=4`, add `1` | `1` | `[2, 3]` | `1` |
| `[0, 3]` | `[-2, 0]` | `[2, 3]` | `i=0 (-2)`: `2-(-2)=4 > 2`, `k=2, j=2`, add `0`. `i=1 (0)`: `2-0=2` in `[-2,2]`, `3-0=3 > 2`, `k=2, j=3`, add `1`. | `1` | `[-2, 0, 2, 3]` | `1 + 1 + 1 = 3` |

Final result: **3** — matching `[0,0]` (`-2`), `[2,2]` (`-1`), and `[0,2]` (`2`).

## G. Visual Explanation

```mermaid
flowchart TD
    A["prefix = [0, -2, 3, 2]"] --> B["Left [0, 1]: [0, -2]"]
    A --> C["Right [2, 3]: [3, 2]"]
    B --> D["Count cross: 1 pair (-2 - 0 = -2)"]
    D --> E["Sorted left: [-2, 0]"]
    C --> F["Count cross: 1 pair (2 - 3 = -1)"]
    F --> G["Sorted right: [2, 3]"]
    E --> H["Two-pointer cross count: [k, j) -> 1 pair (2 - 0 = 2)"]
    G --> H
    H --> I["Merge -> [-2, 0, 2, 3], total = 3"]
```

Each node splits its prefix-sum slice, waits for both halves to return sorted, counts valid cross-half differences using monotonic pointers `k` and `j`, and merges the two halves back in sorted order.

## H. C++ Solution

```cpp
/*
 * Problem: 327. Count of Range Sum
 * Difficulty: Hard
 * Primary Topic: Arrays
 * Approach: Prefix sums with merge sort counting valid range pairs
 * Time Complexity: O(n log n)
 * Space Complexity: O(n)
 * Link: https://leetcode.com/problems/count-of-range-sum/
 */

class Solution {
public:
    int mergeSort(vector<long long>& prefix, int left, int right, int lower, int upper) {
        if (left >= right)
            return 0;

        int mid = left + (right - left) / 2;

        int count = mergeSort(prefix, left, mid, lower, upper) +
                    mergeSort(prefix, mid + 1, right, lower, upper);

        int j = mid + 1, k = mid + 1;

        for (int i = left; i <= mid; i++) {
            while (k <= right && prefix[k] - prefix[i] < lower)
                k++;

            while (j <= right && prefix[j] - prefix[i] <= upper)
                j++;

            count += j - k;
        }

        vector<long long> temp;
        int i = left;
        j = mid + 1;

        while (i <= mid && j <= right) {
            if (prefix[i] <= prefix[j])
                temp.push_back(prefix[i++]);
            else
                temp.push_back(prefix[j++]);
        }

        while (i <= mid)
            temp.push_back(prefix[i++]);

        while (j <= right)
            temp.push_back(prefix[j++]);

        for (int i = left; i <= right; i++)
            prefix[i] = temp[i - left];

        return count;
    }

    int countRangeSum(vector<int>& nums, int lower, int upper) {
        vector<long long> prefix(nums.size() + 1, 0);

        for (int i = 0; i < nums.size(); i++)
            prefix[i + 1] = prefix[i] + nums[i];

        return mergeSort(prefix, 0, prefix.size() - 1, lower, upper);
    }
};
```

### Key Code Breakdown

- **`prefix` initialization (`countRangeSum`):** Allocates `n + 1` elements with `prefix[0] = 0` so subarrays starting at index `0` are counted uniformly as `prefix[j + 1] - prefix[0]`. Using `long long` prevents overflow from summing up to `10^5` 32-bit integers.
- **Two-pointer counting loop:** For each `prefix[i]` in the left half, `k` finds the first element `>= prefix[i] + lower` and `j` finds the first element `> prefix[i] + upper`. Neither `k` nor `j` is reset inside the loop, keeping counting strictly linear per merge level.
- **Separate merge step:** After counting, the standard two-way merge sorts `prefix[left..right]` using `temp` and copies it back.
- **Implementation note:** `temp` is allocated on each recursive call without `reserve()`. This keeps peak auxiliary space `O(n)` because child calls finish before the parent allocates `temp`, though reusing a single shared buffer would cut down heap allocations.

## I. Complexity Analysis

- **Time Complexity:** `O(n log n)`
  - Building `prefix` takes `O(n)`.
  - There are `O(log n)` levels of recursion. At each level, the counting scan moves `i`, `k`, and `j` forward across each sub-range at most once, and merging touches each element once, so each level costs `O(n)` total work.
- **Space Complexity:** `O(n)`
  - `prefix` stores `n + 1` `long long` values (`O(n)`).
  - The largest `temp` buffer during merging holds `n + 1` elements (`O(n)`).
  - Recursion call stack depth is `O(log n)`, dominated by `O(n)`.

## J. Key Learnings

- **Main DSA concept:** Modified Merge Sort (Divide & Conquer) combined with Prefix Sums.
- **Key observation:** Counting cross-half pairs before merging works because sorting within each half preserves the "left-index < right-index" relationship between halves, while unlocking monotonic two-pointer scans.
- **Common mistakes:**
  - Forgetting `prefix[0] = 0`, which misses subarrays starting at index `0`.
  - Using `int` instead of `long long` for prefix sums and differences.
  - Resetting `k` and `j` back to `mid + 1` inside the `i` loop, which degrades time complexity to `O(n^2)`.
- **When to reuse this pattern:** Whenever you need to count pairs `(i, j)` with `i < j` satisfying a linear inequality on array values or prefix sums (especially when negative numbers prevent sliding window directly on the original array).
- **Similar problems:**
  - [Count of Smaller Numbers After Self](https://leetcode.com/problems/count-of-smaller-numbers-after-self/) (Hard)
  - [Reverse Pairs](https://leetcode.com/problems/reverse-pairs/) (Hard)
  - [Count the Number of Fair Pairs](https://leetcode.com/problems/count-the-number-of-fair-pairs/) (Medium)
  - [Find the Number of Copy Arrays](https://leetcode.com/problems/find-the-number-of-copy-arrays/) (Medium)
