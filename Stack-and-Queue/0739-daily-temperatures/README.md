# 739. Daily Temperatures

## A. Problem Overview

| Field | Details |
| --- | --- |
| **Problem #** | 739 |
| **Title** | Daily Temperatures |
| **Difficulty** | Medium |
| **Topics & Patterns** | Array, Stack, Monotonic Stack |
| **LeetCode URL** | [https://leetcode.com/problems/daily-temperatures/](https://leetcode.com/problems/daily-temperatures/) |
| **C++ Solution** | [0739-daily-temperatures.cpp](./0739-daily-temperatures.cpp) |
| **Interactive Visualization** | [visualization.html](./visualization.html) |

## B. Understand the Problem

- **What is given?** An integer array `temperatures` where `temperatures[i]` is the temperature on day `i`.
- **What do we need to find?** For every day `i`, how many days you must wait until a **strictly warmer** temperature occurs (`j > i` and `temperatures[j] > temperatures[i]`).
- **Conditions:**
  - Return the **distance** `j - i` (not the warmer temperature value itself).
  - If no warmer future day exists, leave `answer[i] = 0`.
- **Expected output:** An array `answer` of length `temperatures.length`.

### Constraints

- 1 <= temperatures.length <= 10^(5)
- 30 <= temperatures[i] <= 100

## C. Examples

**Example 1:**

- **Input:** `temperatures = [73,74,75,71,69,72,76,73]`
- **Output:** `[1,1,4,2,1,1,0,0]`
- **Explanation:** Day 0 (`73`) waits 1 day for `74`; Day 2 (`75`) waits 4 days for `76` (day 6); Days 6 (`76`) and 7 (`73`) have no warmer future day so their answers are `0`.

**Example 2:**

- **Input:** `temperatures = [30,40,50,60]`
- **Output:** `[1,1,1,0]`
- **Explanation:** Every day except the last immediately sees a warmer temperature the very next day.

**Example 3:**

- **Input:** `temperatures = [30,60,90]`
- **Output:** `[1,1,0]`
- **Explanation:** Same strictly increasing pattern: wait 1 day for day 0 and day 1, and `0` for the final day.

## D. Brute Force Approach

For each day `i`, scan forward `j = i + 1 .. n - 1` until `temperatures[j] > temperatures[i]`. When found, set `ans[i] = j - i` and break.

- **Time Complexity:** `O(n^2)` — on a decreasing array, every day scans to the end.
- **Space Complexity:** `O(1)` auxiliary.
- **Why optimize?** With `n <= 10^5`, `O(n^2)` requires up to `5 * 10^9` comparisons and will time out.

## E. Optimized Approach

- **Main observation:** This is **Next Greater Element** where we record the **index difference** `i - idx` instead of the value `temperatures[i]`.
- **Data structures:**
  1. `vector<int> ans(n, 0)`: pre-filled with `0` so days without a warmer future day automatically have answer `0`.
  2. `stack<int> st`: a **monotonic decreasing stack of day indices** waiting for a warmer day.
- **Why it works:**
  - Days sit on `st` in non-increasing temperature order.
  - When day `i` arrives with temperature `temperatures[i]`: while `st` is non-empty and `temperatures[i] > temperatures[st.top()]`, day `i` is the **first** warmer day for `idx = st.top()`.
  - Pop `idx` and set `ans[idx] = i - idx`.
  - Push `i` onto `st` so it can wait for its own warmer day.
- **Beginner intuition:** Think of unresolved days as cool days stacked in order waiting for a warm front. The moment a warmer day arrives, it resolves every cooler day sitting on top of the stack, and the wait time is simply `today - that_day`.
- **Alternative `O(1)` extra-space approach:** You can also iterate backwards from `n - 1` to `0` and jump using already-computed `ans` offsets (`j += ans[j]`), achieving `O(n)` time and `O(1)` extra space (excluding output). The monotonic stack submitted here is simpler, more general, and easier to adapt to related problems.

## F. Step-by-Step Dry Run

Input: `temperatures = [73, 74, 75, 71, 69, 72, 76, 73]`, `ans = [0,0,0,0,0,0,0,0]`, `st = []`.

| Day `i` | Temp | Action (popped `idx`, wait `i - idx`) | Stack after (idx:temp) | `ans` |
| --- | --- | --- | --- | --- |
| 0 | 73 | Empty -> push `0` | `[0:73]` | `[0,0,0,0,0,0,0,0]` |
| 1 | 74 | Pop `0` (`74>73`), `ans[0]=1-0=1`; push `1` | `[1:74]` | `[1,0,0,0,0,0,0,0]` |
| 2 | 75 | Pop `1` (`75>74`), `ans[1]=2-1=1`; push `2` | `[2:75]` | `[1,1,0,0,0,0,0,0]` |
| 3 | 71 | `71<=75` -> push `3` | `[2:75, 3:71]` | `[1,1,0,0,0,0,0,0]` |
| 4 | 69 | `69<=71` -> push `4` | `[2:75, 3:71, 4:69]` | `[1,1,0,0,0,0,0,0]` |
| 5 | 72 | Pop `4` (`ans[4]=5-4=1`), pop `3` (`ans[3]=5-3=2`); push `5` | `[2:75, 5:72]` | `[1,1,0,2,1,0,0,0]` |
| 6 | 76 | Pop `5` (`ans[5]=6-5=1`), pop `2` (`ans[2]=6-2=4`); push `6` | `[6:76]` | `[1,1,4,2,1,1,0,0]` |
| 7 | 73 | `73<=76` -> push `7` | `[6:76, 7:73]` | `[1,1,4,2,1,1,0,0]` |

Days `6` and `7` remain on the stack, retaining their default `0`. Final output: **`[1, 1, 4, 2, 1, 1, 0, 0]`**.

## G. Visual Explanation

```mermaid
flowchart TD
    A["ans(n, 0), empty stack st"] --> B["Loop i = 0 to n - 1"]
    B --> C{"st not empty AND temp[i] > temp[st.top()]?"}
    C -->|Yes| D["idx = st.top(); st.pop()"]
    D --> E["ans[idx] = i - idx"]
    E --> C
    C -->|No| F["st.push(i)"]
    F --> G{"i + 1 < n?"}
    G -->|Yes| B
    G -->|No| H["Return ans"]
```

Each cooler day waits on the stack until a warmer day pops it and writes the exact day gap `i - idx` into `ans[idx]`.

[Open interactive visualization](./visualization.html)

## H. C++ Solution

```cpp
/*
 * Problem: 739. Daily Temperatures
 * Difficulty: Medium
 * Primary Topic: Stack and Queue
 * Approach: Monotonic decreasing stack of day indices
 * Time Complexity: O(n)
 * Space Complexity: O(n)
 * Link: https://leetcode.com/problems/daily-temperatures/
 */

class Solution {
public:
    vector<int> dailyTemperatures(vector<int>& temperatures) {
        int n = temperatures.size();

        vector<int> ans(n, 0);
        stack<int> st;

        for (int i = 0; i < n; i++) {
            while (!st.empty() && temperatures[i] > temperatures[st.top()]) {
                int idx = st.top();
                st.pop();

                ans[idx] = i - idx;
            }

            st.push(i);
        }

        return ans;
    }
};
```

### Code Walkthrough

- `vector<int> ans(n, 0);` avoids needing a post-loop cleanup to assign `0` to unresolved days.
- `while (!st.empty() && temperatures[i] > temperatures[st.top()])` uses strict `>` because an equal temperature is not *warmer*.
- Storing indices `i` inside `st` lets us both look up `temperatures[st.top()]` and compute the wait distance `i - idx`.
- Standalone compilation note: omits `#include <vector>` and `<stack>` (auto-included by LeetCode).

## I. Complexity Analysis

- **Time Complexity:** `O(n)` — each day index `0..n-1` is pushed onto `st` once and popped at most once, so total inner-loop work across the whole scan is at most `n` pops.
- **Space Complexity:** `O(n)` — in the worst case (a strictly decreasing sequence), all `n` day indices remain on `st`, plus `O(n)` for `ans`.

## J. Key Learnings

- **Main DSA concept:** Monotonic decreasing stack storing **indices**.
- **Key observation:** Whenever a problem asks "how far until the next larger/smaller element?", store indices on a monotonic stack and subtract `current_index - popped_index`.
- **Common mistakes:**
  - Pushing temperature values instead of indices (then you can't calculate `i - idx`).
  - Using `>=` instead of `>` (equal temperatures do not count as warmer).
  - Assigning `ans[i] = ...` instead of `ans[idx] = ...` (updating the wrong day).
- **When to reuse this pattern:** Waiting-time, stock-span, visibility, and next-warmer/next-greater distance problems.
- **Similar problems:**
  - [Next Greater Element I](https://leetcode.com/problems/next-greater-element-i/) (Easy)
  - [Online Stock Span](https://leetcode.com/problems/online-stock-span/) (Medium)
