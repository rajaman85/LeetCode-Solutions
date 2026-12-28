# 3665. Twisted Mirror Path Count

## A. Problem Overview

- **Problem:** 3665. Twisted Mirror Path Count
- **Difficulty:** Medium
- **Topics / Patterns:** Array, Dynamic Programming, Matrix
- **Language:** C++
- **LeetCode Link:** [https://leetcode.com/problems/twisted-mirror-path-count/](https://leetcode.com/problems/twisted-mirror-path-count/)
- **Solution File:** [3665-twisted-mirror-path-count.cpp](./3665-twisted-mirror-path-count.cpp)

## B. Understand the Problem

You have an `m x n` grid where `0` is an empty cell and `1` is a mirror. A robot starts at `(0, 0)` and wants to reach `(m - 1, n - 1)` moving only **right** or **down**.

When the robot moves into a mirror (`grid[i][j] == 1`), it immediately bounces:
- Entering while moving **right** deflects it **down** to `(i + 1, j)`.
- Entering while moving **down** deflects it **right** to `(i, j + 1)`.

Return the number of unique valid paths modulo `10^9 + 7`. Paths deflected outside the grid are invalid.

## C. Examples

- **Example 1:** `grid = [[0,1,0],[0,0,1],[1,0,0]]` → **`5`**
- **Example 2:** `grid = [[0,0],[0,0]]` → **`2`** (classic right-down or down-right).
- **Example 3:** `grid = [[0,1,1],[1,1,0]]` → **`1`**
  - `(0,0) → (0,1)[M] → (1,1)[M] → (1,2)` is valid.
  - `(0,0) → (1,0)[M] → (1,1)[M] → (2,1)` goes out of bounds.

## D. Brute Force Approach

Run DFS simulating every possible right/down choice and bouncing at mirrors.

- **Time Complexity:** Exponential (`O(2^(m+n))`) — massive overlap of repeated cells and directions.
- **Space Complexity:** `O(m + n)` recursion stack.

## E. Optimized Approach

Because reflection depends on the **direction the robot arrived from**, a plain 2D `dp[i][j]` is not enough. Instead, use a 3D push-DP:

- `dp[i][j][0]` = ways to arrive at `(i, j)` moving **right** (from `(i, j - 1)`).
- `dp[i][j][1]` = ways to arrive at `(i, j)` moving **down** (from `(i - 1, j)`).

Initialize `dp[0][0][0] = 1` (since `grid[0][0] == 0`, both outgoing directions receive `total = 1`). Allocate `(m + 1) x (n + 1)` so pushes to `i + 1` or `j + 1` never need bounds checks.

For each cell `(i, j)`:
- If **empty (`grid[i][j] == 0`)**: combine `total = right + down`, then push `total` right (`dp[i][j + 1][0]`) and down (`dp[i + 1][j][1]`).
- If **mirror (`grid[i][j] == 1`)**: bounce without merging!
  - `right` bounces **down** → `dp[i + 1][j][1] += right`.
  - `down` bounces **right** → `dp[i][j + 1][0] += down`.

Answer: `(dp[m - 1][n - 1][0] + dp[m - 1][n - 1][1]) % MOD`.

## F. Step-by-Step Dry Run

`grid = [[0, 1, 1], [1, 1, 0]]` (`m = 2, n = 3`):

| Cell `(i, j)` | Type | Incoming `(right, down)` | Pushes performed |
| :---: | :---: | :---: | :--- |
| `(0, 0)` | empty | `(1, 0)` | `dp[0][1][0] += 1`, `dp[1][0][1] += 1` |
| `(0, 1)` | mirror | `(1, 0)` | `right` bounces down: `dp[1][1][1] += 1` |
| `(0, 2)` | mirror | `(0, 0)` | nothing |
| `(1, 0)` | mirror | `(0, 1)` | `down` bounces right: `dp[1][1][0] += 1` |
| `(1, 1)` | mirror | `(1, 1)` | `right` bounces down to `(2,1)` (ignored); `down` bounces right: `dp[1][2][0] += 1` |
| `(1, 2)` | target | `(1, 0)` | Answer: `1 + 0 =` **`1`** |

## G. Visual Explanation

```mermaid
flowchart TD
    S["Cell (i, j): right = dp[i][j][0], down = dp[i][j][1]"] --> T{"grid[i][j] == 0?"}
    T -- Yes --> E1["total = (right + down) % MOD"]
    E1 --> E2["Push total to (i, j+1, right) and (i+1, j, down)"]
    T -- No --> M1["right bounces down to (i+1, j, down)"]
    T -- No --> M2["down bounces right to (i, j+1, right)"]
```

## H. C++ Solution

```cpp
class Solution {
public:
    int uniquePaths(vector<vector<int>>& grid) {
        const int MOD = 1e9 + 7;

        int m = grid.size();
        int n = grid[0].size();

        vector<vector<vector<int>>> dp(
            m + 1, vector<vector<int>>(n + 1, vector<int>(2, 0))
        );

        dp[0][0][0] = 1;

        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                int right = dp[i][j][0];
                int down = dp[i][j][1];

                if (grid[i][j] == 0) {
                    int total = (right + down) % MOD;

                    dp[i][j + 1][0] = (dp[i][j + 1][0] + total) % MOD;
                    dp[i + 1][j][1] = (dp[i + 1][j][1] + total) % MOD;
                }
                else {
                    dp[i + 1][j][1] = (dp[i + 1][j][1] + right) % MOD;
                    dp[i][j + 1][0] = (dp[i][j + 1][0] + down) % MOD;
                }
            }
        }

        return (dp[m - 1][n - 1][0] + dp[m - 1][n - 1][1]) % MOD;
    }
};
```

- Padding the table to `(m + 1) x (n + 1)` silently absorbs paths reflected past the bottom or right edge.
- Reading `dp[m - 1][n - 1]` works because the constraints guarantee `grid[m - 1][n - 1] == 0` and `(0, 0)` is also `0`.

## I. Complexity Analysis

- **Time Complexity:** `O(m * n)` — each cell is visited once in row-major order.
- **Space Complexity:** `O(m * n)` — for the `dp[m+1][n+1][2]` table.

## J. Key Learnings

- **Main Concept:** Adding a small direction dimension to grid DP cleanly models chain reflections without recursive simulation.
- **Common Mistake:** Using 2D `dp[i][j]`, which loses whether the robot entered a mirror moving right or down.
- **When to Reuse:** Grid path counting where transition behavior depends on the previous move direction (mirrors, turn limits, momentum).
