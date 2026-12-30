# 289. Game of Life

## A. Problem Overview

- **Problem:** 289. Game of Life
- **Difficulty:** Medium
- **Topics / Patterns:** Array, Matrix, Simulation
- **Language:** C++
- **LeetCode Link:** [https://leetcode.com/problems/game-of-life/](https://leetcode.com/problems/game-of-life/)
- **Solution File:** [0289-game-of-life.cpp](./0289-game-of-life.cpp)

## B. Understand the Problem

Given an `m x n` grid of `1`s (live) and `0`s (dead), update the grid **simultaneously** in place using Conway's Game of Life rules based on each cell's 8 neighbors:
- Live cell with `< 2` or `> 3` live neighbors dies (`1 -> 0`).
- Live cell with `2` or `3` live neighbors stays alive (`1 -> 1`).
- Dead cell with exactly `3` live neighbors becomes alive (`0 -> 1`).

## C. Examples

- **Example 1:** `[[0,1,0],[0,0,1],[1,1,1],[0,0,0]]` → `[[0,0,0],[1,0,1],[0,1,1],[0,1,0]]`
- **Example 2:** `[[1,1],[1,0]]` → `[[1,1],[1,1]]` (the single dead cell has 3 live neighbors).

## D. Brute Force Approach

Copy `board` into a second matrix, compute next states from the untouched copy, and write back.

- **Time Complexity:** `O(m * n)`.
- **Space Complexity:** `O(m * n)` extra grid.

## E. Optimized Approach

Encode **both old and new states** inside the same integer cell using two temporary markers:
- `-1`: was **live** (`abs == 1`), becomes **dead** (`<= 0`).
- `2`: was **dead** (`abs != 1`), becomes **live** (`> 0`).

During Pass 1, count neighbors with `abs(board[x][y]) == 1` so we always read the **original** state. In Pass 2, convert every cell with `cell = cell > 0`.

## F. Step-by-Step Dry Run

`board = [[1, 1], [1, 0]]`:

| Cell | Old State | Live Neighbors | Pass 1 Value | Pass 2 (`> 0`) |
| :---: | :---: | :---: | :---: | :---: |
| `(0,0)` | `1` | `2` | `1` | `1` |
| `(0,1)` | `1` | `2` | `1` | `1` |
| `(1,0)` | `1` | `2` | `1` | `1` |
| `(1,1)` | `0` | `3` | `2` | `1` |

Final board: **`[[1, 1], [1, 1]]`**.

## G. Visual Explanation

```mermaid
flowchart LR
    A["Old 1, stays 1 -> 1"] --> D["Pass 2: cell > 0 -> 1"]
    B["Old 0, becomes 1 -> 2"] --> D
    C["Old 1, dies -> -1"] --> E["Pass 2: cell > 0 -> 0"]
    F["Old 0, stays 0 -> 0"] --> E
```

## H. C++ Solution

```cpp
class Solution {
public:
    void gameOfLife(vector<vector<int>>& board) {
        int m = board.size(), n = board[0].size();

        int dx[] = {-1, -1, -1, 0, 0, 1, 1, 1};
        int dy[] = {-1, 0, 1, -1, 1, -1, 0, 1};

        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                int live = 0;

                for (int d = 0; d < 8; d++) {
                    int x = i + dx[d], y = j + dy[d];

                    if (x >= 0 && x < m && y >= 0 && y < n)
                        live += abs(board[x][y]) == 1;
                }

                if (board[i][j] == 1 && (live < 2 || live > 3))
                    board[i][j] = -1;

                else if (board[i][j] == 0 && live == 3)
                    board[i][j] = 2;
            }
        }

        for (auto& row : board)
            for (int& cell : row)
                cell = cell > 0;
    }
};
```

- `abs(board[x][y]) == 1` treats both `1` (live, staying live) and `-1` (live, dying) as originally alive.
- `cell = cell > 0` maps `1` and `2` to `1`, and `0` and `-1` to `0`.

## I. Complexity Analysis

- **Time Complexity:** `O(m * n)` — each cell inspects at most 8 neighbors.
- **Space Complexity:** `O(1)` — updated completely in place.

## J. Key Learnings

- **Main Concept:** In-place sentinel encoding when simultaneous state updates depend on original neighbor values.
- **Common Mistake:** Counting `board[x][y] == 1` instead of `abs(board[x][y]) == 1` (misses cells already marked `-1`).
