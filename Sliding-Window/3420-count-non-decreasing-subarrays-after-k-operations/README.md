# 3420. Count Non-Decreasing Subarrays After K Operations

## A. Problem Overview

- **Problem:** 3420. Count Non-Decreasing Subarrays After K Operations
- **Difficulty:** Hard
- **Topics / Patterns:** Array, Sliding Window, Monotonic Queue, Monotonic Stack
- **Language:** C++
- **LeetCode Link:** [https://leetcode.com/problems/count-non-decreasing-subarrays-after-k-operations/](https://leetcode.com/problems/count-non-decreasing-subarrays-after-k-operations/)
- **Solution File:** [3420-count-non-decreasing-subarrays-after-k-operations.cpp](./3420-count-non-decreasing-subarrays-after-k-operations.cpp)

## B. Understand the Problem

You are given an integer array `nums` of length `n` and an integer budget `k`.

For each contiguous subarray of `nums` (considered independently), you may increment any element by `1` at most `k` times total. You need to count how many subarrays can be transformed into a **non-decreasing** array (every element is `>=` the previous element).

## C. Examples

- **Example 1:** `nums = [6,3,1,2,4,4], k = 7` → **`17`**
  - There are `6 * 7 / 2 = 21` total subarrays. Only `[6,3,1]`, `[6,3,1,2]`, `[6,3,1,2,4]`, and `[6,3,1,2,4,4]` need more than `7` increments (each needs `(6-3) + (6-1) + (6-2) + ... >= 8`), so `21 - 4 = 17` subarrays are valid.
- **Example 2:** `nums = [6,3,1,3,6], k = 4` → **`12`**
  - Valid subarrays: 5 single elements, 4 pairs, 2 triples (`[3,1,3]` and `[1,3,6]`), and 1 length-4 subarray (`[3,1,3,6]`), totaling `5 + 4 + 2 + 1 = 12`.

## D. Brute Force Approach

For every subarray `[l, r]`, scan left-to-right tracking the running maximum `mx`. Each element `nums[i]` must be raised to `mx`, costing `mx - nums[i]`. Count how many subarrays have total cost `<= k`.

- **Time Complexity:** `O(n^2)` — too slow for `n <= 10^5`.
- **Space Complexity:** `O(1)`.

## E. Optimized Approach

The key trick is to expand the sliding window **from right to left** (`l` moving from `n - 1` down to `0`, shrinking `r` when `cost > k`):

1. Maintain a **monotonic decreasing deque** `dq` of indices inside `[l, r]`. Each index `dq[i]` represents the **block maximum** covering indices from `dq[i]` up to `dq[i - 1] - 1` (or `r` if `i == 0`).
2. When adding a new left element `nums[l]`:
   - Any earlier block whose value `nums[s] <= nums[l]` gets overwritten by the new higher ceiling `nums[l]`.
   - Its block length is `end - s`, where `end` is the next element in `dq` (or `r + 1` if `dq` is empty).
   - Raising that entire block from `nums[s]` to `nums[l]` increases `cost` by `(end - s) * (nums[l] - nums[s])`.
   - Push `l` to the back of `dq`.
3. While `cost > k`, shrink from the right (`r--`):
   - The current element `nums[r]` belongs to the oldest (front) block `dq.front()`, so removing `r` refunds `nums[dq.front()] - nums[r]`.
   - If `dq.front() == r`, pop it from the front.
4. Every subarray starting at `l` and ending in `[l, r]` is valid, so add `r - l + 1` to `ans`.

## F. Step-by-Step Dry Run

`nums = [6, 3, 1, 3, 6], k = 4` (`n = 5`, initial `r = 4`, `cost = 0`, `ans = 0`):

| `l` | `nums[l]` | Popped blocks / cost added | `dq` (idx: val) | Shrink `r` while `cost > 4` | Final `[l, r]` | Added | `ans` |
| :---: | :---: | :--- | :--- | :--- | :---: | :---: | :---: |
| 4 | 6 | none | `[4:6]` | — | `[4,4]` | 1 | 1 |
| 3 | 3 | none | `[4:6, 3:3]` | — | `[3,4]` | 2 | 3 |
| 2 | 1 | none | `[4:6, 3:3, 2:1]` | — | `[2,4]` | 3 | 6 |
| 1 | 3 | `s=2 (1)`: `+(3-2)*(3-1)=2`; `s=3 (3)`: `+0` | `[4:6, 1:3]` | — (`cost=2`) | `[1,4]` | 4 | 10 |
| 0 | 6 | `s=1 (3)`: `+(4-1)*(6-3)=9`; `s=4 (6)`: `+0` | `[0:6]` | `r=4: -0 (11)`, `r=3: -3 (8)`, `r=2: -5 (3)` | `[0,1]` | 2 | **12** |

## G. Visual Explanation

```mermaid
flowchart TD
    A["Move l from n - 1 down to 0"] --> B{"!dq.empty() and nums[dq.back()] <= nums[l]?"}
    B -- Yes --> C["Pop s = dq.back(); end = dq.empty() ? r + 1 : dq.back()"]
    C --> D["cost += (end - s) * (nums[l] - nums[s])"]
    D --> B
    B -- No --> E["dq.push_back(l)"]
    E --> F{"cost > k?"}
    F -- Yes --> G["cost -= nums[dq.front()] - nums[r]; pop front if == r; r--"]
    G --> F
    F -- No --> H["ans += r - l + 1"]
```

## H. C++ Solution

```cpp
class Solution {
public:
    long long countNonDecreasingSubarrays(vector<int>& nums, int k) {
        int n = nums.size();
        deque<int> dq;

        long long ans = 0, cost = 0;
        int r = n - 1;

        for (int l = n - 1; l >= 0; l--) {
            while (!dq.empty() && nums[dq.back()] <= nums[l]) {
                int s = dq.back();
                dq.pop_back();

                int end = dq.empty() ? r + 1 : dq.back();

                cost += 1LL * (end - s) * (nums[l] - nums[s]);
            }

            dq.push_back(l);

            while (cost > k) {
                cost -= nums[dq.front()] - nums[r];

                if (dq.front() == r) {
                    dq.pop_front();
                }

                r--;
            }

            ans += r - l + 1;
        }

        return ans;
    }
};
```

- `1LL * (end - s) * (nums[l] - nums[s])` prevents 32-bit integer overflow when `nums[i]` is up to `10^9`.
- `dq.front()` always holds the maximum element in the rightmost segment `[dq.front(), r]`, so removing `r` takes `O(1)` time without recomputing prefix maxima.

## I. Complexity Analysis

- **Time Complexity:** `O(n)` — every index is pushed to and popped from `dq` at most once, and `r` only moves left.
- **Space Complexity:** `O(n)` — for the monotonic deque `dq`.

## J. Key Learnings

- **Main Concept:** Reversing window direction (right-to-left) turns prefix-maximum updates into clean block merges on a monotonic deque.
- **Common Mistake:** Forgetting `1LL` multiplication when computing `cost`, or popping `dq.front()` before subtracting `nums[dq.front()] - nums[r]`.
- **When to Reuse:** Subarray counting with budget constraints where changing the left endpoint affects a prefix-max / ceiling cost across later indices.
