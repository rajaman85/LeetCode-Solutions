# 164. Maximum Gap

## A. Problem Overview

| Field | Value |
| :--- | :--- |
| **Problem Number** | 164 |
| **Title** | Maximum Gap |
| **Difficulty** | Medium |
| **Topics & Patterns** | Array, Sorting, Bucket Sort, Radix Sort, Pigeonhole Principle |
| **LeetCode URL** | https://leetcode.com/problems/maximum-gap/ |
| **C++ Solution** | [`0164-maximum-gap.cpp`](./0164-maximum-gap.cpp) |

## B. Understand the Problem

- **What is given?** An unsorted integer array `nums` of non-negative integers.
- **What do we need to find?** The **largest difference** between two adjacent elements if `nums` were sorted in ascending order.
- **Conditions:**
  - If `nums` has fewer than `2` elements, return `0`.
  - Must run in **linear time (`O(n)`)** and use **linear extra space (`O(n)`)**.
- **Expected output:** A single non-negative integer representing the maximum gap.

## C. Examples

**Example 1:**
```text
Input: nums = [3,6,9,1]
Output: 3
Explanation: The sorted form of the array is [1,3,6,9], either (3,6) or (6,9) has the maximum difference 3.
```

**Example 2:**
```text
Input: nums = [10]
Output: 0
Explanation: The array contains less than 2 elements, therefore return 0.
```

**Constraints:**
- `1 <= nums.length <= 10^(5)`
- `0 <= nums[i] <= 10^(9)`

## D. Brute Force Approach

1. If `nums.size() < 2`, return `0`.
2. Sort `nums` with `std::sort`.
3. Scan adjacent pairs and track `max(ans, nums[i] - nums[i - 1])`.

- **Time Complexity:** `O(n log n)` — dominated by comparison-based sorting.
- **Space Complexity:** `O(1)` to `O(log n)` depending on the sort implementation.
- **Why optimization is needed:** Any comparison sort has a theoretical lower bound of `O(n log n)`. To achieve `O(n)` time, we must avoid full sorting and exploit numeric range properties (Bucket Sort or Radix Sort).

## E. Optimized Approach

- **Main observation (Pigeonhole Principle):** Suppose the array has `n` elements spanning `[mn, mx]` (with `mn < mx`). There are `n - 1` adjacent gaps in the sorted array whose sum is `mx - mn`. Therefore, by the pigeonhole principle, the **maximum gap must be at least**:
  `minPossibleMaxGap = ceil((mx - mn) / (n - 1))`
- **Bucket design:** Choose bucket width `size = max(1, floor((mx - mn) / (n - 1)))`, creating `count = (mx - mn) / size + 1` buckets.
  - Because `size <= ceil((mx - mn) / (n - 1))`, any two numbers placed inside the **same** bucket differ by at most `size - 1 < ceil((mx - mn) / (n - 1)) <= maxGap`.
  - **Crucial consequence:** The maximum gap can **never** occur between two elements in the same bucket! It must lie between the **maximum** of one non-empty bucket and the **minimum** of the next non-empty bucket.
- **Data structures:** Two arrays `bucketMin` and `bucketMax` of length `count` (initialized to `INT_MAX` and `INT_MIN` so empty buckets are easy to skip).
- **Why `count` is still `O(n)`:** When `mx - mn >= n - 1`, `size = floor((mx - mn) / (n - 1)) >= 1` guarantees `(mx - mn) < (n - 1) * (size + 1)`, so `(mx - mn) / size < (n - 1) * (1 + 1 / size) <= 2 * (n - 1)`, giving `count <= 2n - 2 = O(n)`. When `mx - mn < n - 1`, `size = 1` and `count = mx - mn + 1 <= n`.
- **Beginner intuition:** Instead of sorting all elements inside each range, just record the smallest and largest value that lands in each bucket — then measure the empty space *between* consecutive occupied buckets.

## F. Step-by-Step Dry Run

Tracing **Example 1**: `nums = [3, 6, 9, 1]` (`n = 4`):

- `mn = 1`, `mx = 9` (`mn != mx`).
- `size = max(1, (9 - 1) / (4 - 1)) = max(1, 8 / 3) = 2`.
- `count = (9 - 1) / 2 + 1 = 5`.

### Phase 1: Populate Buckets
| `x` | `idx = (x - 1) / 2` | `bucketMin[idx]` | `bucketMax[idx]` |
| :---: | :---: | :---: | :---: |
| 3 | 1 | 3 | 3 |
| 6 | 2 | 6 | 6 |
| 9 | 4 | 9 | 9 |
| 1 | 0 | 1 | 1 |

Buckets after placement:
- Bucket `0` (`[1, 2]`): min `1`, max `1`
- Bucket `1` (`[3, 4]`): min `3`, max `3`
- Bucket `2` (`[5, 6]`): min `6`, max `6`
- Bucket `3` (`[7, 8]`): *empty*
- Bucket `4` (`[9, 10]`): min `9`, max `9`

