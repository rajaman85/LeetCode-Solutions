# 1267. Count Servers that Communicate

## A. Problem Overview

- **Problem:** 1267. Count Servers that Communicate
- **Difficulty:** Medium
- **Topics / Patterns:** Array, Matrix, Counting
- **Language:** C++
- **LeetCode Link:** [https://leetcode.com/problems/count-servers-that-communicate/](https://leetcode.com/problems/count-servers-that-communicate/)
- **Solution File:** [1267-count-servers-that-communicate.cpp](./1267-count-servers-that-communicate.cpp)

## B. Understand the Problem

Given an `m x n` binary grid where `1` means a server and `0` means empty, two servers can communicate if they share the **same row** or **same column**. Count how many servers can communicate with at least one other server.

## C. Examples

- **Example 1:** `[[1,0],[0,1]]` → `0` (isolated).
- **Example 2:** `[[1,0],[1,1]]` → `3` (all three share a row or column with another server).
- **Example 3:** `[[1,1,0,0],[0,0,1,0],[0,0,1,0],[0,0,0,1]]` → `4` (only `(3,3)` is isolated).

## D. Brute Force Approach

For every server, scanning its entire row and column takes `O(m * n * (m + n))`. Precomputing row/column counts drops it to `O(m * n)`.

## E. Optimized Approach

1. Pass 1: count servers in each row (`rows[i]`) and each column (`cols[j]`).
2. Pass 2: a server at `(i, j)` can communicate iff `rows[i] > 1 || cols[j] > 1`.

## F. Step-by-Step Dry Run

`[[1,0],[1,1]]` → `rows = [1, 2]`, `cols = [2, 1]`.

| Cell `(i, j)` | Value | `rows[i] > 1 \|\| cols[j] > 1` | Counted? |
| :---: | :---: | :---: | :---: |
| `(0, 0)` | `1` | `1 > 1 \|\| 2 > 1` → true | Yes (`1`) |
| `(1, 0)` | `1` | `2 > 1 \|\| 2 > 1` → true | Yes (`2`) |
| `(1, 1)` | `1` | `2 > 1 \|\| 1 > 1` → true | Yes (`3`) |

## G. Visual Explanation

```mermaid
flowchart LR
    A["Pass 1: count rows[i] and cols[j]"] --> B["Pass 2: for each cell with grid[i][j] == 1"]
    B --> C{"rows[i] > 1 or cols[j] > 1?"}
    C -- Yes --> D["ans++"]
    C -- No --> E["Isolated server (skip)"]
```

## H. C++ Solution

```cpp
class Solution {
public:
    int countServers(vector<vector<int>>& grid) {
        int m = grid.size();
        int n = grid[0].size();

        vector<int> rows(m, 0), cols(n, 0);

        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if (grid[i][j] == 1) {
                    rows[i]++;
                    cols[j]++;
                }
            }
        }

        int ans = 0;

        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if (grid[i][j] == 1 && (rows[i] > 1 || cols[j] > 1)) {
                    ans++;
                }
            }
        }

        return ans;
    }
};
```

## I. Complexity Analysis

- **Time Complexity:** `O(m * n)` — two clean passes over the grid.
- **Space Complexity:** `O(m + n)` — `rows` and `cols` arrays.

## J. Key Learnings

- **Main Concept:** Row/column frequency precomputation beats graph DFS/DSU when connectivity is purely axis-aligned!
- **Similar:** **1582. Special Positions in a Binary Matrix**.
