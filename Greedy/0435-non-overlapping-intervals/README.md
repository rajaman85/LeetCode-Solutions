## A. Problem Overview

| Field | Details |
| :--- | :--- |
| **Problem Number** | 435 |
| **Title** | Non-overlapping Intervals |
| **Difficulty** | Medium |
| **Topics & Patterns** | Array, Dynamic Programming, Greedy, Sorting |
| **LeetCode URL** | [Non-overlapping Intervals](https://leetcode.com/problems/non-overlapping-intervals/) |
| **C++ Solution** | [0435-non-overlapping-intervals.cpp](./0435-non-overlapping-intervals.cpp) |
| **Interactive Visualization** | [Open interactive visualization](./visualization.html) |

## B. Understand the Problem

- **What is given?** An array `intervals` where each element is `[start_i, end_i]`.
- **What to find?** The **minimum number of intervals to remove** so that all remaining intervals do not overlap.
- **Important condition:** Intervals that only **touch at a point** are considered **non-overlapping**. For example, `[1, 2]` and `[2, 3]` are valid together.
- **Expected output:** A single integer equal to the minimum number of removals.

## C. Examples

Official examples from LeetCode:

**Example 1:**

```
Input: intervals = [[1,2],[2,3],[3,4],[1,3]]
Output: 1
Explanation: [1,3] can be removed and the rest of the intervals are non-overlapping.
```

**Example 2:**

```
Input: intervals = [[1,2],[1,2],[1,2]]
Output: 2
Explanation: You need to remove two [1,2] to make the rest of the intervals non-overlapping.
```

**Example 3:**

```
Input: intervals = [[1,2],[2,3]]
Output: 0
Explanation: You don't need to remove any of the intervals since they're already non-overlapping.
```

**Constraints:**

- `1 <= intervals.length <= 10^(5)`
- `intervals[i].length == 2`
- `-5 * 10^(4) <= starti < endi <= 5 * 10^(4)`

## D. Brute Force Approach

1. Try every subset of intervals (or recursively choose to keep or skip each interval while checking for overlaps with the previously kept interval).
2. Track the largest non-overlapping subset size `maxKeep`, then return `n - maxKeep`.
3. **Complexity:** Subset enumeration is `O(2^n)`. Even sorting by start time and running LIS-style DP takes `O(n^2)` time and `O(n)` space.
4. **Why optimization is needed:** Since `n <= 10^5`, `O(n^2)` times out immediately. We need an `O(n log n)` greedy solution.

## E. Optimized Approach

- **Main observation (classic Activity Selection Problem):** Minimizing the number of intervals *removed* is identical to **maximizing the number of non-overlapping intervals kept**.
- **Greedy strategy — sort by end time:**
  Always keep the compatible interval that **finishes earliest**. Why? Because an earlier end time leaves the **maximum remaining space** on the number line for future intervals.
- **How the single pass works:**
  1. Sort `intervals` ascending by `end` (`a[1] < b[1]`).
  2. Keep the first interval: `end = intervals[0][1]`, `count = 0`.
  3. For each remaining interval `i` from `1` to `n - 1`:
     - If `intervals[i][0] < end`: it **overlaps** with the last kept interval. Because we sorted by end time, `intervals[i][1] >= end`, so keeping the current interval instead would only restrict future choices more. Therefore remove `intervals[i]` (`count++`) and leave `end` unchanged!
     - Else (`intervals[i][0] >= end`): no overlap (touching endpoints allowed!). Keep it and update `end = intervals[i][1]`.
- **Beginner intuition:** Think of scheduling meetings in one conference room. If two meetings clash, always keep the one that ends sooner so you free up the room as early as possible.

## F. Step-by-Step Dry Run

Tracing **Example 1:** `intervals = [[1,2], [2,3], [3,4], [1,3]]`

After sorting by end time (`a[1]`): `[[1,2], [2,3], [1,3], [3,4]]`.
*(Note: `[2,3]` and `[1,3]` tie on `end = 3`, so `std::sort` may place either one first. Both orders keep one interval ending at `3` and remove the other, producing the same answer `1`.)*

| `i` | Interval | `start < end`? | Decision | `end` | `count` (removed) |
| :---: | :---: | :---: | :--- | :---: | :---: |
| Init (`0`) | `[1, 2]` | — | Keep first interval | `2` | `0` |
| `1` | `[2, 3]` | `2 < 2`? No | Keep (touching is valid!) | `3` | `0` |
| `2` | `[1, 3]` | `1 < 3`? Yes | Overlap → Remove `[1, 3]` | `3` | `1` |
| `3` | `[3, 4]` | `3 < 3`? No | Keep | `4` | `1` |

Final result returned: **`1`**.

## G. Visual Explanation

[Open interactive visualization](./visualization.html)

```mermaid
flowchart TD
    A["Sort intervals ascending by end time a[1]"] --> B["Keep intervals[0]: end = intervals[0][1], count = 0"]
    B --> C["Loop i from 1 to n - 1"]
    C --> D{"intervals[i][0] < end?"}
    D -- "Yes (overlap)" --> E["Remove interval: count++ (keep smaller end)"]
    D -- "No (compatible)" --> F["Keep interval: end = intervals[i][1]"]
    E --> G{"More intervals?"}
    F --> G
    G -- "Yes" --> C
    G -- "No" --> H["Return count"]
```

By scanning in order of earliest end time, every conflict is resolved instantly by keeping whichever interval finishes first.

## H. C++ Solution

```cpp
/*
 * Problem: 435. Non-overlapping Intervals
 * Difficulty: Medium
 * Primary Topic: Greedy
 * Approach: Sort intervals by end time and count overlapping removals
 * Time Complexity: O(n log n)
 * Space Complexity: O(log n)
 * Link: https://leetcode.com/problems/non-overlapping-intervals/
 */

class Solution {
public:
    int eraseOverlapIntervals(vector<vector<int>>& intervals) {
        sort(intervals.begin(), intervals.end(), [](const vector<int>& a, const vector<int>& b) {
            return a[1] < b[1];
        });

        int count = 0;
        int end = intervals[0][1];

        for (int i = 1; i < intervals.size(); i++) {
            if (intervals[i][0] < end) {
                count++;
            } else {
                end = intervals[i][1];
            }
        }

        return count;
    }
};
```

**Line-by-line breakdown:**

- `sort(..., [](const vector<int>& a, const vector<int>& b) { return a[1] < b[1]; });`: Sorts intervals by finish time using `const&` parameters to avoid copying vectors during comparisons.
- `int end = intervals[0][1];`: Initializes the end time of the last kept interval (safe because constraint guarantees `intervals.length >= 1`).
- `if (intervals[i][0] < end) count++;`: Strict `<` ensures touching intervals like `[1, 2]` and `[2, 3]` are **not** counted as overlapping. When overlapping, we drop the current interval since its end time is `>= end`.
- `else end = intervals[i][1];`: When non-overlapping, we accept the interval and advance `end`.

## I. Complexity Analysis

- **Time Complexity: `O(n log n)`**
  Sorting `n` intervals takes `O(n log n)` time, followed by a single `O(n)` greedy scan.
- **Space Complexity: `O(log n)`**
  No extra arrays are allocated; `O(log n)` accounts for the recursion stack space used by C++ `std::sort` (introsort).

## J. Key Learnings

- **Main DSA concept:** Greedy interval scheduling (Activity Selection).
- **Key observation:** Sort by **end time**, not start time! Sorting by start time requires extra logic to pick the smaller end when intervals overlap, whereas sorting by end time guarantees the already-kept interval always ends earlier.
- **Common mistakes:**
  - Using `<=` instead of `<` when checking overlap (wrongly removing touching intervals like `[1, 2]` and `[2, 3]`).
  - Sorting by start time or interval length — neither guarantees optimality without extra tracking (e.g., a short interval sitting right in the middle of two compatible long ones).
- **When to reuse this pattern:** Selecting the maximum number of non-overlapping tasks/meetings, or removing the fewest conflicting ranges.
- **Similar problems:**
  - [Minimum Number of Arrows to Burst Balloons](https://leetcode.com/problems/minimum-number-of-arrows-to-burst-balloons/) (Medium)
  - [Determine if Two Events Have Conflict](https://leetcode.com/problems/determine-if-two-events-have-conflict/) (Easy)
