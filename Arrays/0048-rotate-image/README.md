# 48. Rotate Image

## A. Problem Overview

| Field | Value |
| :--- | :--- |
| **Problem Number** | 48 |
| **Title** | Rotate Image |
| **Difficulty** | Medium |
| **Topics & Patterns** | Array, Math, Matrix |
| **LeetCode URL** | https://leetcode.com/problems/rotate-image/ |
| **C++ Solution** | [`0048-rotate-image.cpp`](./0048-rotate-image.cpp) |
| **Interactive Visualization** | [Open interactive visualization](./visualization.html) |

## B. Understand the Problem

- **What is given?** An `n x n` square 2D integer matrix `matrix` representing an image.
- **What do we need to find?** Rotate the matrix **90 degrees clockwise**.
- **Conditions:**
  - Must be done **in place** — modify `matrix` directly.
  - Do **not** allocate another 2D matrix.
- **Expected output:** None (`void`); `matrix` itself holds the rotated values.

## C. Examples

**Example 1:**
```text
Input: matrix = [[1,2,3],[4,5,6],[7,8,9]]
Output: [[7,4,1],[8,5,2],[9,6,3]]
```

**Example 2:**
```text
Input: matrix = [[5,1,9,11],[2,4,8,10],[13,3,6,7],[15,14,12,16]]
Output: [[15,13,2,5],[14,3,4,1],[12,6,8,9],[16,7,10,11]]
```

**Constraints:**
- `n == matrix.length == matrix[i].length`
- `1 <= n <= 20`
- `-1000 <= matrix[i][j] <= 1000`

## D. Brute Force Approach

Create a second `n x n` matrix `rotated` and map each cell `(i, j)` directly to its destination after a 90° clockwise turn:

- `rotated[j][n - 1 - i] = matrix[i][j]`
- Copy `rotated` back into `matrix`.

- **Time Complexity:** `O(n^2)` — touches every cell once.
- **Space Complexity:** `O(n^2)` — stores the extra matrix.
- **Why optimization is needed:** The problem explicitly forbids allocating another 2D matrix, so we need an `O(1)` auxiliary space in-place transformation.

## E. Optimized Approach

- **Main observation:** Look at the coordinate mapping for a 90° clockwise rotation:
  `(i, j)  -->  (j, n - 1 - i)`
  We can decompose that exact mapping into **two super simple in-place steps**:
  1. **Transpose** across the main diagonal: `(i, j) --> (j, i)` (rows become columns).
  2. **Reverse each row**: `(j, i) --> (j, n - 1 - i)`.
- **Why `j` starts at `i + 1` during transpose:** Every off-diagonal pair `(i, j)` and `(j, i)` must be swapped **exactly once**. If `j` started at `0`, we would swap every pair twice and end up right back where we started! Diagonal elements `(i, i)` don't move, so skipping them (`j = i + 1`) saves work too.
- **Beginner intuition:** Imagine flipping a physical transparent sheet diagonally across its top-left-to-bottom-right corner, then flipping it left-to-right. That combination always equals a 90° clockwise turn!
- *(Alternative in-place approach: rotating 4 cells at a time in concentric rings also runs in `O(n^2)` time and `O(1)` space, though transpose + reverse is far easier to write without off-by-one bugs.)*

## F. Step-by-Step Dry Run

Tracing **Example 1**: `matrix = [[1, 2, 3], [4, 5, 6], [7, 8, 9]]` (`n = 3`):

### Phase 1: Transpose (`j = i + 1 .. n - 1`)
| Step | Pair `(i, j)` | Swapped Values | Matrix After |
| :---: | :---: | :---: | :--- |
| 1 | `(0, 1)` | `2 <-> 4` | `[[1,4,3],[2,5,6],[7,8,9]]` |
| 2 | `(0, 2)` | `3 <-> 7` | `[[1,4,7],[2,5,6],[3,8,9]]` |
| 3 | `(1, 2)` | `6 <-> 8` | `[[1,4,7],[2,5,8],[3,6,9]]` |

### Phase 2: Reverse Each Row
| Step | Row `i` | Before | After | Matrix After |
| :---: | :---: | :--- | :--- | :--- |
| 4 | 0 | `[1, 4, 7]` | `[7, 4, 1]` | `[[7,4,1],[2,5,8],[3,6,9]]` |
| 5 | 1 | `[2, 5, 8]` | `[8, 5, 2]` | `[[7,4,1],[8,5,2],[3,6,9]]` |
| 6 | 2 | `[3, 6, 9]` | `[9, 6, 3]` | `[[7,4,1],[8,5,2],[9,6,3]]` |

Final matrix matches the expected output `[[7,4,1],[8,5,2],[9,6,3]]`.

## G. Visual Explanation

```mermaid
flowchart LR
    A["Original (i, j)"] --> B["Transpose: swap (i, j) with (j, i) for j > i"]
    B --> C["Transposed (j, i)"]
    C --> D["Reverse every row"]
    D --> E["Rotated 90 deg CW (j, n - 1 - i)"]
```

Splitting the rotation into transpose plus horizontal mirror reduces a tricky 4-way cycle into two clean, independent in-place passes.

[Open interactive visualization](./visualization.html) to animate each diagonal swap and row reversal on Examples 1 and 2.

## H. C++ Solution

```cpp
/*
 * Problem: 48. Rotate Image
 * Difficulty: Medium
 * Primary Topic: Arrays
 * Approach: Transpose matrix in place and reverse each row
 * Time Complexity: O(n^2)
 * Space Complexity: O(1)
 * Link: https://leetcode.com/problems/rotate-image/
 */

class Solution {
public:
    void rotate(vector<vector<int>>& matrix) {
        int n = matrix.size();

        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j < n; j++) {
                swap(matrix[i][j], matrix[j][i]);
            }
        }

        for (int i = 0; i < n; i++) {
            reverse(matrix[i].begin(), matrix[i].end());
        }
    }
};
```

**Line-by-line walkthrough:**
- `int n = matrix.size();` gets the matrix dimension (guaranteed square: `n x n`).
- The nested loop transposes strictly across the upper triangle (`j = i + 1`), swapping `matrix[i][j]` and `matrix[j][i]` exactly once per pair.
- The second loop calls `std::reverse` on each row vector in place, finishing the 90° clockwise rotation.

## I. Complexity Analysis

- **Time Complexity:** `O(n^2)`
  - Transpose performs `n(n - 1) / 2` swaps.
  - Reversing `n` rows of length `n` performs `n * floor(n / 2)` swaps.
  - Total work is linear in the number of matrix cells (`n^2`).
- **Space Complexity:** `O(1)`
  - All swaps happen directly inside `matrix` using only integer loop counters.

## J. Key Learnings

- **Main DSA concept:** **Matrix transformation decomposition** (90° clockwise = Transpose + Reverse rows).
- **Key observation:** For quick reference on other angles:
  - **90° clockwise:** Transpose, then reverse each row.
  - **90° counter-clockwise:** Reverse each row, then transpose (or transpose, then reverse each column).
  - **180°:** Reverse each row and reverse the order of rows.
- **Common mistakes:**
  - Starting `j` at `0` in the transpose loop, which swaps every pair twice and leaves the matrix unchanged.
  - Forgetting that transpose in place only works cleanly on **square** (`n x n`) matrices.
- **When to reuse this pattern:** Image/grid orientation problems, checking rotational equivalence, or transforming matrix coordinates in `O(1)` extra space.
- **Similar problems:**
  - [Determine Whether Matrix Can Be Obtained By Rotation](https://leetcode.com/problems/determine-whether-matrix-can-be-obtained-by-rotation/) (Easy)
