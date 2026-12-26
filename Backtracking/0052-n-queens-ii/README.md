# 52. N-Queens II

## A. Problem Overview

- **Problem #:** 52
- **Title:** N-Queens II
- **Difficulty:** Hard
- **Topics & Patterns:** Backtracking, Algorithm X
- **LeetCode URL:** [https://leetcode.com/problems/n-queens-ii/](https://leetcode.com/problems/n-queens-ii/)
- **C++ Solution File:** [0052-n-queens-ii.cpp](./0052-n-queens-ii.cpp)

## B. Understand the Problem

- **What is given?** An integer `n` representing an `n x n` chessboard.
- **What to find?** The **total count** of distinct ways to place `n` queens on the board so that no two queens attack each other.
- **Conditions:**
  - No two queens may share a row, column, main diagonal (`\`), or anti-diagonal (`/`).
  - Unlike [N-Queens (#51)](../0051-n-queens/README.md), you do **not** need to construct or return the boards themselves.
- **Constraints:**
  - `1 <= n <= 9`
- **Expected output:** An `int` equal to the number of valid solutions.

## C. Examples

### Example 1

```text
Input: n = 4
Output: 2
Explanation: There are two distinct solutions to the 4-queens puzzle as shown.
```

Explanation: The two valid configurations are `[".Q..","...Q","Q...","..Q."]` and `["..Q.","Q...","...Q",".Q.."]`, so the count is `2`.

### Example 2

```text
Input: n = 1
Output: 1
```

Explanation: Placing the single queen on the only square gives `1` valid solution.

## D. Brute Force Approach

Generating every subset of `n` squares from the `n^2` cells (`C(n^2, n)`) and validating attacks takes `O(C(n^2, n) * n^2)`, which is astronomically slow even for `n = 9`.

- **Time Complexity:** `O(C(n^2, n) * n^2)`.
- **Space Complexity:** `O(n^2)`.
- **Why optimization is needed:** Placing one queen per row with `O(1)` column/diagonal arrays cuts the search dramatically and eliminates the need to store a `board` grid entirely.

## E. Optimized Approach

This is the exact streamlined twin of [N-Queens (#51)](../0051-n-queens/README.md):

1. Drop `vector<string> board` completely — we only need to **count** valid placements (`ans++`).
2. Maintain three lightweight integer flag arrays:
   - `col[n]` for columns `c`.
   - `diag1[2 * n - 1]` for main diagonals `d1 = row - c + n - 1`.
   - `diag2[2 * n - 1]` for anti-diagonals `d2 = row + c`.
3. At each `row`, iterate `c` from `0` to `n - 1`:
   - If any of the three flags is set, skip in `O(1)`.
   - Set all three flags to `1`, recurse `solve(row + 1, ...)`, then reset all three flags to `0`.
4. When `row == n`, increment `ans++` and return.

- **Beginner intuition:** Because we only ask "how many boards work?", we never need to draw the chessboard — just remember which columns and diagonals are currently guarded!
- **Textbook alternative:** Replace the three `vector<int>` arrays with **three integer bitmasks** (`cols`, `d1`, `d2`) and iterate over available columns using `avail & -avail`, achieving the same asymptotic bound with ultra-fast bit operations and `O(n)` stack space.

## F. Step-by-Step Dry Run

Tracing **Example 1**: `n = 4` (only valid placements & dead-end summaries shown; `d1 = row - c + 3`, `d2 = row + c`):

| Step | Action | `row` | `c` | `(d1, d2)` | Blocked `col` | `ans` |
| ---: | :--- | :---: | :---: | :---: | :--- | :---: |
| 1 | Place | 0 | 0 | `(3, 0)` | `{0}` | 0 |
| 2 | Place | 1 | 2 | `(2, 3)` | `{0, 2}` | 0 |
| 3 | Dead end at row 2 | 2 | `0..3` | — | Backtrack `(1,2)` | 0 |
| 4 | Place | 1 | 3 | `(1, 4)` | `{0, 3}` | 0 |
| 5 | Place | 2 | 1 | `(4, 3)` | `{0, 1, 3}` | 0 |
| 6 | Dead end at row 3 | 3 | `0..3` | — | Backtrack to row 0 | 0 |
| 7 | Place | 0 | 1 | `(2, 1)` | `{1}` | 0 |
| 8 | Place | 1 | 3 | `(1, 4)` | `{1, 3}` | 0 |
| 9 | Place | 2 | 0 | `(5, 2)` | `{0, 1, 3}` | 0 |
| 10 | Place | 3 | 2 | `(4, 5)` | `{0, 1, 2, 3}` -> `row == 4` | **1** |
| 11 | Backtrack to row 0 | — | — | — | All other branches under `(0,1)` fail | 1 |
| 12 | Place | 0 | 2 | `(1, 2)` | `{2}` | 1 |
| 13 | Place | 1 | 0 | `(4, 1)` | `{0, 2}` | 1 |
| 14 | Place | 2 | 3 | `(2, 5)` | `{0, 2, 3}` | 1 |
| 15 | Place | 3 | 1 | `(5, 4)` | `{0, 1, 2, 3}` -> `row == 4` | **2** |
| 16 | Try `(0, 3)` | 0 | 3 | `(0, 3)` | No valid completion | **2** |

Final output: `2`.

## G. Visual Explanation

```mermaid
flowchart TD
    A["solve(row, n)"] --> B{"row == n?"}
    B -->|"Yes"| C["ans++; return"]
    B -->|"No"| D["For c = 0 to n - 1"]
    D --> E["d1 = row - c + n - 1, d2 = row + c"]
    E --> F{"col[c] || diag1[d1] || diag2[d2]?"}
    F -->|"Yes"| G["continue"]
    F -->|"No"| H["Set col/diag1/diag2 = 1"]
    H --> I["solve(row + 1, n)"]
    I --> J["Reset col/diag1/diag2 = 0"]
    J --> G
```

Because `board` is never stored, the base case simply increments `ans++` and unwinds immediately.

## H. C++ Solution

```cpp
/*
 * Problem: 52. N-Queens II
 * Difficulty: Hard
 * Primary Topic: Backtracking
 * Approach: Row-by-row backtracking counting valid placements with diagonal arrays
 * Time Complexity: O(n!)
 * Space Complexity: O(n)
 * Link: https://leetcode.com/problems/n-queens-ii/
 */

class Solution {
public:
    int ans = 0;

    void solve(int row, int n, vector<int>& col,
               vector<int>& diag1, vector<int>& diag2) {

        if (row == n) {
            ans++;
            return;
        }

        for (int c = 0; c < n; c++) {
            int d1 = row - c + n - 1;
            int d2 = row + c;

            if (col[c] || diag1[d1] || diag2[d2]) {
                continue;
            }

            col[c] = diag1[d1] = diag2[d2] = 1;

            solve(row + 1, n, col, diag1, diag2);

            col[c] = diag1[d1] = diag2[d2] = 0;
        }
    }

    int totalNQueens(int n) {
        ans = 0;

        vector<int> col(n, 0);
        vector<int> diag1(2 * n - 1, 0);
        vector<int> diag2(2 * n - 1, 0);

        solve(0, n, col, diag1, diag2);

        return ans;
    }
};
```

### Code Breakdown

- **`ans = 0` inside `totalNQueens`:** Properly resets the counter on every call.
- **No `board` allocation:** Saves both `O(n^2)` memory and `O(n^2)` string-copying work per solution compared to Problem #51.
- **`col`, `diag1`, `diag2`:** Provide `O(1)` attack checks and cleanly undo after each recursive call.

## I. Complexity Analysis

- **Time Complexity:** `O(n!)` upper bound.
  - Each successive row has at least one fewer available column than the previous row; diagonal pruning cuts the actual visited tree dramatically below `n!`. Unlike N-Queens (#51), there is no `O(S * n^2)` board-copying overhead.
- **Space Complexity:** `O(n)` auxiliary space.
  - `col` (`n`), `diag1` (`2n - 1`), `diag2` (`2n - 1`), and recursion stack depth (`n`) are all linear in `n`.

## J. Key Learnings

- **Main DSA concept:** Pure counting backtracking with `O(1)` state arrays.
- **Key observation:** When a problem only asks for the **count** of valid configurations, omit constructing the full board/path — both code complexity and space drop significantly (`O(n^2)` -> `O(n)`).
- **Common mistakes:**
  - Forgetting to shift `row - c` by `n - 1` (negative array index).
  - Forgetting to reset `ans = 0` before running `solve`.
  - Allocating diagonal arrays of size `n` instead of `2 * n - 1`.
- **When to reuse this pattern:** Counting valid placements/assignments under row, column, and diagonal constraints.
- **Similar problems:**
  - [N-Queens](https://leetcode.com/problems/n-queens/) (Hard)
