# 300. Longest Increasing Subsequence

## A. Problem Overview

| Field | Details |
| :--- | :--- |
| **Problem Number** | 300 |
| **Title** | Longest Increasing Subsequence |
| **Difficulty** | Medium |
| **Topics & Patterns** | Array, Binary Search, Dynamic Programming, Patience Sorting |
| **LeetCode URL** | [https://leetcode.com/problems/longest-increasing-subsequence/](https://leetcode.com/problems/longest-increasing-subsequence/) |
| **C++ Solution** | [0300-longest-increasing-subsequence.cpp](./0300-longest-increasing-subsequence.cpp) |
| **Interactive Visualization** | [Open interactive visualization](./visualization.html) |

## B. Understand the Problem

- **What is given?** An integer array `nums`.
- **What do we need to find?** The length of the longest **strictly increasing** subsequence.
- **Constraints & rules:**
  - A subsequence keeps elements in their original left-to-right order, allowing deletions.
  - "Strictly increasing" means every next element in the subsequence must be `>` (not `>=`) the previous one.
  - `1 <= nums.length <= 2500`
  - `-10^4 <= nums[i] <= 10^4`
  - Follow-up: Solve it in `O(n log n)` time.
- **Expected output:** A single integer — the length of the longest strictly increasing subsequence.

## C. Examples

### Example 1

```text
Input: nums = [10,9,2,5,3,7,101,18]
Output: 4
Explanation: The longest increasing subsequence is [2,3,7,101], therefore the length is 4.
```

### Example 2

```text
Input: nums = [0,1,0,3,2,3]
Output: 4
```

### Example 3

```text
Input: nums = [7,7,7,7,7,7,7]
Output: 1
```

**Why Example 2 gives 4 and Example 3 gives 1:** In Example 2, `[0, 1, 2, 3]` has length `4`. In Example 3, because the sequence must be *strictly* increasing, equal values cannot extend each other, so the longest subsequence has length `1`.

## D. Brute Force Approach

The classic `O(n^2)` DP defines `dp[i]` as the length of the longest strictly increasing subsequence **ending at index `i`**:

```text
dp[i] = 1 + max(dp[j]) for all 0 <= j < i with nums[j] < nums[i]
```

(Even more brute-force, generating all `2^n` subsequences and checking if each is strictly increasing takes `O(n * 2^n)`.)

- **Classic DP Time Complexity:** `O(n^2)` — nested loops over `i` and `j < i`.
- **Classic DP Space Complexity:** `O(n)` — the `dp` array.
- **Why optimize?** It passes `n <= 2500`, but the problem explicitly challenges us to reach `O(n log n)`.

## E. Optimized Approach

### Main Observation (Patience Sorting / Tails Array)

Instead of storing the best LIS length ending at every index, maintain a vector `dp` where:

> `dp[k]` is the **smallest possible ending value (tail)** of any strictly increasing subsequence of length `k + 1` seen so far.

Why keep tails as small as possible? A smaller tail is strictly easier to extend with future numbers!

Because a longer increasing subsequence must have a strictly larger minimum tail than a shorter one, **`dp` is always sorted in strictly increasing order**. That unlocks **binary search** (`std::lower_bound`):

For each `num` in `nums`:
1. Find the first position `it` in `dp` where `*it >= num` (`lower_bound`).
2. If `it == dp.end()`, `num` is greater than every existing tail — **extend** the longest subsequence by appending `num` (`dp.push_back(num)`).
3. Otherwise, **replace** `*it = num` to lower the tail of that length without changing `dp.size()`.

### Crucial Caveat

`dp` is **not** guaranteed to be an actual subsequence of `nums`! Replacing an earlier element can place a newer smaller value before an older larger value in `dp`. However, `dp.size()` is **always** exact.

### Beginner Intuition

Imagine sorting playing cards into piles from left to right. Each card goes onto the leftmost pile whose top card is `>=` it (or starts a new pile on the right if none qualifies). At the end, the number of piles equals the length of the longest increasing subsequence.

## F. Step-by-Step Dry Run

Trace on **Example 1**: `nums = [10, 9, 2, 5, 3, 7, 101, 18]`

| Step | `num` | `lower_bound(dp, num)` index | Action | `dp` (after) | `dp.size()` |
| :--- | :--- | :--- | :--- | :--- | :--- |
| 1 | `10` | `0` (end) | Append `10` | `[10]` | `1` |
| 2 | `9` | `0` (`dp[0]=10 >= 9`) | Replace `dp[0] = 9` | `[9]` | `1` |
| 3 | `2` | `0` (`dp[0]=9 >= 2`) | Replace `dp[0] = 2` | `[2]` | `1` |
| 4 | `5` | `1` (end) | Append `5` | `[2, 5]` | `2` |
| 5 | `3` | `1` (`dp[1]=5 >= 3`) | Replace `dp[1] = 3` | `[2, 3]` | `2` |
| 6 | `7` | `2` (end) | Append `7` | `[2, 3, 7]` | `3` |
| 7 | `101` | `3` (end) | Append `101` | `[2, 3, 7, 101]` | `4` |
| 8 | `18` | `3` (`dp[3]=101 >= 18`) | Replace `dp[3] = 18` | `[2, 3, 7, 18]` | `4` |

Final return value: `dp.size() = 4`.

(Notice how `18` replaced `101` to keep the length-4 tail as small as possible for any hypothetical future element like `20`.)

## G. Visual Explanation

```mermaid
flowchart TD
    Start["For each num in nums"] --> BS["it = lower_bound(dp.begin(), dp.end(), num)"]
    BS --> Check{"it == dp.end()?"}
    Check -->|"Yes (num > all tails)"| Push["dp.push_back(num) (extends LIS)"]
    Check -->|"No (*it >= num)"| Rep["*it = num (improves tail for same length)"]
    Push --> Next["Next element"]
    Rep --> Next
    Next --> Done["After loop: return dp.size()"]
```

Every iteration either appends a new pile (increasing the best LIS length by 1) or shrinks an existing pile's top value using `lower_bound`.

[Open interactive visualization](./visualization.html)

## H. C++ Solution

```cpp
/*
 * Problem: 300. Longest Increasing Subsequence
 * Difficulty: Medium
 * Primary Topic: Dynamic Programming
 * Approach: Patience sorting tails array with binary search (lower_bound)
 * Time Complexity: O(n log n)
 * Space Complexity: O(n)
 * Link: https://leetcode.com/problems/longest-increasing-subsequence/
 */

class Solution {
public:
    int lengthOfLIS(vector<int>& nums) {
        vector<int> dp;

        for (int num : nums) {
            auto it = lower_bound(dp.begin(), dp.end(), num);

            if (it == dp.end())
                dp.push_back(num);
            else
                *it = num;
        }

        return dp.size();
    }
};
```

### Code Breakdown

- `vector<int> dp;` maintains the minimum possible ending value for every active subsequence length (length `k + 1` lives at `dp[k]`).
- `lower_bound(dp.begin(), dp.end(), num)` uses binary search to find the first element `>= num`. Using `lower_bound` (not `upper_bound`) enforces **strictly** increasing subsequences: a duplicate replaces itself instead of appending.
- `if (it == dp.end()) dp.push_back(num);` extends the longest subsequence length when `num` is strictly larger than all current tails.
- `else *it = num;` lowers the tail value at that position so future numbers have a better chance to extend it.

## I. Complexity Analysis

- **Time Complexity:** `O(n log n)` — we iterate through `n` elements, and each `lower_bound` binary search on `dp` (size at most `n`) takes `O(log n)`.
- **Space Complexity:** `O(n)` — in the worst case (a strictly increasing array), `dp` stores all `n` elements.

## J. Key Learnings

- **Main DSA Concept:** Patience sorting / greedy tails array combined with binary search (`O(n log n)` LIS).
- **Key Observation:** `dp` is always sorted, so binary search replaces the inner `O(n)` scan of the classic DP.
- **Common Mistakes:**
  - Assuming `dp` itself is a valid LIS (for example, on `[2, 5, 1]`, `dp` ends as `[1, 5]`, which is NOT in input order — only the *length* `2` is valid!).
  - Using `upper_bound` instead of `lower_bound` (that solves *non-decreasing* subsequence, failing Example 3 `[7,7,7,...]`).
- **When to Reuse This Pattern:** Anytime you need the longest increasing chain, even in 2D after sorting (like Russian Doll Envelopes).
- **Similar Problems:**
  - [Increasing Triplet Subsequence](https://leetcode.com/problems/increasing-triplet-subsequence/) (Medium)
  - [Russian Doll Envelopes](https://leetcode.com/problems/russian-doll-envelopes/) (Hard)
  - [Maximum Length of Pair Chain](https://leetcode.com/problems/maximum-length-of-pair-chain/) (Medium)
  - [Number of Longest Increasing Subsequence](https://leetcode.com/problems/number-of-longest-increasing-subsequence/) (Medium)
