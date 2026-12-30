# 3568. Minimum Moves to Clean the Classroom

## A. Problem Overview

- **Problem:** 3568. Minimum Moves to Clean the Classroom
- **Difficulty:** Medium
- **Topics / Patterns:** Array, Bit Manipulation, Breadth-First Search (BFS), Matrix
- **Language:** C++
- **LeetCode Link:** [https://leetcode.com/problems/minimum-moves-to-clean-the-classroom/](https://leetcode.com/problems/minimum-moves-to-clean-the-classroom/)
- **Solution File:** [3568-minimum-moves-to-clean-the-classroom.cpp](./3568-minimum-moves-to-clean-the-classroom.cpp)

## B. Understand the Problem

In an `m x n` grid starting at `'S'` with initial energy `energy`, move up/down/left/right (`1` energy per step) to collect every litter cell `'L'`. Obstacles `'X'` block movement, and reset cells `'R'` restore energy back to full capacity `energy`. Return the minimum moves to collect all `'L'`, or `-1` if impossible.

## C. Examples

- **Example 1:** `classroom = ["S.", "XL"], energy = 2` → **`2`** (`(0,0) -> (0,1) -> (1,1)`).

## D. Brute Force Approach

DFS over all paths without state deduplication blows up exponentially due to cycles and revisits after hitting `'R'`.

## E. Optimized Approach

Run **level-by-level BFS** over the complete state `(mask, r, c, e)`:
- `mask`: bitmask of collected litter items (`0..(1<<k)-1`).
- `(r, c)`: current cell.
- `e`: remaining energy (`0..energy`).

To stay fast and cache-friendly, flatten the 4D state into a single `int` via `encode(r, c, e, mask)` and track visited states in a flat `vector<char> vis`. The first BFS layer reaching `mask == full` gives the exact minimum moves.

## F. Step-by-Step Dry Run

`classroom = ["S.", "XL"], energy = 2` (`k = 1`, `full = 1`):
- Layer 0: `(0, 0, e=2, mask=0)`.
- Layer 1: `(0, 1, e=1, mask=0)` (cell `(1,0)` is `'X'`).
- Layer 2: `(1, 1, e=0, mask=1)` → `mask == full` → return **`2`** (even with `e == 0`, collecting the last litter finishes!).

## G. Visual Explanation

```mermaid
flowchart TD
    A["Assign IDs 0..k-1 to 'L' cells; push encoded (sr, sc, energy, 0)"] --> B["Pop BFS layer (r, c, e, mask)"]
    B --> C{"mask == full?"}
    C -- Yes --> D["Return moves"]
    C -- No --> E{"e == 0?"}
    E -- Yes --> B
    E -- No --> F["Try 4 neighbors; 'R' resets energy; 'L' sets bit; skip visited"]
    F --> B
```

## H. C++ Solution

```cpp
class Solution {
public:
    int minMoves(vector<string>& classroom, int energy) {
        int m = classroom.size(), n = classroom[0].size();

        int sr = 0, sc = 0, k = 0;
        vector<vector<int>> id(m, vector<int>(n, -1));

        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if (classroom[i][j] == 'S') {
                    sr = i;
                    sc = j;
                } else if (classroom[i][j] == 'L') {
                    id[i][j] = k++;
                }
            }
        }

        if (k == 0) return 0;

        int masks = 1 << k;
        int full = masks - 1;
        int E = energy + 1;

        int total = m * n * masks * E;
        vector<char> vis(total, 0);

        auto encode = [&](int r, int c, int e, int mask) {
            return (((mask * m + r) * n + c) * E + e);
        };

        queue<int> q;

        int start = encode(sr, sc, energy, 0);
        q.push(start);
        vis[start] = 1;

        int dr[] = {-1, 1, 0, 0};
        int dc[] = {0, 0, -1, 1};
        int moves = 0;

        while (!q.empty()) {
            int sz = q.size();

            while (sz--) {
                int state = q.front();
                q.pop();

                int e = state % E;
                state /= E;

                int c = state % n;
                state /= n;

                int r = state % m;
                int mask = state / m;

                if (mask == full)
                    return moves;

                if (e == 0)
                    continue;

                for (int d = 0; d < 4; d++) {
                    int nr = r + dr[d];
                    int nc = c + dc[d];

                    if (nr < 0 || nr >= m || nc < 0 || nc >= n)
                        continue;

                    char cell = classroom[nr][nc];

                    if (cell == 'X')
                        continue;

                    int ne = e - 1;

                    if (cell == 'R')
                        ne = energy;

                    int nm = mask;

                    if (id[nr][nc] != -1)
                        nm |= (1 << id[nr][nc]);

                    int next = encode(nr, nc, ne, nm);

                    if (vis[next])
                        continue;

                    vis[next] = 1;
                    q.push(next);
                }
            }

            moves++;
        }

        return -1;
    }
};
```

- Checking `mask == full` **before** `if (e == 0) continue;` is essential so arriving at the final litter with `0` energy left still succeeds!

## I. Complexity Analysis

- **Time Complexity:** `O(m * n * E * 2^k)` where `E = energy + 1` and `k` is the number of litter cells.
- **Space Complexity:** `O(m * n * E * 2^k)` for `vis` and the BFS queue.

## J. Key Learnings

- **Main Concept:** Flattening multi-dimensional BFS state `(mask, r, c, e)` into an integer avoids hash-map overhead and keeps memory contiguous.
- **Common Mistake:** Skipping `e == 0` states before checking if all litter is already collected.
