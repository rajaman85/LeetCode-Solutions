# 51. N-Queens

## A. Problem Overview

- **Problem #:** 51
- **Title:** N-Queens
- **Difficulty:** Hard
- **Topics & Patterns:** Array, Backtracking, Algorithm X
- **LeetCode URL:** [https://leetcode.com/problems/n-queens/](https://leetcode.com/problems/n-queens/)
- **C++ Solution File:** [0051-n-queens.cpp](./0051-n-queens.cpp)
- **Interactive Visualization:** [Open interactive visualization](./visualization.html)

## B. Understand the Problem

- **What is given?** An integer `n` representing an `n x n` chessboard.
- **What to find?** **All distinct configurations** where `n` queens are placed on the board so that **no two queens attack each other**.
- **Conditions:**
  - Queens attack along the same **row**, **column**, **main diagonal (`\`)**, and **anti-diagonal (`/`)**.
  - Represent each board as `vector<string>` with `'Q'` for a queen and `'.'` for an empty square.
  - Return all solutions in any order.
- **Constraints:**
  - `1 <= n <= 9`
- **Expected output:** `vector<vector<string>>` containing every valid board configuration.

## C. Examples

### Example 1

```text
Input: n = 4
Output: [[".Q..","...Q","Q...","..Q."],["..Q.","Q...","...Q",".Q.."]]
Explanation: There exist two distinct solutions to the 4-queens puzzle as shown above
```

Explanation: In both `4 x 4` boards, every row, column, and diagonal contains at most one `'Q'`.

### Example 2

```text
Input: n = 1
Output: [["Q"]]
```

Explanation: A `1 x 1` board has one cell and one valid placement.

## D. Brute Force Approach

Try placing `n` queens on any `n` distinct squares out of `n^2` (`C(n^2, n)` boards), and validate each board at the end. For `n = 9`, `C(81, 9) ≈ 2.6 x 10^11` — completely infeasible.

- **Time Complexity:** `O(C(n^2, n) * n^2)`.
- **Space Complexity:** `O(n^2)` for the board.
- **Why optimization is needed:** Since no two queens can share a row, placing **exactly one queen per row** instantly shrinks the search space to `n!`, and tracking blocked columns and diagonals makes each conflict check `O(1)`.

## E. Optimized Approach

The solution uses **Row-by-Row Backtracking with `O(1)` column & diagonal lookup arrays**:

1. Place **one queen per row**, recursing from `row = 0` to `row = n`.
2. Notice the diagonal math for any cell `(row, c)`:
   - **Same column:** identified by `c` (array `col` of size `n`).
   - **Same main diagonal (`\`):** `row - c` is **constant** along every `\` diagonal! Values range from `-(n - 1)` to `+(n - 1)`, so shift by `n - 1` to get a safe index:
     `d1 = row - c + n - 1` (array `diag1` of size `2 * n - 1`).
   - **Same anti-diagonal (`/`):** `row + c` is **constant** along every `/` diagonal! Values range from `0` to `2n - 2`:
     `d2 = row + c` (array `diag2` of size `2 * n - 1`).
3. At each column `c` in `row`:
   - If `col[c] || diag1[d1] || diag2[d2]`, skip immediately (`O(1)`!).
   - Otherwise, mark `board[row][c] = 'Q'` and set all three flags to `1`.
   - Recurse to `row + 1`.
   - **Backtrack:** restore `board[row][c] = '.'` and reset all three flags to `0`.
4. **Base case:** When `row == n`, all `n` queens are placed safely — push a copy of `board` to `ans`.

- **Beginner intuition:** Walking down the board row by row guarantees row safety for free. Three simple checklists (`col`, `diag1`, `diag2`) instantly tell you whether a square is in another queen's crosshairs without scanning the whole board.

## F. Step-by-Step Dry Run

Tracing **Example 1**: `n = 4` (diagonal index formulas: `d1 = row - c + 3`, `d2 = row + c`).

| Step | `(row, c)` | `(d1, d2)` | Conflict? | Action | Active Queens |
| ---: | :---: | :---: | :--- | :--- | :--- |
| 1 | `(0, 0)` | `(3, 0)` | None | Place Q | `(0,0)` |
| 2 | `(1, 0)` | `(4, 1)` | `col[0]` | Skip | `(0,0)` |
| 3 | `(1, 1)` | `(3, 2)` | `diag1[3]` | Skip | `(0,0)` |
| 4 | `(1, 2)` | `(2, 3)` | None | Place Q | `(0,0), (1,2)` |
| 5 | `(2, 0..3)` | — | `col[0]`, `diag2[3]`, `col[2]`, `diag1[2]` | All blocked! | Backtrack `(1,2)` |
| 6 | `(1, 3)` | `(1, 4)` | None | Place Q | `(0,0), (1,3)` |
| 7 | `(2, 0)` | `(5, 2)` | `col[0]` | Skip | `(0,0), (1,3)` |
| 8 | `(2, 1)` | `(4, 3)` | None | Place Q | `(0,0), (1,3), (2,1)` |
| 9 | `(3, 0..3)` | — | `col[0]`, `col[1]`, `diag1[4]`, `col[3]` | All blocked! | Backtrack `(2,1)`, `(1,3)`, `(0,0)` |
| 10 | `(0, 1)` | `(2, 1)` | None | Place Q | `(0,1)` |
| 11 | `(1, 3)` | `(1, 4)` | None | Place Q | `(0,1), (1,3)` |
| 12 | `(2, 0)` | `(5, 2)` | None | Place Q | `(0,1), (1,3), (2,0)` |
| 13 | `(3, 2)` | `(4, 5)` | None | Place Q -> `row == 4` | **Solution 1!** `[".Q..","...Q","Q...","..Q."]` |
| 14 | Backtrack to row 0, try `(0, 2)` | `(1, 2)` | None | Place `(0,2), (1,0), (2,3), (3,1)` | **Solution 2!** `["..Q.","Q...","...Q",".Q.."]` |
| 15 | Try `(0, 3)` | `(0, 3)` | None | No full 4-queen extension | Done (2 solutions) |

## G. Visual Explanation

```mermaid
flowchart TD
    A["solve(row, n)"] --> B{"row == n?"}
    B -->|"Yes"| C["ans.push_back(board); return"]
    B -->|"No"| D["Loop c = 0 to n - 1"]
    D --> E["d1 = row - c + n - 1, d2 = row + c"]
    E --> F{"col[c] or diag1[d1] or diag2[d2]?"}
    F -->|"Yes"| G["continue (attacked)"]
    F -->|"No"| H["Place 'Q', set col/diag1/diag2 = 1"]
    H --> I["Recurse solve(row + 1, n)"]
    I --> J["Undo 'Q', reset col/diag1/diag2 = 0"]
    J --> G
```

Every `row` tries each column `c`, checks 3 boolean-like flags in `O(1)`, explores `row + 1`, and cleans up all 4 modifications on the way back up.

[Open interactive visualization](./visualization.html)

## H. C++ Solution

```cpp
/*
 * Problem: 51. N-Queens
 * Difficulty: Hard
 * Primary Topic: Backtracking
 * Approach: Row-by-row backtracking with column and diagonal arrays
 * Time Complexity: O(n!)
 * Space Complexity: O(n)
 * Link: https://leetcode.com/problems/n-queens/
 */

class Solution {
public:
    vector<vector<string>> ans;

    void solve(int row, int n, vector<string>& board,
               vector<int>& col, vector<int>& diag1,
               vector<int>& diag2) {

        if (row == n) {
            ans.push_back(board);
            return;
        }

        for (int c = 0; c < n; c++) {
            int d1 = row - c + n - 1;
            int d2 = row + c;

            if (col[c] || diag1[d1] || diag2[d2]) {
                continue;
            }

            board[row][c] = 'Q';
            col[c] = diag1[d1] = diag2[d2] = 1;

            solve(row + 1, n, board, col, diag1, diag2);

            board[row][c] = '.';
            col[c] = diag1[d1] = diag2[d2] = 0;
        }
    }

    vector<vector<string>> solveNQueens(int n) {
        ans.clear();

        vector<string> board(n, string(n, '.'));
        vector<int> col(n, 0);
        vector<int> diag1(2 * n - 1, 0);
        vector<int> diag2(2 * n - 1, 0);

        solve(0, n, board, col, diag1, diag2);

        return ans;
    }
};
```

### Code Breakdown

- **`ans.clear()`:** Resets member vector before solving so repeated calls remain clean.
- **`diag1(2 * n - 1, 0)` and `diag2(2 * n - 1, 0)`:** An `n x n` board has exactly `2n - 1` diagonals in each direction.
- **`d1 = row - c + n - 1`:** Shifts `row - c` (range `[-(n-1), +(n-1)]`) into valid non-negative indices `[0, 2n - 2]`.
- **`d2 = row + c`:** Naturally maps anti-diagonals into `[0, 2n - 2]`.
- **Symmetry of do/undo:** Every flag and cell set before the recursive call is reset to its exact previous state afterward.

## I. Complexity Analysis

- **Time Complexity:** `O(n!)` upper bound on recursive exploration (with heavy diagonal pruning making it much smaller in practice).
  - Row 0 has at most `n` choices, row 1 at most `n - 1`, etc. Saving each valid solution copies an `n x n` board, adding `O(S * n^2)` where `S` is the number of solutions (e.g., for `n = 9`, `S = 352`).
- **Space Complexity:** `O(n^2)` auxiliary space (note: file header lists `O(n)` counting only `col`, `diag1`, `diag2`, and the recursion stack of depth `n`; counting the working `board` grid `vector<string>(n, string(n, '.'))` makes it `O(n^2)` auxiliary, excluding the output `ans` which holds `S` boards of size `n^2`).

## J. Key Learnings

- **Main DSA concept:** Constraint-satisfaction backtracking with `O(1)` diagonal hashing.
- **Key observation:** Two cells `(r1, c1)` and `(r2, c2)` share a `\` diagonal iff `r1 - c1 == r2 - c2`, and a `/` diagonal iff `r1 + c1 == r2 + c2`.
- **Common mistakes:**
  - Using `row - c` directly as an array index (negative index -> out-of-bounds crash!). Always add `n - 1`.
  - Allocating `diag1` and `diag2` with size `n` instead of `2 * n - 1`.
  - Forgetting to reset one of the 3 tracking arrays during backtracking.
- **When to reuse this pattern:** Board/grid queen/rook/bishop placement puzzles and diagonal-conflict checks.
- **Similar problems:**
  - [N-Queens II](https://leetcode.com/problems/n-queens-ii/) (Hard)
  - [Grid Illumination](https://leetcode.com/problems/grid-illumination/) (Hard)
