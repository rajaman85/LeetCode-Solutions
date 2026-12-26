## A. Problem Overview

| Field | Details |
| :--- | :--- |
| **Problem Number** | 452 |
| **Title** | Minimum Number of Arrows to Burst Balloons |
| **Difficulty** | Medium |
| **Topics & Patterns** | Array, Greedy, Sorting |
| **LeetCode URL** | [Minimum Number of Arrows to Burst Balloons](https://leetcode.com/problems/minimum-number-of-arrows-to-burst-balloons/) |
| **C++ Solution** | [0452-minimum-number-of-arrows-to-burst-balloons.cpp](./0452-minimum-number-of-arrows-to-burst-balloons.cpp) |

## B. Understand the Problem

- **What is given?** An array `points` where each element `[xstart, xend]` represents the horizontal span of a balloon taped onto a wall.
- **What to find?** The **minimum number of vertical arrows** needed to burst **every** balloon.
- **Conditions:** An arrow shot at coordinate `x` bursts any balloon where `xstart <= x <= xend` (endpoints **inclusive**, so touching balloons can share one arrow).
- **Expected output:** A single integer equal to the minimum arrow count.

## C. Examples

Official examples from LeetCode:

**Example 1:**

```
Input: points = [[10,16],[2,8],[1,6],[7,12]]
Output: 2
Explanation: The balloons can be burst by 2 arrows:
- Shoot an arrow at x = 6, bursting the balloons [2,8] and [1,6].
- Shoot an arrow at x = 11, bursting the balloons [10,16] and [7,12].
```

**Example 2:**

```
Input: points = [[1,2],[3,4],[5,6],[7,8]]
Output: 4
Explanation: One arrow needs to be shot for each balloon for a total of 4 arrows.
```

**Example 3:**

```
Input: points = [[1,2],[2,3],[3,4],[4,5]]
Output: 2
Explanation: The balloons can be burst by 2 arrows:
- Shoot an arrow at x = 2, bursting the balloons [1,2] and [2,3].
- Shoot an arrow at x = 4, bursting the balloons [3,4] and [4,5].
```

**Constraints:**

- `1 <= points.length <= 10^(5)`
- `points[i].length == 2`
- `-2^(31) <= xstart < xend <= 2^(31) - 1`

## D. Brute Force Approach

1. Consider shooting arrows at every balloon's right endpoint `xend` and trying all subsets of endpoints (or recursively choosing an unburst balloon and picking the x-coordinate inside it that bursts the most remaining balloons).
2. Alternatively, checking intersections across pairs without sorting takes `O(n^2)` time.
3. **Complexity:** Exhaustive subset search is exponential, and pairwise checking is `O(n^2)`.
4. **Why optimization is needed:** With `n <= 10^5` and coordinates spanning the entire 32-bit signed range `[-2^31, 2^31 - 1]`, we cannot sweep every integer coordinate or do `O(n^2)` work. Sorting + greedy solves it in `O(n log n)`.

## E. Optimized Approach

- **Main observation:** To burst the balloon that ends **earliest** (`end = points[0][1]`), we *must* shoot an arrow somewhere at or before `end`. Shooting **right at `x = end`** is always optimal because it still bursts the earliest-ending balloon while pushing the arrow as far right as possible to hit the maximum number of later overlapping balloons!
- **Algorithm:**
  1. Handle empty input defensively (`return 0`).
  2. Sort `points` ascending by right endpoint `a[1] < b[1]`. (Using `<` avoids signed 32-bit subtraction overflow that `a[1] - b[1]` would cause near `INT_MIN` / `INT_MAX`!)
  3. Shoot the first arrow at `end = points[0][1]` (`arrows = 1`).
  4. For every subsequent balloon `points[i]`:
     - If `points[i][0] <= end`: it overlaps `x = end`, so the existing arrow bursts it too — do nothing.
     - If `points[i][0] > end`: it starts strictly after the previous arrow, so we **must** shoot a new arrow at `end = points[i][1]` and increment `arrows++`.
- **Connection to LeetCode 435 (Non-overlapping Intervals):** This is literally the dual problem! The minimum number of arrows equals the maximum number of **strictly disjoint** intervals (`xstart > end`).
- **Beginner intuition:** Always aim your next dart at the right edge of the leftmost remaining unpopped balloon. Any balloon whose left edge hasn't passed that dart gets popped for free.

## F. Step-by-Step Dry Run

Tracing **Example 1:** `points = [[10,16], [2,8], [1,6], [7,12]]`

After sorting by right endpoint (`xend`): `[[1,6], [2,8], [7,12], [10,16]]`

| `i` | Balloon `[start, end]` | `start > end_arrow`? | Action | `arrows` | `end` (arrow x) |
| :---: | :---: | :---: | :--- | :---: | :---: |
| Init (`0`) | `[1, 6]` | — | Shoot first arrow at `x = 6` | `1` | `6` |
| `1` | `[2, 8]` | `2 > 6`? No | Popped by arrow at `6` | `1` | `6` |
| `2` | `[7, 12]` | `7 > 6`? Yes | New arrow at `x = 12` | `2` | `12` |
| `3` | `[10, 16]` | `10 > 12`? No | Popped by arrow at `12` | `2` | `12` |

Final result returned: **`2`**.

**Quick check on Example 3** (`[[1,2], [2,3], [3,4], [4,5]]`):
- Shoot arrow 1 at `end = 2` -> bursts `[1,2]` and `[2,3]` (`2 > 2` is false).
- `[3,4]` has `3 > 2` -> shoot arrow 2 at `end = 4` -> bursts `[3,4]` and `[4,5]` (`4 > 4` is false).
- Returns **`2`**.

## G. Visual Explanation

```mermaid
flowchart TD
    A["Sort balloons ascending by xend (a[1] < b[1])"] --> B["arrows = 1, end = points[0][1]"]
    B --> C["Loop i from 1 to n - 1"]
    C --> D{"points[i][0] > end?"}
    D -- "Yes (missed)" --> E["arrows++, end = points[i][1]"]
    D -- "No (burst!)" --> F["Keep same arrow position end"]
    E --> G{"More balloons?"}
    F --> G
    G -- "Yes" --> C
    G -- "No" --> H["Return arrows"]
```

Notice how clean the condition is: because balloons are sorted by `xend`, the moment a balloon starts strictly past `end`, no earlier arrow can reach it and shooting at its own `xend` maximizes future hits.

## H. C++ Solution

```cpp
/*
 * Problem: 452. Minimum Number of Arrows to Burst Balloons
 * Difficulty: Medium
 * Primary Topic: Greedy
 * Approach: Sort balloons by right endpoint and greedily place arrows
 * Time Complexity: O(n log n)
 * Space Complexity: O(log n)
 * Link: https://leetcode.com/problems/minimum-number-of-arrows-to-burst-balloons/
 */

class Solution {
public:
    int findMinArrowShots(vector<vector<int>>& points) {
        if (points.empty())
            return 0;

        sort(points.begin(), points.end(), [](const vector<int>& a, const vector<int>& b) {
            return a[1] < b[1];
        });

        int arrows = 1;
        long long end = points[0][1];

        for (int i = 1; i < points.size(); i++) {
            if (points[i][0] > end) {
                arrows++;
                end = points[i][1];
            }
        }

        return arrows;
    }
};
```

**Line-by-line breakdown:**

- `if (points.empty()) return 0;`: Defensive guard for empty input.
- `sort(..., [](const vector<int>& a, const vector<int>& b) { return a[1] < b[1]; });`: Sorts by right endpoint safely without integer overflow (`<` instead of subtraction).
- `long long end = points[0][1];`: Stores the active arrow coordinate safely as `long long` (even though `int` also holds values in `[-2^31, 2^31 - 1]` with no arithmetic performed on `end`).
- `if (points[i][0] > end)`: Strict `>` allows touching balloons (`xstart == end`) to be burst by the same arrow.

## I. Complexity Analysis

- **Time Complexity: `O(n log n)`**
  Sorting `n` balloons dominates the runtime; the subsequent greedy scan is `O(n)`.
- **Space Complexity: `O(log n)`**
  Only scalar variables are allocated, plus `O(log n)` recursion stack space inside C++ `std::sort` (introsort).

## J. Key Learnings

- **Main DSA concept:** Greedy interval stabbing / earliest finish time.
- **Key observation:** Shooting at the right endpoint of the earliest-ending balloon never hurts optimality and maximizes overlap with subsequent balloons.
- **Common mistakes:**
  - Writing a comparator `return a[1] - b[1] < 0;` — overflows signed 32-bit `int` when coordinates are `-2^31` and `2^31 - 1`! Always use `a[1] < b[1]`.
  - Using `>=` instead of `>` when checking if a new arrow is needed (forgetting touching balloons share an arrow).
- **When to reuse this pattern:** Finding the minimum number of points/events needed to cover/stab a collection of closed intervals.
- **Similar problems:**
  - [Meeting Rooms II](https://leetcode.com/problems/meeting-rooms-ii/) (Medium)
  - [Non-overlapping Intervals](https://leetcode.com/problems/non-overlapping-intervals/) (Medium)
