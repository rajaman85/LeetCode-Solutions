## A. Problem Overview

- **Problem:** 1992. Find All Groups of Farmland
- **Difficulty:** Medium
- **Topics & Patterns:** Array, Depth-First Search, Breadth-First Search, Matrix
- **LeetCode URL:** [Find All Groups of Farmland](https://leetcode.com/problems/find-all-groups-of-farmland/)
- **Solution File:** [1992-find-all-groups-of-farmland.cpp](./1992-find-all-groups-of-farmland.cpp)

## B. Understand the Problem

- **What is given?** An `m x n` binary matrix `land`, where `0` represents forest and `1` represents farmland.
- **What do we need to find?** The top-left corner `(r1, c1)` and bottom-right corner `(r2, c2)` of every group of farmland, formatted as `[r1, c1, r2, c2]`.
- **Conditions:**
  - Every farmland group is guaranteed to be a solid **rectangle** of `1`s.
  - No two groups are 4-directionally adjacent (they do not share edges).
  - If there are no farmland groups, return an empty 2D array. Answers may be returned in any order.
- **Expected output:** A `vector<vector<int>>` containing `[r1, c1, r2, c2]` for each rectangle.

## C. Examples

### Example 1

```
Input: land = [[1,0,0],[0,1,1],[0,1,1]]
Output: [[0,0,0,0],[1,1,2,2]]
Explanation:
The first group has a top left corner at land[0][0] and a bottom right corner at land[0][0].
The second group has a top left corner at land[1][1] and a bottom right corner at land[2][2].
```

### Example 2

```
Input: land = [[1,1],[1,1]]
Output: [[0,0,1,1]]
Explanation:
The first group has a top left corner at land[0][0] and a bottom right corner at land[1][1].
```

### Example 3

```
Input: land = [[0]]
Output: []
Explanation:
There are no groups of farmland.
```

### Constraints

- `m == land.length`
- `n == land[i].length`
- `1 <= m, n <= 300`
- `land` consists of only `0`'s and `1`'s.
- Groups of farmland are rectangular in shape.

## D. Brute Force Approach

A general grid DFS/BFS flood-fill finds every connected component of `1`s, tracks the min/max row and column seen in each component, and marks visited cells (either via a separate `visited[m][n]` matrix or by overwriting `1`s with `0`s).

- **Time Complexity:** `O(m * n)` — visits each cell once.
- **Space Complexity:** `O(m * n)` for the visited array and DFS/BFS stack/queue (or `O(min(m, n))` to `O(m * n)` if mutating the input matrix).
- **Why optimize?** Because the problem guarantees **isolated rectangles**, flood-fill does unnecessary work visiting every interior cell and uses extra memory (or mutates `land`). We can detect each rectangle purely from its top-left corner in `O(1)` auxiliary space without modifying the grid!

## E. Optimized Approach

- **Main observation:** A cell `(i, j)` is the **top-left corner** of a farmland rectangle **if and only if**:
  1. `land[i][j] == 1`
  2. The cell directly above it is either out of bounds (`i == 0`) or forest (`land[i - 1][j] == 0`).
  3. The cell directly to its left is either out of bounds (`j == 0`) or forest (`land[i][j - 1] == 0`).
- **Algorithm:**
  1. Scan every cell `(i, j)` in row-major order.
  2. Skip any cell that is not a top-left corner.
  3. When a top-left corner is found, walk **down** column `j` while `land[r + 1][j] == 1` to find bottom row `r`.
  4. Walk **right** along row `i` while `land[i][c + 1] == 1` to find right column `c`.
  5. Append `{i, j, r, c}` to `ans`.
- **Why it works:** Because groups are guaranteed to be solid non-adjacent rectangles, extending straight down from the top-left gives the exact bottom row `r2`, and extending straight right gives the exact right column `c2`. No other corner can satisfy all three conditions!
- **Beginner intuition:** Think of spotting rectangles on graph paper just by looking for corners that have empty space above and to the left, then measuring height and width with a ruler.

## F. Step-by-Step Dry Run

Input: `land = [[1, 0, 0], [0, 1, 1], [0, 1, 1]]` (`m = 3, n = 3`)

| `(i, j)` | `land[i][j]` | Top clear? | Left clear? | Top-left corner? | Down walk `r` | Right walk `c` | Recorded |
| --- | --- | --- | --- | --- | --- | --- | --- |
| `(0, 0)` | `1` | Yes (`i==0`) | Yes (`j==0`) | **Yes** | `0` (`land[1][0]==0`) | `0` (`land[0][1]==0`) | `[0, 0, 0, 0]` |
| `(0, 1)` | `0` | — | — | No | — | — | — |
| `(0, 2)` | `0` | — | — | No | — | — | — |
| `(1, 0)` | `0` | — | — | No | — | — | — |
| `(1, 1)` | `1` | Yes (`land[0][1]==0`) | Yes (`land[1][0]==0`) | **Yes** | `1 -> 2` | `1 -> 2` | `[1, 1, 2, 2]` |
| `(1, 2)` | `1` | Yes | No (`land[1][1]==1`) | No | — | — | — |
| `(2, 0)` | `0` | — | — | No | — | — | — |
| `(2, 1)` | `1` | No (`land[1][1]==1`) | Yes | No | — | — | — |
| `(2, 2)` | `1` | No | No | No | — | — | — |

Final result: **`[[0, 0, 0, 0], [1, 1, 2, 2]]`**.

## G. Visual Explanation

```mermaid
flowchart TD
    A["Scan cell (i, j)"] --> B{"land[i][j] == 1?"}
    B -- No --> S["Skip cell"]
    B -- Yes --> C{"Top is 0/edge AND Left is 0/edge?"}
    C -- No --> S
    C -- Yes --> D["Walk down column j to find bottom row r"]
    D --> E["Walk right row i to find right col c"]
    E --> F["Push {i, j, r, c} to ans"]
```

Only top-left corners trigger the two perpendicular boundary walks; interior cells, right-edge cells, and bottom-edge cells fail the top/left neighbor check and are skipped immediately.

## H. C++ Solution

```cpp
/*
 * Problem: 1992. Find All Groups of Farmland
 * Difficulty: Medium
 * Primary Topic: Arrays
 * Approach: Detect top-left corners of land rectangles and expand right/down
 * Time Complexity: O(m * n)
 * Space Complexity: O(1)
 * Link: https://leetcode.com/problems/find-all-groups-of-farmland/
 */

class Solution {
public:
    vector<vector<int>> findFarmland(vector<vector<int>>& land) {
        int m = land.size();
        int n = land[0].size();

        vector<vector<int>> ans;

        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {

                if (land[i][j] == 1 &&
                    (i == 0 || land[i - 1][j] == 0) &&
                    (j == 0 || land[i][j - 1] == 0)) {

                    int r = i, c = j;

                    while (r + 1 < m && land[r + 1][j] == 1) {
                        r++;
                    }

                    while (c + 1 < n && land[i][c + 1] == 1) {
                        c++;
                    }

                    ans.push_back({i, j, r, c});
                }
            }
        }

        return ans;
    }
};
```

### Key Code Breakdown

- **Top-left corner predicate:** `land[i][j] == 1 && (i == 0 || land[i - 1][j] == 0) && (j == 0 || land[i][j - 1] == 0)` relies on short-circuit evaluation (`||`) so `land[i - 1][j]` and `land[i][j - 1]` are never accessed out of bounds.
- **Boundary walks:** Only the left edge (`column j`) and top edge (`row i`) are scanned — never the interior! Since rectangles cannot touch, the first `0` (or grid edge) marks the exact rectangle boundary.
- **Non-mutating:** Unlike flood-fill solutions that overwrite `1`s to `0`s, this leaves `land` completely untouched.
- **Precondition note:** Uses `land[0].size()`, which is guaranteed safe by the constraint `1 <= m, n <= 300`.

## I. Complexity Analysis

- **Time Complexity:** `O(m * n)`
  - The outer loops inspect every cell `(i, j)` once.
  - Because rectangles are disjoint, each cell belongs to at most one rectangle's left edge (visited at most once by the vertical `while` loop) and at most one rectangle's top edge (visited at most once by the horizontal `while` loop). So total cell reads are bounded by `3 * m * n`.
- **Space Complexity:** `O(1)` auxiliary space (excluding the output array `ans`).
  - No `visited` matrix, recursion stack, or BFS queue is allocated.

## J. Key Learnings

- **Main DSA concept:** Matrix geometric property exploitation (invariant-based corner detection).
- **Key observation:** When connected components are guaranteed to be disjoint axis-aligned rectangles, you don't need DFS/BFS at all — checking top and left neighbors uniquely identifies every component's origin.
- **Common mistakes:**
  - Checking `land[i - 1][j] == 0` *before* `i == 0` (causes out-of-bounds crash).
  - Forgetting that diagonal neighbors do *not* merge groups (only 4-directional adjacency counts — notice Example 1 has `(0,0)` and `(1,1)` diagonally touching).
  - Using this trick on arbitrarily shaped islands (fails if components aren't rectangles!).
- **When to reuse this pattern:** Counting ships in a battleship grid, detecting non-overlapping rectangular regions in binary grids, or any grid problem with strong shape guarantees.
- **Similar problems:**
  - [200. Number of Islands](https://leetcode.com/problems/number-of-islands/) (Medium)
  - [1905. Count Sub Islands](https://leetcode.com/problems/count-sub-islands/) (Medium)
  - [419. Battleships in a Board](https://leetcode.com/problems/battleships-in-a-board/) (Medium)