### Phase 2: Scan Adjacent Non-Empty Buckets (`ans = 0`, `prev = mn = 1`)
| `i` | Bucket State | Gap `bucketMin[i] - prev` | `ans` | New `prev` |
| :---: | :--- | :---: | :---: | :---: |
| 0 | `[1, 1]` | `1 - 1 = 0` | `0` | `1` |
| 1 | `[3, 3]` | `3 - 1 = 2` | `2` | `3` |
| 2 | `[6, 6]` | `6 - 3 = 3` | `3` | `6` |
| 3 | Empty | skipped | `3` | `6` |
| 4 | `[9, 9]` | `9 - 6 = 3` | `3` | `9` |

Final result: **`3`**.

## G. Visual Explanation

```mermaid
flowchart TD
    A["Check n < 2 -> return 0"] --> B["Find mn and mx; if mn == mx -> return 0"]
    B --> C["Compute bucket size and count"]
    C --> D["For each x in nums: update bucketMin and bucketMax at idx"]
    D --> E["Init ans = 0, prev = mn"]
    E --> F["Scan buckets i = 0 .. count - 1"]
    F --> G{"bucketMin[i] == INT_MAX?"}
    G -- Yes --> F
    G -- No --> H["ans = max(ans, bucketMin[i] - prev); prev = bucketMax[i]"]
    H --> F
    F --> I["Return ans"]
```

Only the boundary values (`bucketMin` and `bucketMax`) matter in each bucket because the maximum gap is mathematically guaranteed to cross between two different non-empty buckets.

## H. C++ Solution

```cpp
/*
 * Problem: 164. Maximum Gap
 * Difficulty: Medium
 * Primary Topic: Arrays
 * Approach: Bucket sort using pigeonhole principle to compute max gap
 * Time Complexity: O(n)
 * Space Complexity: O(n)
 * Link: https://leetcode.com/problems/maximum-gap/
 */

class Solution {
public:
    int maximumGap(vector<int>& nums) {
        int n = nums.size();

        if (n < 2) return 0;

        int mn = *min_element(nums.begin(), nums.end());
        int mx = *max_element(nums.begin(), nums.end());

        if (mn == mx) return 0;

        int size = max(1, (mx - mn) / (n - 1));
        int count = (mx - mn) / size + 1;

        vector<int> bucketMin(count, INT_MAX);
        vector<int> bucketMax(count, INT_MIN);

        for (int x : nums) {
            int idx = (x - mn) / size;
            bucketMin[idx] = min(bucketMin[idx], x);
            bucketMax[idx] = max(bucketMax[idx], x);
        }

        int ans = 0;
        int prev = mn;

        for (int i = 0; i < count; i++) {
            if (bucketMin[i] == INT_MAX) continue;

            ans = max(ans, bucketMin[i] - prev);
            prev = bucketMax[i];
        }

        return ans;
    }
};
```

**Line-by-line walkthrough:**
- Early exits handle `n < 2` and all-equal elements (`mn == mx`), preventing division by zero and giving `0` immediately.
- `size = max(1, (mx - mn) / (n - 1));` ensures `size >= 1` even when `mx - mn < n - 1` (many duplicates).
  - Under `0 <= nums[i] <= 10^9`, `mx - mn <= 10^9`, so all arithmetic fits safely in 32-bit signed `int`.
- `count = (mx - mn) / size + 1;` ensures `idx = (mx - mn) / size` is always a valid bucket index.
- The placement loop tracks only `bucketMin[idx]` and `bucketMax[idx]` in `O(1)` per element.
- The scan loop skips empty buckets (`bucketMin[i] == INT_MAX`) and updates `ans` with the cross-bucket gap `bucketMin[i] - prev`, then advances `prev = bucketMax[i]`.

## I. Complexity Analysis

- **Time Complexity:** `O(n)`
  - Finding `mn` and `mx` takes `O(n)`.
  - Placing elements into buckets takes `O(n)`.
  - Scanning `count <= 2n - 2` buckets takes `O(n)`.
- **Space Complexity:** `O(n)`
  - `bucketMin` and `bucketMax` each have length `count = O(n)`.

## J. Key Learnings

- **Main DSA concept:** **Pigeonhole Principle** + **Bucket Sort** (ignoring intra-bucket order).
- **Key observation:** To beat `O(n log n)` comparison sorting, ask whether you actually need *every* pair in order — here we only need min/max per bucket.
- **Common mistakes:**
  - Dividing by zero when `n < 2` or setting `size = 0` when `mx - mn < n - 1` (fixed by `max(1, ...)`).
  - Computing `bucketMax[i] - bucketMin[i]` instead of `bucketMin[i] - prev`.
  - Forgetting the all-equal case `mn == mx`.
- **Note on range safety:** Because `nums[i]` could equal `INT_MAX` in a broader problem statement, using a separate `vector<bool> used` (instead of `bucketMin[i] == INT_MAX`) makes the sentinel check immune to extreme values. Here `nums[i] <= 10^9 < INT_MAX`, so the sentinel is completely safe.
- **When to reuse this pattern:** Linear-time gap/range queries across numeric arrays when full sorting is too slow.
- **Similar problems:**
  - [Widest Vertical Area Between Two Points Containing No Points](https://leetcode.com/problems/widest-vertical-area-between-two-points-containing-no-points/) (Medium)
  - [Maximum Consecutive Floors Without Special Floors](https://leetcode.com/problems/maximum-consecutive-floors-without-special-floors/) (Medium)
