# 733. Flood Fill

## A. Problem Overview

- **Problem #:** 733
- **Title:** Flood Fill
- **Difficulty:** Easy
- **Topics & Patterns:** Array, Depth-First Search (DFS), Breadth-First Search (BFS), Matrix, Flood Fill
- **LeetCode URL:** [https://leetcode.com/problems/flood-fill/](https://leetcode.com/problems/flood-fill/)
- **C++ Solution:** [0733-flood-fill.cpp](./0733-flood-fill.cpp)

## B. Understand the Problem

- **What is given?**
  - An `m x n` integer grid `image` representing pixel colors.
  - Starting coordinates `(sr, sc)` and a target `color`.
- **What do we need to find?**
  - The modified `image` after performing a paint-bucket **flood fill** starting at `(sr, sc)`.
- **Conditions:**
  - Recolor `(sr, sc)` and every pixel **4-directionally connected** (horizontally or vertically) to it that shares the **exact same original color** as `image[sr][sc]`.
  - Diagonal neighbors do not connect.
  - If the starting pixel already has `color`, nothing changes.
- **Expected output:**
  - The updated 2D integer grid `image`.

## C. Examples

### Example 1

```
Input: image = [[1,1,1],[1,1,0],[1,0,1]], sr = 1, sc = 1, color = 2
Output: [[2,2,2],[2,2,0],[2,0,1]]
Explanation:
From the center of the image with position (sr, sc) = (1, 1) (i.e., the red pixel), all pixels connected by a path of the same color as the starting pixel (i.e., the blue pixels) are colored with the new color.
Note the bottom corner is not colored 2, because it is not horizontally or vertically connected to the starting pixel.
```

Starting pixel `(1,1)` has `oldColor = 1`. Every `1` reachable via up/down/left/right steps changes to `2`. Pixel `(2,2)` is also `1`, but it is only diagonally adjacent to `(1,1)`, so it stays `1`.

### Example 2

```
Input: image = [[0,0,0],[0,0,0]], sr = 0, sc = 0, color = 0
Output: [[0,0,0],[0,0,0]]
Explanation:
The starting pixel is already colored with 0, which is the same as the target color. Therefore, no changes are made to the image.
```

Because `oldColor (0) == color (0)`, we return immediately without doing any DFS (which would otherwise loop infinitely!).

### Constraints

- `m == image.length`
- `n == image[i].length`
- `1 <= m, n <= 50`
- `0 <= image[i][j], color < 2^16`
- `0 <= sr < m`
- `0 <= sc < n`

## D. Brute Force Approach

Flood fill already visits only the single connected component containing `(sr, sc)` once, so there is no slower meaningful brute-force baseline to compare against. The only real pitfall is omitting the `oldColor == color` check or failing to recolor before recursing, both of which cause infinite recursion rather than merely slow runtime.

## E. Optimized Approach

- **Main observation:** Flood fill is simply a single **DFS** (or BFS) starting from `(sr, sc)` that replaces pixels matching `oldColor` with `color`.
- **The crucial edge-case guard:**
  - If `oldColor == color`, immediately return `image`!
  - Why? Because recoloring a pixel from `0` to `0` doesn't change its value, so `image[sr][sc] != oldColor` would never stop recursion and adjacent cells would call each other forever.
- **Data structures:** Modifies `image` directly in-place (acting as both output and visited marker), using only the DFS call stack.
- **Beginner intuition:** Just like clicking the **Paint Bucket tool** in an image editor — paint the clicked pixel, then spread in 4 directions (down, up, right, left) repainting any touching pixel that still has the old color.
- **Iterative alternative:** A BFS queue produces the exact same output in `O(m * n)` time and space without recursion stack depth limits.

## F. Step-by-Step Dry Run

Input (**Example 1**): `image = [[1,1,1],[1,1,0],[1,0,1]]`, `sr = 1, sc = 1, color = 2`.
`oldColor = image[1][1] = 1`. Since `1 != 2`, call `dfs(image, 1, 1, 2, 1)`.
Direction order in code: down `(r+1, c)`, up `(r-1, c)`, right `(r, c+1)`, left `(r, c-1)`.

| Step | Call `(r, c)` | Value before | Action | Grid state after |
| :---: | :---: | :---: | :--- | :--- |
| 1 | `(1, 1)` | `1` | Recolor -> `2`; recurse down `(2,1)` | `[[1,1,1],[1,2,0],[1,0,1]]` |
| 2 | `(2, 1)` | `0` | `!= 1`, return | unchanged |
| 3 | `(0, 1)` | `1` | Recolor -> `2`; recurse down `(1,1)`(2), up `(-1,1)`(OOB), right `(0,2)` | `[[1,2,1],[1,2,0],[1,0,1]]` |
| 4 | `(0, 2)` | `1` | Recolor -> `2`; down `(1,2)`(0), up OOB, right OOB, left `(0,1)`(2) | `[[1,2,2],[1,2,0],[1,0,1]]` |
| 5 | `(0, 0)` | `1` | (from `(0,1)` left) Recolor -> `2`; recurse down `(1,0)` | `[[2,2,2],[1,2,0],[1,0,1]]` |
| 6 | `(1, 0)` | `1` | Recolor -> `2`; recurse down `(2,0)` | `[[2,2,2],[2,2,0],[1,0,1]]` |
| 7 | `(2, 0)` | `1` | Recolor -> `2`; all 4 neighbors OOB/`0`/`2`, return | `[[2,2,2],[2,2,0],[2,0,1]]` |
| 8 | Back in `(1,1)` | `2` | Right `(1,2)` is `0` (return); left `(1,0)` is `2` (return) | `[[2,2,2],[2,2,0],[2,0,1]]` |

Notice `(2, 2)` is never reached because it has no 4-directional path of `1`s connecting it to `(1, 1)`.

**Final Output:** `[[2,2,2],[2,2,0],[2,0,1]]`

## G. Visual Explanation

```mermaid
flowchart TD
    START["floodFill(sr, sc, color)"] --> EQ{"oldColor == color?"}
    EQ -- "Yes" --> DONE["return image immediately"]
    EQ -- "No" --> DFS["dfs(r, c)"]
    DFS --> CHK{"OOB or image[r][c] != oldColor?"}
    CHK -- "Yes" --> RET["return"]
    CHK -- "No" --> PAINT["image[r][c] = color"]
    PAINT --> D4["Recurse: down, up, right, left"]
```

Recoloring each pixel immediately changes its value away from `oldColor`, so it automatically marks the pixel as visited. The upfront `oldColor == color` check guarantees this invariant always holds.

## H. C++ Solution

```cpp
/*
 * Problem: 733. Flood Fill
 * Difficulty: Easy
 * Primary Topic: Graphs
 * Approach: Recursive DFS recoloring connected matching region
 * Time Complexity: O(m * n)
 * Space Complexity: O(m * n)
 * Link: https://leetcode.com/problems/flood-fill/
 */

class Solution {
public:
    void dfs(vector<vector<int>>& image, int sr, int sc, int color, int oldColor) {
        int m = image.size();
        int n = image[0].size();

        if (sr < 0 || sc < 0 || sr >= m || sc >= n || image[sr][sc] != oldColor)
            return;

        image[sr][sc] = color;

        dfs(image, sr + 1, sc, color, oldColor);
        dfs(image, sr - 1, sc, color, oldColor);
        dfs(image, sr, sc + 1, color, oldColor);
        dfs(image, sr, sc - 1, color, oldColor);
    }

    vector<vector<int>> floodFill(vector<vector<int>>& image, int sr, int sc, int color) {
        int oldColor = image[sr][sc];

        if (oldColor == color)
            return image;

        dfs(image, sr, sc, color, oldColor);

        return image;
    }
};
```

### Code Breakdown

- **Guard check:** `if (oldColor == color) return image;` prevents infinite recursion when target color matches starting color (Example 2).
- **Base case:** Stops if `(sr, sc)` leaves the grid or does not match `oldColor` (which covers both different colors and already-repainted pixels).
- **Recolor in-place:** `image[sr][sc] = color;` paints the pixel before exploring its 4 orthogonal neighbors.
- **Note:** Modifies `image` directly as expected by returning the modified grid; assumes non-empty grid (`1 <= m, n <= 50`).

## I. Complexity Analysis

Let `m` be the number of rows and `n` be the number of columns.

- **Time Complexity:** `O(m * n)`.
  - *Why:* Every pixel in the starting connected component is visited and recolored once, checking its 4 neighbors in `O(1)` time each.
- **Space Complexity:** `O(m * n)`.
  - *Why:* No extra grid is allocated, but the recursion call stack can reach depth `m * n` if all pixels match `oldColor`.

## J. Key Learnings

- **Main DSA concept:** Classic **4-directional Grid Flood Fill** (DFS).
- **Key observation:** Changing a cell from `oldColor` to `color` only doubles as a "visited" marker when `oldColor != color`!
- **Common mistakes:**
  - Forgetting `if (oldColor == color) return image;` -> **Stack Overflow / MLE / TLE**!
  - Checking `image[r][c] == color` instead of `image[r][c] != oldColor` (wrongly spreads into unrelated colors).
  - Including diagonal directions.
- **When to reuse this pattern:** Paint-bucket fills, region replacement, boundary coloring, connected-component marking.
- **Similar problems:**
  - [Island Perimeter](https://leetcode.com/problems/island-perimeter/) (Easy)
