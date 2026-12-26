# 18. 4Sum

## A. Problem Overview

- **Problem #:** 18
- **Title:** 4Sum
- **Difficulty:** Medium
- **Topics & Patterns:** Array, Two Pointers, Sorting
- **LeetCode URL:** https://leetcode.com/problems/4sum/
- **C++ Solution:** [0018-4sum.cpp](./0018-4sum.cpp)

## B. Understand the Problem

- **What is given?** An integer array `nums` of length `n` and an integer `target`.
- **What do we need to find?** All **unique** quadruplets `[nums[a], nums[b], nums[c], nums[d]]` whose sum equals `target`.
- **Conditions:**
  - `0 <= a, b, c, d < n`
  - `a, b, c, d` must be **distinct indices**.
  - `nums[a] + nums[b] + nums[c] + nums[d] == target`
  - Duplicate quadruplets (same values in any order) must **not** appear in the output.
  - Answer may be returned in any order.
- **Expected output:** A list of unique 4-element integer lists.

**Constraints:**

- `1 <= nums.length <= 200`
- `-10^(9) <= nums[i] <= 10^(9)`
- `-10^(9) <= target <= 10^(9)`

## C. Examples

### Example 1

- **Input:** `nums = [1,0,-1,0,-2,2], target = 0`
- **Output:** `[[-2,-1,1,2],[-2,0,0,2],[-1,0,0,1]]`
- **Explanation:** After sorting to `[-2, -1, 0, 0, 1, 2]`, these are the three distinct value combinations of four elements summing to `0`.

### Example 2

- **Input:** `nums = [2,2,2,2,2], target = 8`
- **Output:** `[[2,2,2,2]]`
- **Explanation:** Although many index combinations pick four `2`s, they all produce the same quadruplet `[2, 2, 2, 2]`, so it is returned only once.

## D. Brute Force Approach

Use four nested loops over indices `0 <= a < b < c < d < n`:

1. Check if `nums[a] + nums[b] + nums[c] + nums[d] == target` (using `long long` to prevent overflow).
2. Sort each valid quadruplet and insert it into a set to deduplicate.
3. Convert the set to a vector and return it.

- **Time Complexity:** `O(n^4)` (plus deduplication overhead in the set).
- **Space Complexity:** `O(k)` for storing unique quadruplets in the set.
- **Why optimization is needed:** For `n = 200`, `C(200, 4) ≈ 6.46 * 10^7` iterations, which is slow and wastes work checking duplicates and unsorted sums.

## E. Optimized Approach

**Main Observation (Sort + Fix Two + Two Pointers):**

Sorting `nums` solves two problems at once:
1. It groups identical values together so we can **skip duplicates in `O(1)`** without a hash set.
2. It turns the inner 2Sum subproblem into a **linear inward two-pointer sweep**.

**Algorithm:**

1. Sort `nums` in non-decreasing order.
2. Fix the first element with loop `i` from `0` to `n - 4`. Skip if `i > 0 && nums[i] == nums[i - 1]`.
3. Fix the second element with loop `j` from `i + 1` to `n - 3`. Skip if `j > i + 1 && nums[j] == nums[j - 1]`.
4. Set `left = j + 1` and `right = n - 1`:
   - Compute `sum` as `long long` (critical! Values up to `10^9` summed four times reach `±4 * 10^9`, overflowing 32-bit `int`).
   - If `sum == target`: record `{nums[i], nums[j], nums[left], nums[right]}`, move both pointers inward, and skip duplicate `left` and `right` values.
   - If `sum < target`: increment `left` to increase the sum.
   - If `sum > target`: decrement `right` to decrease the sum.

**Data Structures Used:** Only the input array (sorted in place), four integer pointers, and the result vector `ans`.

**Possible Micro-Optimizations (Not Required):** You can optionally add early `break` / `continue` pruning using the smallest/largest possible 4-element sums at `i` and `j`, or generalize this to recursive `kSum`. Worst-case complexity remains `O(n^3)`.

## F. Step-by-Step Dry Run

Trace on **Example 1**: `nums = [1, 0, -1, 0, -2, 2]`, `target = 0`.
Sorted: `nums = [-2, -1, 0, 0, 1, 2]` (`n = 6`).

| `i` (`nums[i]`) | `j` (`nums[j]`) | `left` (`nums[left]`) | `right` (`nums[right]`) | `sum` | Action |
| :---: | :---: | :---: | :---: | :---: | :--- |
| 0 (-2) | 1 (-1) | 2 (0) | 5 (2) | -1 | `-1 < 0` -> `left++` |
| 0 (-2) | 1 (-1) | 3 (0) | 5 (2) | -1 | `-1 < 0` -> `left++` |
| 0 (-2) | 1 (-1) | 4 (1) | 5 (2) | **0** | Match! Push `[-2,-1,1,2]`, `left=5, right=4` |
| 0 (-2) | 2 (0) | 3 (0) | 5 (2) | **0** | Match! Push `[-2,0,0,2]`, `left=4, right=4` |
| 0 (-2) | 3 (0) | — | — | — | Skip duplicate `j`: `nums[3] == nums[2]` |
| 1 (-1) | 2 (0) | 3 (0) | 5 (2) | 1 | `1 > 0` -> `right--` |
| 1 (-1) | 2 (0) | 3 (0) | 4 (1) | **0** | Match! Push `[-1,0,0,1]`, `left=4, right=3` |
| 1 (-1) | 3 (0) | — | — | — | Skip duplicate `j`: `nums[3] == nums[2]` |
| 2 (0) | 3 (0) | 4 (1) | 5 (2) | 3 | `3 > 0` -> `right--` (`right == left`, stop) |

