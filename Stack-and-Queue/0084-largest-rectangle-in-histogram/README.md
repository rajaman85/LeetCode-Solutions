# 84. Largest Rectangle in Histogram

## A. Problem Overview

| Field | Details |
| --- | --- |
| **Problem #** | 84 |
| **Title** | Largest Rectangle in Histogram |
| **Difficulty** | Hard |
| **Topics & Patterns** | Array, Stack, Monotonic Stack, Range Minimum/Maximum Query |
| **LeetCode URL** | [https://leetcode.com/problems/largest-rectangle-in-histogram/](https://leetcode.com/problems/largest-rectangle-in-histogram/) |
| **C++ Solution** | [0084-largest-rectangle-in-histogram.cpp](./0084-largest-rectangle-in-histogram.cpp) |
| **Interactive Visualization** | [visualization.html](./visualization.html) |

## B. Understand the Problem

- **What is given?** An integer array `heights` where each element represents the height of a vertical bar in a histogram. Every bar has width `1`.
- **What do we need to find?** The maximum area of any axis-aligned rectangle that fits entirely inside the histogram.
- **Conditions:**
  - A rectangle spanning bars `l..r` can be at most as tall as the **shortest** bar in `[l, r]`.
  - Its width is `r - l + 1`, so its area is `min(heights[l..r]) * (r - l + 1)`.
  - Bars can have height `0`, which breaks any positive-height rectangle across that index.
- **Expected output:** A single integer — the largest rectangle area.

### Constraints

- 1 <= heights.length <= 10^(5)
- 0 <= heights[i] <= 10^(4)

## C. Examples

**Example 1:**

- **Input:** `heights = [2,1,5,6,2,3]`
- **Output:** `10`
- **Explanation:** The above is a histogram where width of each bar is 1. The largest rectangle spans indices `2` and `3` (heights `5` and `6`), giving height `5` and width `2`, for an area of `5 * 2 = 10` units.

**Example 2:**

- **Input:** `heights = [2,4]`
- **Output:** `4`
- **Explanation:** Using just the second bar gives area `4 * 1 = 4`. Using both bars gives height `min(2, 4) = 2` and width `2`, also area `4`.

## D. Brute Force Approach

For every bar `i`, assume `heights[i]` is the limiting (shortest) height of a rectangle and expand left and right as long as neighboring bars are at least as tall as `heights[i]`:

1. Set `left = i`, move `left` left while `left >= 0 && heights[left] >= heights[i]`.
2. Set `right = i`, move `right` right while `right < n && heights[right] >= heights[i]`.
3. Compute `width = right - left - 1` and update `ans = max(ans, heights[i] * width)`.

- **Time Complexity:** `O(n^2)` — each bar may scan the entire array in the worst case (for example, all bars of equal height).
- **Space Complexity:** `O(1)`.
- **Why optimize?** With `n <= 10^5`, `O(n^2)` reaches `10^10` operations and times out. Notice that expanding left/right is literally searching for the **previous smaller bar** and **next smaller bar** — something a monotonic stack finds in `O(n)` total time.

## E. Optimized Approach

- **Main observation:** Any maximal rectangle is bounded in height by some bar `heights[mid]`. Its exact maximal width runs strictly between the **Previous Smaller Element (PSE)** index on the left and the **Next Smaller Element (NSE)** index on the right.
- **Data structure:** A **monotonic increasing stack** (`stack<int> st`) storing **indices** of bars whose heights are strictly/non-strictly increasing from bottom to top.
- **Trailing sentinel trick:** The loop runs from `i = 0` to `i = n` inclusive, treating `heights[n]` as a virtual height `0` (`int curr = (i == n) ? 0 : heights[i];`). Because `0` is less than or equal to every bar height (and strictly less than every positive bar), it automatically flushes all remaining bars from the stack without writing a duplicate cleanup loop.
- **Why it works:**
  - While `heights[st.top()] > curr`, the bar at `st.top()` has just found its **first smaller bar to the right**: index `i`.
  - Pop it and record its height `h = heights[st.top()]`.
  - After popping, the **new** `st.top()` (if the stack is not empty) is the nearest bar to the left that is `<= h`, so the valid span is `(st.top(), i)`, giving `width = i - st.top() - 1`.
  - If the stack is now empty, no smaller bar existed to the left, so the rectangle extends all the way from index `0` to `i - 1`, giving `width = i`.
  - Update `ans = max(ans, h * width)`.
- **Handling equal heights:** Because the condition is strictly `>`, an equal-height bar is *not* popped until a truly smaller bar arrives later. The earlier bar may temporarily compute a slightly shorter width if popped early? Actually no — the *later* equal bar pushes on top; when a smaller bar arrives, the later bar pops first with width bounded by the earlier equal bar, and immediately after, the earlier bar pops with the **full** width spanning both! Thus the maximum is always exact.
- **Beginner intuition:** Imagine bars waiting in line until a shorter bar appears to block them from extending right. The moment a shorter bar walks in, every taller bar waiting on the stack gets "finalized" — its right wall is now, and its left wall is whoever is still standing right behind it on the stack.

## F. Step-by-Step Dry Run

Input: `heights = [2, 1, 5, 6, 2, 3]` (`n = 6`, virtual sentinel `0` at `i = 6`).

| `i` | `curr` | Action (popped bar, height `h`, left wall, `width`, `area`) | Stack after step | `ans` |
| --- | --- | --- | --- | --- |
| 0 | 2 | Stack empty -> push `0` | `[0]` | 0 |
| 1 | 1 | Pop `0` (`h=2`): stack empty -> `width=1`, `area=2*1=2`; push `1` | `[1]` | 2 |
| 2 | 5 | `heights[1]=1 <= 5` -> push `2` | `[1, 2]` | 2 |
| 3 | 6 | `heights[2]=5 <= 6` -> push `3` | `[1, 2, 3]` | 2 |
| 4 | 2 | Pop `3` (`h=6`): new top `2` -> `width=4-2-1=1`, `area=6` | `[1, 2]` | 6 |
| 4 | 2 | Pop `2` (`h=5`): new top `1` -> `width=4-1-1=2`, `area=10` | `[1]` | **10** |
| 4 | 2 | `heights[1]=1 <= 2` -> push `4` | `[1, 4]` | 10 |
| 5 | 3 | `heights[4]=2 <= 3` -> push `5` | `[1, 4, 5]` | 10 |
| 6 | 0 | Pop `5` (`h=3`): new top `4` -> `width=6-4-1=1`, `area=3` | `[1, 4]` | 10 |
| 6 | 0 | Pop `4` (`h=2`): new top `1` -> `width=6-1-1=4`, `area=8` | `[1]` | 10 |
| 6 | 0 | Pop `1` (`h=1`): stack empty -> `width=6`, `area=6`; push `6` | `[6]` | 10 |

Final returned value: **`10`** (from bar `h = 5` spanning indices `[2, 3]`).

## G. Visual Explanation

```mermaid
flowchart TD
    A["i = 0 to n, ans = 0, empty stack st"] --> B["curr = (i == n) ? 0 : heights[i]"]
    B --> C{"st not empty AND heights[st.top()] > curr?"}
    C -->|Yes| D["h = heights[st.top()]; st.pop()"]
    D --> E["width = st.empty() ? i : i - st.top() - 1"]
    E --> F["ans = max(ans, h * width)"]
    F --> C
    C -->|No| G["st.push(i)"]
    G --> H{"i < n?"}
    H -->|Yes| I["i++"]
    I --> B
    H -->|No| J["Return ans"]
```

Bars enter the stack in non-decreasing height order. Whenever `curr` breaks that order, taller bars pop and compute their maximal rectangle bounded by `i` on the right and the new `st.top()` on the left.

[Open interactive visualization](./visualization.html)

## H. C++ Solution

```cpp
/*
 * Problem: 84. Largest Rectangle in Histogram
 * Difficulty: Hard
 * Primary Topic: Stack and Queue
 * Approach: Monotonic increasing index stack with trailing sentinel zero
 * Time Complexity: O(n)
 * Space Complexity: O(n)
 * Link: https://leetcode.com/problems/largest-rectangle-in-histogram/
 */

class Solution {
public:
    int largestRectangleArea(vector<int>& heights) {
        stack<int> st;
        int n = heights.size();
        int ans = 0;

        for (int i = 0; i <= n; i++) {
            int curr = (i == n) ? 0 : heights[i];

            while (!st.empty() && heights[st.top()] > curr) {
                int h = heights[st.top()];
                st.pop();

                int width = st.empty() ? i : i - st.top() - 1;

                ans = max(ans, h * width);
            }

            st.push(i);
        }

        return ans;
    }
};
```

### Code Walkthrough

- `for (int i = 0; i <= n; i++)` runs one extra iteration with `curr = 0` so every bar still on `st` gets popped and evaluated.
- `while (!st.empty() && heights[st.top()] > curr)` pops every bar strictly taller than `curr` because `i` is the first bar to their right that limits their height.
- `st.pop()` **must** happen before computing `width`, because `width` depends on the *new* top of the stack (the previous bar left of the popped one).
- `width = st.empty() ? i : i - st.top() - 1;` calculates the exact count of bars from the bar just after the left wall up to `i - 1`.
- Overflow note: with `heights[i] <= 10^4` and `n <= 10^5`, the maximum possible area is `10^9`, which fits safely in a 32-bit signed `int` (limit `~2.14 * 10^9`).
- Standalone compilation note: this snippet omits `#include <vector>`, `<stack>`, and `<algorithm>` (provided automatically by LeetCode's judge).

## I. Complexity Analysis

- **Time Complexity:** `O(n)` — every index from `0` to `n` is pushed onto the stack exactly once and popped at most once. Although there is a `while` loop inside the `for` loop, the total number of pops across the whole execution cannot exceed `n + 1`.
- **Space Complexity:** `O(n)` — in the worst case (a strictly increasing histogram), all `n` indices are stored on the stack before the sentinel flushes them.

## J. Key Learnings

- **Main DSA concept:** Monotonic increasing stack of indices + sentinel flush.
- **Key observation:** The largest rectangle using bar `i` as its full height stretches from `previousSmaller(i) + 1` to `nextSmaller(i) - 1`.
- **Common mistakes:**
  - Storing bar *heights* instead of *indices* (you lose the ability to compute width).
  - Forgetting to flush the remaining stack elements after the array ends (the trailing sentinel `0` fixes this cleanly).
  - Using `i - st.top()` instead of `i - st.top() - 1` (off-by-one width).
  - Computing `width` before popping `st.top()`.
- **When to reuse this pattern:** Any problem asking for the largest area/span where the minimum (or maximum) element controls a contiguous subarray.
- **Similar problems:**
  - [Maximal Rectangle](https://leetcode.com/problems/maximal-rectangle/) (Hard)
  - [Maximum Score of a Good Subarray](https://leetcode.com/problems/maximum-score-of-a-good-subarray/) (Hard)
