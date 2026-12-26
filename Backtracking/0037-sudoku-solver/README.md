# 37. Sudoku Solver

## A. Problem Overview

- **Problem #:** 37
- **Title:** Sudoku Solver
- **Difficulty:** Hard
- **Topics & Patterns:** Array, Hash Table, Backtracking, Matrix, Algorithm X, Dancing Links
- **LeetCode URL:** [https://leetcode.com/problems/sudoku-solver/](https://leetcode.com/problems/sudoku-solver/)
- **C++ Solution File:** [0037-sudoku-solver.cpp](./0037-sudoku-solver.cpp)
- **Interactive Visualization:** [Open interactive visualization](./visualization.html)

## B. Understand the Problem

- **What is given?** A partially filled `9 x 9` grid (`board`) of characters containing digits `'1'`–`'9'` and `'.'` for empty cells.
- **What to find?** Fill every `'.'` cell in-place so the entire grid becomes a valid Sudoku solution.
- **Conditions (Sudoku rules):**
  - Each digit `'1'`–`'9'` appears **exactly once** in every row.
  - Each digit `'1'`–`'9'` appears **exactly once** in every column.
  - Each digit `'1'`–`'9'` appears **exactly once** in every `3 x 3` sub-box.
- **Constraints:**
  - `board.length == 9`
  - `board[i].length == 9`
  - `board[i][j]` is a digit or `'.'`.
  - It is guaranteed that the input board has only one solution.
- **Expected output:** Modify `board` directly in-place (`void` return type).

## C. Examples

### Example 1

```text
Input: board = [["5","3",".",".","7",".",".",".","."],["6",".",".","1","9","5",".",".","."],[".","9","8",".",".",".",".","6","."],["8",".",".",".","6",".",".",".","3"],["4",".",".","8",".","3",".",".","1"],["7",".",".",".","2",".",".",".","6"],[".","6",".",".",".",".","2","8","."],[".",".",".","4","1","9",".",".","5"],[".",".",".",".","8",".",".","7","9"]]
Output: [["5","3","4","6","7","8","9","1","2"],["6","7","2","1","9","5","3","4","8"],["1","9","8","3","4","2","5","6","7"],["8","5","9","7","6","1","4","2","3"],["4","2","6","8","5","3","7","9","1"],["7","1","3","9","2","4","8","5","6"],["9","6","1","5","3","7","2","8","4"],["2","8","7","4","1","9","6","3","5"],["3","4","5","2","8","6","1","7","9"]]
Explanation: The input board is shown above and the only valid solution is shown below:
```

Every row, column, and `3 x 3` sub-box in the output contains digits `1` through `9` exactly once, while keeping all originally given clues unchanged.

## D. Brute Force Approach

A pure brute-force approach would generate **all** ways to fill the `k` empty cells with digits `'1'`–`'9'` (giving `9^k` complete boards, e.g., `9^51` for Example 1) and validate the full board only at the end.

- **Time Complexity:** `O(9^k * 81)` — completely infeasible even for a single puzzle.
- **Space Complexity:** `O(k)` for the recursion stack.
- **Why optimization is needed:** Checking validity only after filling all 51 cells wastes astronomical work on partial boards that already broke a rule at cell 1.

## E. Optimized Approach

Instead of waiting until the board is full, use **Backtracking with early constraint checking**:

1. **Scan for the next empty cell** `board[i][j] == '.'`.
2. **Try candidates `'1'` through `'9'`** in order.
3. **Prune immediately with `isValid(board, i, j, ch)`**: only place `ch` if it does not already appear in row `i`, column `j`, or the containing `3 x 3` box.
4. **Single-loop `3 x 3` box indexing trick:** As `i` runs from `0` to `8`:
   - `r = 3 * (row / 3) + i / 3`
   - `c = 3 * (col / 3) + i % 3`
   This visits all 9 cells of the box containing `(row, col)` in the exact same loop that checks row and column.
5. **Recurse:** If `solve(board)` returns `true`, propagate `true` all the way up immediately so the valid solution stays intact.
6. **Backtrack:** If no digit leads to a solution from the current state, reset `board[i][j] = '.'` and return `false`.
7. **Base case:** If the double loop finishes without finding any `'.'`, the entire board is filled validly — return `true`.

- **Beginner intuition:** Think of solving Sudoku with a pencil and eraser. At the first blank square, write the smallest legal digit and keep going. The moment a later square has zero legal digits, erase your previous guess and try the next digit.
- **Note on stronger textbook alternatives:** The submitted solution re-scans from `(0, 0)` on each call and checks validity in `O(9)`. Production/competitive solvers typically maintain three `9`-bit masks (`rows[9]`, `cols[9]`, `boxes[9]`) for `O(1)` checks, collect empty cell coordinates once, or apply the **MRV (Minimum Remaining Values)** heuristic (picking the empty cell with the fewest legal candidates first) or **Dancing Links (Algorithm X)**. Those drastically cut constant factors while solving the exact same puzzle.

## F. Step-by-Step Dry Run

Tracing the opening steps of `solve(board)` on **Example 1** (row 0 starts as `5 3 . . 7 . . . .`; total empty cells = 51):

| Step | Cell `(i, j)` | Candidate `ch` | `isValid`? | Action | Row 0 Snapshot |
| ---: | :---: | :---: | :---: | :--- | :--- |
| 1 | `(0, 2)` | `'1'` | Yes | Place `'1'` | `5 3 1 . 7 . . . .` |
| 2 | `(0, 3)` | `'2'` | Yes | Place `'2'` (`'1'` in row) | `5 3 1 2 7 . . . .` |
| 3 | `(0, 5)` | `'4'` | Yes | Place `'4'` (`'1','2','3'` blocked) | `5 3 1 2 7 4 . . .` |
| 4 | `(0, 6)` | `'8'` | Yes | Place `'8'` (`'4','5','6','7'` blocked) | `5 3 1 2 7 4 8 . .` |
| 5 | `(0, 7)` | `'9'` | Yes | Place `'9'` | `5 3 1 2 7 4 8 9 .` |
| 6 | `(0, 8)` | `'1'..'9'` | None | Dead end (`'6'` in col 8 & box 2)! Return `false` | `5 3 1 2 7 4 8 9 .` |
| 7 | `(0, 7)` | `'9'` | — | Backtrack: reset to `'.'` | `5 3 1 2 7 4 8 . .` |
| 8 | `(0, 6)` | `'8'` | — | Backtrack: reset to `'.'` | `5 3 1 2 7 4 . . .` |
| 9 | `(0, 6)` | `'9'` | Yes | Place `'9'` | `5 3 1 2 7 4 9 . .` |
| 10 | `(0, 7)` | `'1'..'9'` | None | Dead end (`'6'` in box 2, `'8'` in col 7)! | `5 3 1 2 7 4 9 . .` |
| 11 | `(0, 6)` | `'9'` | — | Backtrack: reset to `'.'` | `5 3 1 2 7 4 . . .` |
| 12 | `(0, 5)` | `'4'` | — | Backtrack: reset to `'.'` | `5 3 1 2 7 . . . .` |
| 13 | `(0, 5)` | `'6'` | Yes | Place `'6'` (`'5'` in box 1) | `5 3 1 2 7 6 . . .` |
| 14 | `(0, 6)` | `'4'` | Yes | Place `'4'` | `5 3 1 2 7 6 4 . .` |
| 15 | `(0, 7)` | `'9'` | Yes | Place `'9'` | `5 3 1 2 7 6 4 9 .` |
| 16 | `(0, 8)` | `'8'` | Yes | Place `'8'`, recurse to row 1 | `5 3 1 2 7 6 4 9 8` |

On the full Example 1 puzzle, the submitted algorithm performs **4,208 placements** and **4,157 backtracks** (net **51** filled cells) before arriving at the unique solved board, starting with row 0 = `5 3 4 6 7 8 9 1 2`.

## G. Visual Explanation

```mermaid
flowchart TD
    A["Call solve(board)"] --> B["Scan row 0..8, col 0..8 for '.'"]
    B --> C{"Found empty cell (i, j)?"}
    C -->|"No"| D["Return true (Puzzle Solved)"]
    C -->|"Yes"| E["Try ch = '1' to '9'"]
    E --> F{"isValid(board, i, j, ch)?"}
    F -->|"No"| G["Next digit ch"]
    F -->|"Yes"| H["Set board[i][j] = ch"]
    H --> I{"Recurse solve(board)"}
    I -->|"true"| D
    I -->|"false"| J["Undo: board[i][j] = '.'"]
    J --> G
    G --> K{"Any digits left?"}
    K -->|"Yes"| F
    K -->|"No"| L["Return false (Backtrack)"]
```

Each call finds the first empty cell, tries legal digits `'1'`–`'9'` passing row/column/box validation, recurses deeper, and cleanly erases the cell whenever a branch hits a dead end.

[Open interactive visualization](./visualization.html)

## H. C++ Solution

```cpp
/*
 * Problem: 37. Sudoku Solver
 * Difficulty: Hard
 * Primary Topic: Backtracking
 * Approach: Recursive cell-by-cell search with row/col/box validation
 * Time Complexity: O(9^k)
 * Space Complexity: O(k)
 * Link: https://leetcode.com/problems/sudoku-solver/
 */

class Solution {
public:
    bool isValid(vector<vector<char>>& board, int row, int col, char ch) {
        for (int i = 0; i < 9; i++) {
            if (board[row][i] == ch) return false;
            if (board[i][col] == ch) return false;

            int r = 3 * (row / 3) + i / 3;
            int c = 3 * (col / 3) + i % 3;

            if (board[r][c] == ch) return false;
        }

        return true;
    }

    bool solve(vector<vector<char>>& board) {
        for (int i = 0; i < 9; i++) {
            for (int j = 0; j < 9; j++) {
                if (board[i][j] == '.') {
                    for (char ch = '1'; ch <= '9'; ch++) {
                        if (isValid(board, i, j, ch)) {
                            board[i][j] = ch;

                            if (solve(board)) return true;

                            board[i][j] = '.';
                        }
                    }

                    return false;
                }
            }
        }

        return true;
    }

    void solveSudoku(vector<vector<char>>& board) {
        solve(board);
    }
};
```

### Code Breakdown

- **`isValid(board, row, col, ch)`:** Checks all 3 Sudoku constraints in one 9-iteration loop. `3 * (row / 3)` snaps to the top row of the sub-box and `i / 3` steps `0, 1, 2`; `3 * (col / 3) + i % 3` steps across its 3 columns.
- **`solve(board)`:** Finds the first `'.'`, attempts each valid digit `'1'`–`'9'`, recurses, and reverts `board[i][j] = '.'` on failure. If no digit works, returns `false` immediately so the caller backtracks.
- **Returning `true` early:** Once all cells are filled, `return true` unwinds the entire stack without undoing the solved board.
- **`solveSudoku(board)`:** Calls `solve(board)` in-place; ignoring the return value is safe because the problem guarantees a unique valid solution.

## I. Complexity Analysis

- **Time Complexity:** `O(9^k)`, where `k` is the number of empty cells (`k <= 81`).
  - In the worst case, each empty cell branches up to 9 ways. Since the board size is fixed at `9 x 9`, scanning up to 81 cells and checking `isValid` in 9 steps adds a constant factor (`O(1)` asymptotically, ~81–90 ops per node in practice). Note that because the board is always `9 x 9`, the theoretical upper bound is a constant too, though `O(9^k)` accurately captures growth in the number of blanks.
- **Space Complexity:** `O(k)`.
  - Only the recursion call stack uses extra memory, reaching depth `k` (at most 81 frames). The board itself is modified in-place.

## J. Key Learnings

- **Main DSA concept:** Constraint-satisfaction backtracking (DFS with immediate pruning and state undo).
- **Key observation:** Mapping index `i` (`0..8`) to a `3 x 3` sub-box via `r = 3 * (row / 3) + i / 3`, `c = 3 * (col / 3) + i % 3` eliminates nested loops inside `isValid`.
- **Common mistakes:**
  - Forgetting to reset `board[i][j] = '.'` when the recursive call returns `false`.
  - Returning `false` outside the empty-cell `if` instead of after exhausting `'1'`–`'9'` for that cell.
  - Continuing to loop over remaining cells after hitting a dead end on an earlier cell.
- **When to reuse this pattern:** Any grid/puzzle search where every decision must obey local row/column/region rules (N-Queens, Word Search, crosswords, Kakuro).
- **Similar problems:**
  - [Valid Sudoku](https://leetcode.com/problems/valid-sudoku/) (Medium)
  - [Unique Paths III](https://leetcode.com/problems/unique-paths-iii/) (Hard)
