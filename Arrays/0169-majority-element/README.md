# 169. Majority Element

## A. Problem Overview

| Field | Value |
| :--- | :--- |
| **Problem Number** | 169 |
| **Title** | Majority Element |
| **Difficulty** | Easy |
| **Topics & Patterns** | Array, Hash Table, Divide and Conquer, Sorting, Counting, Boyer–Moore Majority Vote Algorithm |
| **LeetCode URL** | https://leetcode.com/problems/majority-element/ |
| **C++ Solution** | [`0169-majority-element.cpp`](./0169-majority-element.cpp) |
| **Interactive Visualization** | [Open interactive visualization](./visualization.html) |

## B. Understand the Problem

- **What is given?** An integer array `nums` of size `n`.
- **What do we need to find?** The **majority element** — the value that appears strictly **more than `floor(n / 2)` times**.
- **Conditions:**
  - You may assume a majority element **always exists** in the array.
  - Follow-up asks for **`O(n)` time** and **`O(1)` extra space**.
- **Expected output:** The majority integer.

## C. Examples

**Example 1:**
```text
Input: nums = [3,2,3]
Output: 3
```

**Example 2:**
```text
Input: nums = [2,2,1,1,1,2,2]
Output: 2
```

**Constraints:**
- `n == nums.length`
- `1 <= n <= 5 * 10^(4)`
- `-10^(9) <= nums[i] <= 10^(9)`
- The input is generated such that a majority element will exist in the array.

**Follow-up:** Could you solve the problem in linear time and in `O(1)` space?

## D. Brute Force Approach

1. Count frequencies using an `unordered_map<int, int>` (or sort `nums` and return `nums[n / 2]`).
   - Nested-loop brute force counts occurrences of every element (`O(n^2)` time, `O(1)` space).
   - Hash map counting takes `O(n)` time and `O(n)` space.
   - Sorting takes `O(n log n)` time and `O(1)`–`O(log n)` space.

- **Why optimization is needed:** None of those achieve **both** `O(n)` time and `O(1)` space simultaneously.

## E. Optimized Approach

The **Boyer–Moore Majority Vote Algorithm** achieves `O(n)` time and `O(1)` extra space!

- **Main observation:** Because the majority element occurs **strictly more than `n / 2` times**, it has more occurrences than **all other elements combined**.
- **Cancellation rule:** Pair off each occurrence of the majority element with a *different* element and cross both out. Since the majority element outnumbers everything else combined, after all possible cancellations, **only the majority element can remain standing**.
- **How the algorithm tracks this:**
  - Maintain a current `candidate` and its net lead `count`.
  - When `count == 0`, adopt the current element `x` as the new `candidate` (previous elements all cancelled out evenly!).
  - If `x == candidate`, increment `count`; otherwise decrement `count`.
- **Beginner intuition:** Picture an election battle where different candidates cancel each other out one-for-one whenever they meet. Even if non-majority candidates team up against the true majority, the majority still has at least 1 supporter left at the end.

## F. Step-by-Step Dry Run

Tracing **Example 2**: `nums = [2, 2, 1, 1, 1, 2, 2]`:

| Step | Element `x` | `count == 0` before? | New `candidate` | Match `x == candidate`? | `count` After | Intuition |
| :---: | :---: | :---: | :---: | :---: | :---: | :--- |
| Init | — | — | `0` | — | `0` | No active leader yet |
| 1 | `2` | Yes | `2` | Yes | `1` | `2` takes the lead |
| 2 | `2` | No | `2` | Yes | `2` | Lead grows to 2 |
| 3 | `1` | No | `2` | No | `1` | One `2` cancels with one `1` |
| 4 | `1` | No | `2` | No | `0` | Prefix `[2,2,1,1]` cancels cleanly |
| 5 | `1` | Yes | `1` | Yes | `1` | `1` takes the lead |
| 6 | `2` | No | `1` | No | `0` | `1` and `2` cancel out |
| 7 | `2` | Yes | `2` | Yes | `1` | `2` wins at the end |

Final return value: `candidate = 2`.

## G. Visual Explanation

```mermaid
flowchart TD
    A["Start: candidate = 0, count = 0"] --> B["Next element x in nums"]
    B --> C{"count == 0?"}
    C -- Yes --> D["candidate = x"]
    C -- No --> E["Keep candidate"]
    D --> F{"x == candidate?"}
    E --> F
    F -- Yes --> G["count = count + 1"]
    F -- No --> H["count = count - 1"]
    G --> I{"More elements?"}
    H --> I
    I -- Yes --> B
    I -- No --> J["Return candidate"]
```

[Open interactive visualization](./visualization.html) to watch votes build up and cancel out element-by-element on both official examples.

## H. C++ Solution

```cpp
/*
 * Problem: 169. Majority Element
 * Difficulty: Easy
 * Primary Topic: Arrays
 * Approach: Boyer-Moore majority voting algorithm
 * Time Complexity: O(n)
 * Space Complexity: O(1)
 * Link: https://leetcode.com/problems/majority-element/
 */

class Solution {
public:
    int majorityElement(vector<int>& nums) {
        int candidate = 0, count = 0;

        for (int x : nums) {
            if (count == 0)
                candidate = x;

            if (x == candidate)
                count++;
            else
                count--;
        }

        return candidate;
    }
};
```

**Line-by-line walkthrough:**
- `int candidate = 0, count = 0;` initializes the running winner and balance counter.
- `if (count == 0) candidate = x;` resets the leader whenever the net lead hits zero (everything seen so far has paired off and cancelled).
- `if (x == candidate) count++; else count--;` immediately gives the new candidate a `count` of `1` on reset, increments for matching votes, and decrements for opposing votes.
- `return candidate;` returns the survivor — guaranteed to be the majority element because the problem guarantees one exists. *(If a majority were NOT guaranteed, you would need a second pass to verify `candidate`'s actual frequency > `n / 2`.)*

## I. Complexity Analysis

- **Time Complexity:** `O(n)`
  - Single pass over `nums` with `O(1)` work per element.
- **Space Complexity:** `O(1)`
  - Only two integer variables (`candidate` and `count`) are used.

## J. Key Learnings

- **Main DSA concept:** **Boyer–Moore Majority Vote Algorithm** (pairwise cancellation).
- **Key observation:** Whenever a running prefix has equal counts of `candidate` and non-`candidate`, discarding that entire prefix leaves the majority element unchanged in the remaining suffix.
- **Common mistakes:**
  - Returning `count` instead of `candidate`.
  - Using `if (count == 0) { candidate = x; count = 1; } else if ...` incorrectly and accidentally decrementing or double-incrementing on the same iteration.
  - Assuming Boyer–Moore verifies existence — without a guaranteed majority, a second validation pass is mandatory!
- **When to reuse this pattern:** Finding elements exceeding frequency thresholds (`> n / 2`, or generalized to `> n / 3` using two candidates).
- **Similar problems:**
  - [Majority Element II](https://leetcode.com/problems/majority-element-ii/) (Medium)
  - [Check If a Number Is Majority Element in a Sorted Array](https://leetcode.com/problems/check-if-a-number-is-majority-element-in-a-sorted-array/) (Easy)
  - [Most Frequent Even Element](https://leetcode.com/problems/most-frequent-even-element/) (Easy)
  - [Minimum Index of a Valid Split](https://leetcode.com/problems/minimum-index-of-a-valid-split/) (Medium)