Result: **`[[-2,-1,1,2], [-2,0,0,2], [-1,0,0,1]]`**.

## G. Visual Explanation

```mermaid
flowchart TD
    A["Sort nums ascending"] --> B["Loop i from 0 to n - 4 (skip dup nums[i])"]
    B --> C["Loop j from i + 1 to n - 3 (skip dup nums[j])"]
    C --> D["left = j + 1, right = n - 1"]
    D --> E{"left < right?"}
    E -- "No" --> C
    E -- "Yes" --> F["sum = (long long)nums[i] + nums[j] + nums[left] + nums[right]"]
    F --> G{"Compare sum vs target"}
    G -- "sum == target" --> H["Push quadruplet, left++, right--, skip duplicates"]
    G -- "sum < target" --> I["left++"]
    G -- "sum > target" --> J["right--"]
    H --> E
    I --> E
    J --> E
```

Fixing `i` and `j` reduces 4Sum into repeated sorted 2Sum searches over `[j + 1, n - 1]`. Sorting makes both pointer movement and duplicate skipping completely straightforward.

## H. C++ Solution

```cpp
/*
 * Problem: 18. 4Sum
 * Difficulty: Medium
 * Primary Topic: Two Pointers
 * Approach: Sort array, fix two indices, use two pointers skipping duplicates
 * Time Complexity: O(n^3)
 * Space Complexity: O(1)
 * Link: https://leetcode.com/problems/4sum/
 */

class Solution {
public:
    vector<vector<int>> fourSum(vector<int>& nums, int target) {
        vector<vector<int>> ans;
        int n = nums.size();

        sort(nums.begin(), nums.end());

        for (int i = 0; i < n - 3; i++) {
            if (i > 0 && nums[i] == nums[i - 1]) continue;

            for (int j = i + 1; j < n - 2; j++) {
                if (j > i + 1 && nums[j] == nums[j - 1]) continue;

                int left = j + 1;
                int right = n - 1;

                while (left < right) {
                    long long sum = (long long)nums[i] + nums[j]
                                  + nums[left] + nums[right];

                    if (sum == target) {
                        ans.push_back({
                            nums[i], nums[j], nums[left], nums[right]
                        });

                        left++;
                        right--;

                        while (left < right && nums[left] == nums[left - 1])
                            left++;

                        while (left < right && nums[right] == nums[right + 1])
                            right--;
                    }
                    else if (sum < target) {
                        left++;
                    }
                    else {
                        right--;
                    }
                }
            }
        }

        return ans;
    }
};
```

**Key Lines Explained:**

- `int n = nums.size();` — storing `n` as a signed `int` ensures `i < n - 3` safely evaluates to false when `n < 4` (no unsigned underflow).
- `if (i > 0 && nums[i] == nums[i - 1]) continue;` and `if (j > i + 1 && nums[j] == nums[j - 1]) continue;` — skip repeated anchors while still allowing the first occurrence (e.g., `nums[i] == nums[j]` when `j == i + 1`).
- `long long sum = (long long)nums[i] + nums[j] + nums[left] + nums[right];` — casting the *first* operand promotes the entire left-to-right addition chain to 64-bit, avoiding signed integer overflow.
- Duplicate-skip loops after pushing a match compare `nums[left]` with `nums[left - 1]` and `nums[right]` with `nums[right + 1]` because both pointers were already stepped inward.

## I. Complexity Analysis

- **Time Complexity:** `O(n^3)`
  - Sorting takes `O(n log n)`.
  - Two outer loops (`i`, `j`) run `O(n^2)` pairs, and the inner two-pointer scan takes `O(n)` per pair: `O(n log n + n^3) = O(n^3)`.
- **Space Complexity:** `O(1)` auxiliary (ignoring the output vector `ans` and `O(log n)` stack space used by `std::sort`).

## J. Key Learnings

- **Main DSA Concept:** Reduction of `k`-Sum to `(k - 1)`-Sum via sorting and two pointers.
- **Key Observation:** Sorting enables both linear 2Sum search and duplicate skipping without extra hash sets.
- **Common Mistakes:**
  - **Integer overflow:** Summing four `int` values up to `10^9` overflows 32-bit `int`; casting only after addition (`(long long)(a + b + c + d)`) is too late.
  - Using `j > 0` instead of `j > i + 1` when skipping duplicate `j` values — that would wrongly skip valid quadruplets like `[-2, 0, 0, 2]` or `[2, 2, 2, 2]`.
  - Using unsigned `nums.size() - 3` when `nums.size() < 4` (causes wraparound to a huge number).
- **When to Reuse This Pattern:** Anytime you need unique `k`-tuples matching a target sum (`3Sum`, `3Sum Closest`, `4Sum`, general `kSum`).
- **Similar Problems:**
  - [Two Sum](https://leetcode.com/problems/two-sum/) (Easy)
  - [3Sum](https://leetcode.com/problems/3sum/) (Medium)
  - [4Sum II](https://leetcode.com/problems/4sum-ii/) (Medium)
  - [Count Special Quadruplets](https://leetcode.com/problems/count-special-quadruplets/) (Easy)
