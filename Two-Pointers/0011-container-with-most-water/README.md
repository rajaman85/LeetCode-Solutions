# 11. Container With Most Water

## A. Problem Overview

- **Problem #:** 11
- **Title:** Container With Most Water
- **Difficulty:** Medium
- **Topics & Patterns:** Array, Two Pointers, Greedy
- **LeetCode URL:** https://leetcode.com/problems/container-with-most-water/
- **C++ Solution:** [0011-container-with-most-water.cpp](./0011-container-with-most-water.cpp)
- **Interactive Visualization:** [visualization.html](./visualization.html)

## B. Understand the Problem

- **What is given?** An integer array `height` of length `n`, where each index `i` represents a vertical line drawn from `(i, 0)` to `(i, height[i])`.
- **What do we need to find?** Two vertical lines that, together with the x-axis, form a container holding the **maximum possible amount of water**.
- **Conditions:**
  - The container cannot be slanted, so the water level is capped by the shorter of the two chosen lines: `min(height[left], height[right])`.
  - The width of the container is the horizontal distance between the two indices: `right - left`.
  - Area = `min(height[left], height[right]) * (right - left)`.
- **Expected output:** A single integer representing the maximum area of water a container can store.

**Constraints:**

- `n == height.length`
- `2 <= n <= 10^(5)`
- `0 <= height[i] <= 10^(4)`

## C. Examples

### Example 1

- **Input:** `height = [1,8,6,2,5,4,8,3,7]`
- **Output:** `49`
- **Explanation:** The above vertical lines are represented by array `[1,8,6,2,5,4,8,3,7]`. In this case, the max area of water (blue section) the container can contain is `49`. Choosing index `1` (`height = 8`) and index `8` (`height = 7`) gives `min(8, 7) * (8 - 1) = 7 * 7 = 49`.

### Example 2

- **Input:** `height = [1,1]`
- **Output:** `1`
- **Explanation:** There are only two lines, both of height `1`, separated by width `1 - 0 = 1`. The only container has area `min(1, 1) * 1 = 1`.

## D. Brute Force Approach

Check every possible pair of lines `(i, j)` with `0 <= i < j < n`:

1. Initialize `ans = 0`.
2. For each `i` from `0` to `n - 1`:
   - For each `j` from `i + 1` to `n - 1`:
     - Compute `area = min(height[i], height[j]) * (j - i)`.
     - Update `ans = max(ans, area)`.
3. Return `ans`.

- **Time Complexity:** `O(n^2)` — there are `n * (n - 1) / 2` pairs.
- **Space Complexity:** `O(1)` — only scalar variables are used.
- **Why optimization is needed:** With `n <= 10^5`, checking roughly `5 * 10^9` pairs causes Time Limit Exceeded (TLE).

## E. Optimized Approach

**Main Observation (Greedy Two Pointers):**

Start with the **widest possible container**: `left = 0` and `right = n - 1`. At any step, the area is limited by the **shorter** wall:

```text
area = min(height[left], height[right]) * (right - left)
```

If we want to shrink the width by `1` to look for a taller container, which pointer should we move?

- If we move the **taller** wall inward, the width decreases, and the height is still capped by the shorter wall (or an even shorter one). So the area **cannot possibly improve** for any pair involving that shorter wall.
- Therefore, we can safely discard the **shorter** wall by moving its pointer inward, because we have already found the best possible container that uses that wall with the remaining range.

**Data Structures Used:** Just two integer indices (`left`, `right`) and `ans` — no extra data structures.

**Tie-Breaking Note:** In the submitted code, when `height[left] == height[right]`, the `else` branch executes `right--`. This is completely valid: if a better container exists strictly inside `[left + 1, right - 1]`, neither `left` nor `right` can be part of it anyway (since any narrower pair using `left` or `right` has height at most `height[left]` and smaller width).

**Beginner Intuition:** Think of squeezing a rectangle inward from the ends. Width always shrinks by `1` each step, so the only hope to gain area is to find a **taller** limiting wall. Keeping the shorter wall guarantees you can never raise the water level.

## F. Step-by-Step Dry Run

Trace on **Example 1**: `height = [1, 8, 6, 2, 5, 4, 8, 3, 7]` (`n = 9`).

