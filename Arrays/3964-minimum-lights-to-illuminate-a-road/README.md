# 3964. Minimum Lights to Illuminate a Road

## A. Problem Overview

- **Problem:** 3964. Minimum Lights to Illuminate a Road
- **Difficulty:** Medium
- **Topics / Patterns:** Array, Prefix Sum (Difference Array), Greedy
- **Language:** C++
- **LeetCode Link:** [https://leetcode.com/problems/minimum-lights-to-illuminate-a-road/](https://leetcode.com/problems/minimum-lights-to-illuminate-a-road/)
- **Solution File:** [3964-minimum-lights-to-illuminate-a-road.cpp](./3964-minimum-lights-to-illuminate-a-road.cpp)
- **Visual Walkthrough:** [visual.gif](./visual.gif)

## B. Understand the Problem

You have a road with positions `0` through `n - 1` represented by array `lights`.
- If `lights[i] = v > 0`, a working bulb at `i` lights up `[max(0, i - v), min(n - 1, i + v)]`.
- If `lights[i] = 0`, there is no working bulb at `i`.

You can install new bulbs anywhere. Each new bulb installed at position `j` lights up radius `1`: `[max(0, j - 1), min(n - 1, j + 1)]`.

Return the **minimum** number of new bulbs needed so every position `0..n-1` is lit.

## C. Examples

- **Example 1:** `lights = [0,0,0,0]` → **`2`**
  - Place one bulb at position `1` (covers `[0, 1, 2]`) and one at position `3` (covers `[2, 3]`).
- **Example 2:** `lights = [0,0,0,2,0]` → **`1`**
  - Existing bulb at `3` covers `[1, 2, 3, 4]`. One new bulb at `1` covers `[0, 1, 2]`, lighting the entire road.

## D. Brute Force Approach

Create a boolean `lit[n]` array and mark every position inside `[i - lights[i], i + lights[i]]` using a nested loop.

- **Time Complexity:** `O(n^2)` in the worst case when bulbs have large radii — too slow for `n <= 10^5`.
- **Space Complexity:** `O(n)`.

## E. Optimized Approach

Combine a **difference array** (to record all initial bulbs in `O(n)`) with a **greedy left-to-right sweep**:

1. For every existing bulb `v = lights[i] > 0`, mark `[l, r]` using `diff[l]++` and `diff[r + 1]--`.
2. Sweep `i` from `0` to `n - 1`, maintaining running `coverage += diff[i]`.
3. Whenever `coverage == 0` at the leftmost dark position `i`:
   - We **must** cover `i`. Placing the new bulb as far right as possible — at `i + 1` — covers `[i, i + 1, i + 2]`, giving maximum future benefit without leaving `i` dark!
   - Increment `ans++`, raise `coverage++` immediately, and schedule its end with `diff[min(n, i + 3)]--`.

## F. Step-by-Step Dry Run

`lights = [0, 0, 0, 2, 0]` (`n = 5`):
- Existing bulb at `i = 3, v = 2`: range `[1, 4]` → `diff = [0, 1, 0, 0, 0, -1]`.

| `i` | `diff[i]` added | `coverage` | Dark? | Action |
| :---: | :---: | :---: | :---: | :--- |
| 0 | `0` | `0` | Yes | Place bulb at `1` (covers `[0, 2]`): `ans = 1`, `coverage = 1`, `diff[3]--` |
| 1 | `+1` | `2` | No | — |
| 2 | `0` | `2` | No | — |
| 3 | `-1` | `1` | No | — |
| 4 | `0` | `1` | No | — |

Result: **`ans = 1`**.

## G. Visual Explanation

![Animated Difference Array and Greedy Sweep for 3964](./visual.gif)

```mermaid
flowchart TD
    A["For each lights[i] > 0: diff[l]++, diff[r + 1]--"] --> B["Sweep i = 0..n-1 with coverage += diff[i]"]
    B --> C{"coverage == 0?"}
    C -- Yes --> D["ans++; coverage++; diff[min(n, i + 3)]--"]
    C -- No --> E["Position i is already lit"]
    D --> B
    E --> B
```

## H. C++ Solution

```cpp
class Solution {
public:
    int minLights(vector<int>& lights) {
        int n = lights.size();
        vector<int> ravelunico = lights;
        vector<int> diff(n + 1, 0);

        for (int i = 0; i < n; i++) {
            if (ravelunico[i] > 0) {
                int l = max(0, i - ravelunico[i]);
                int r = min(n - 1, i + ravelunico[i]);

                diff[l]++;
                diff[r + 1]--;
            }
        }

        int ans = 0, coverage = 0;

        for (int i = 0; i < n; i++) {
            coverage += diff[i];

            if (coverage == 0) {
                ans++;

                coverage++;
                diff[min(n, i + 3)]--;
            }
        }

        return ans;
    }
};
```

- `diff` has size `n + 1` so `diff[r + 1]--` is always in bounds even when `r == n - 1`.
- Adding a bulb at `i + 1` covers indices `i, i + 1, i + 2`, so its effect stops at index `min(n, i + 3)`.

## I. Complexity Analysis

- **Time Complexity:** `O(n)` — one pass to populate `diff`, one pass to sweep and greedily place bulbs.
- **Space Complexity:** `O(n)` — for `diff` (and `ravelunico`).

## J. Key Learnings

- **Main Concept:** Range updates via a difference array paired with greedy interval covering.
- **Common Mistake:** Using `diff[i + 2]--` instead of `diff[i + 3]--` (a radius-1 bulb placed at `i + 1` covers 3 positions: `i`, `i + 1`, `i + 2`).
- **When to Reuse:** Problems where you must greedily patch uncovered spots on a 1D line with fixed-width intervals (like minimum sprinklers / bulbs / routers).