| Step | `left` | `right` | `height[left]` | `height[right]` | `h = min` | `width = right - left` | `area = h * width` | `ans` | Move |
| :--- | :---: | :---: | :---: | :---: | :---: | :---: | :---: | :---: | :--- |
| 1 | 0 | 8 | 1 | 7 | 1 | 8 | 8 | 8 | `1 < 7` -> `left++` (to 1) |
| 2 | 1 | 8 | 8 | 7 | 7 | 7 | **49** | **49** | `8 >= 7` -> `right--` (to 7) |
| 3 | 1 | 7 | 8 | 3 | 3 | 6 | 18 | 49 | `8 >= 3` -> `right--` (to 6) |
| 4 | 1 | 6 | 8 | 8 | 8 | 5 | 40 | 49 | `8 >= 8` -> `right--` (to 5) |
| 5 | 1 | 5 | 8 | 4 | 4 | 4 | 16 | 49 | `8 >= 4` -> `right--` (to 4) |
| 6 | 1 | 4 | 8 | 5 | 5 | 3 | 15 | 49 | `8 >= 5` -> `right--` (to 3) |
| 7 | 1 | 3 | 8 | 2 | 2 | 2 | 4 | 49 | `8 >= 2` -> `right--` (to 2) |
| 8 | 1 | 2 | 8 | 6 | 6 | 1 | 6 | 49 | `8 >= 6` -> `right--` (to 1) |
| Stop | 1 | 1 | — | — | — | — | — | **49** | `left < right` is false |

Final returned value: **`49`**.

## G. Visual Explanation

```mermaid
flowchart TD
    A["Initialize left = 0, right = n - 1, ans = 0"] --> B{"left < right?"}
    B -- "No" --> G["Return ans"]
    B -- "Yes" --> C["h = min(height[left], height[right])"]
    C --> D["width = right - left"]
    D --> E["ans = max(ans, h * width)"]
    E --> F{"height[left] < height[right]?"}
    F -- "Yes" --> H["left++ (discard shorter left wall)"]
    F -- "No" --> I["right-- (discard shorter/equal right wall)"]
    H --> B
    I --> B
```

Each iteration computes the area between the current outer walls, updates `ans`, and eliminates the shorter limiting wall. Because `right - left` strictly decreases by `1` each time, the loop runs exactly `n - 1` times.

[Open interactive visualization](./visualization.html)

## H. C++ Solution

```cpp
/*
 * Problem: 11. Container With Most Water
 * Difficulty: Medium
 * Primary Topic: Two Pointers
 * Approach: Greedy inward two-pointer sweep from both ends
 * Time Complexity: O(n)
 * Space Complexity: O(1)
 * Link: https://leetcode.com/problems/container-with-most-water/
 */

class Solution {
public:
    int maxArea(vector<int>& height) {
        int left = 0;
        int right = height.size() - 1;
        int ans = 0;

        while (left < right) {
            int h = min(height[left], height[right]);
            int width = right - left;

            ans = max(ans, h * width);

            if (height[left] < height[right]) {
                left++;
            }
            else {
                right--;
            }
        }

        return ans;
    }
};
```

**Key Lines Explained:**

- `int left = 0; int right = height.size() - 1;` — starts with the maximum possible width.
- `int h = min(height[left], height[right]);` — water cannot rise above the shorter line.
- `int width = right - left;` — distance between the two vertical lines.
- `ans = max(ans, h * width);` — tracks the largest container area seen so far.
- `if (height[left] < height[right]) left++; else right--;` — greedily discards the limiting wall because keeping it with a narrower width can never produce a larger area.
- **Overflow note:** With `height[i] <= 10^4` and `n <= 10^5`, the maximum possible area is `10^4 * 10^5 = 10^9`, which fits safely inside a 32-bit signed `int` (max `~2.14 * 10^9`).

## I. Complexity Analysis

- **Time Complexity:** `O(n)`
  - Every iteration moves either `left` right by `1` or `right` left by `1`, performing `O(1)` work per iteration. They meet after exactly `n - 1` iterations.
- **Space Complexity:** `O(1)`
  - Only a fixed number of integer variables (`left`, `right`, `ans`, `h`, `width`) are allocated regardless of input size.

## J. Key Learnings

- **Main DSA Concept:** Greedy inward two-pointer sweep.
- **Key Observation:** Area is bounded by the *shorter* line; moving the taller line inward can never increase area while reducing width.
- **Common Mistakes:**
  - Trying to move the pointer whose *next* neighbor is taller (wrong greedy rule — you must move the shorter *current* wall).
  - Using `left <= right` instead of `left < right` (harmless here since width is `0`, but unnecessary).
  - Confusing this problem with **Trapping Rain Water** (Problem 42), which sums water across *all* columns rather than picking just two walls.
- **When to Reuse This Pattern:** Whenever you optimize a function of two endpoints `(left, right)` over an array and one endpoint strictly limits the objective value.
- **Similar Problems:**
  - [Trapping Rain Water](https://leetcode.com/problems/trapping-rain-water/) (Hard)
  - [Maximum Tastiness of Candy Basket](https://leetcode.com/problems/maximum-tastiness-of-candy-basket/) (Medium)
  - [House Robber IV](https://leetcode.com/problems/house-robber-iv/) (Medium)
