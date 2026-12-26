## A. Problem Overview

- **Problem:** 378. Kth Smallest Element in a Sorted Matrix
- **Difficulty:** Medium
- **Topics & Patterns:** Array, Binary Search (Binary Search on Answer), Matrix, Sorting, Heap (Priority Queue)
- **LeetCode URL:** [Kth Smallest Element in a Sorted Matrix](https://leetcode.com/problems/kth-smallest-element-in-a-sorted-matrix/)
- **Solution File:** [0378-kth-smallest-element-in-a-sorted-matrix.cpp](./0378-kth-smallest-element-in-a-sorted-matrix.cpp)

## B. Understand the Problem

- **What is given?** An `n x n` matrix where **every row** and **every column** is sorted in non-decreasing order, plus an integer `k`.
- **What do we need to find?** The `k`-th smallest element in the matrix (1-indexed, counting duplicates — **not** the `k`-th distinct element).
- **Key conditions / constraints:**
  - `n == matrix.length == matrix[i].length`, `1 <= n <= 300`
  - `-10^9 <= matrix[i][j] <= 10^9`
  - `1 <= k <= n^2`
  - Memory complexity must be better than `O(n^2)` (follow-up asks for `O(1)` memory!).
- **Expected output:** A single integer — the `k`-th smallest value in sorted order.

## C. Examples

Official examples from LeetCode:

Example 1:

```
Input: matrix = [[1,5,9],[10,11,13],[12,13,15]], k = 8
Output: 13
Explanation: The elements in the matrix are [1,5,9,10,11,12,13,13,15], and the 8th smallest number is 13
```

*Why:* Counting duplicates, `13` appears at positions 7 and 8 in the sorted sequence.

Example 2:

```
Input: matrix = [[-5]], k = 1
Output: -5
```

*Why:* The matrix has only one element, `-5`.

## D. Brute Force Approach

Flatten all `n^2` matrix elements into a 1D vector, sort the vector, and return `flat[k - 1]`.

- **Time Complexity:** `O(n^2 log(n^2)) = O(n^2 log n)`.
- **Space Complexity:** `O(n^2)`.
- **Why optimize?** Violates the problem's requirement to use **better than `O(n^2)` memory**, and ignores the row/column sorted structure.

## E. Optimized Approach

- **Main observation:** Instead of searching over *indices*, **binary search over the value range** `[matrix[0][0], matrix[n - 1][n - 1]]`!
  - Let `count(x)` be the number of matrix entries `<= x`.
  - Clearly `count(x)` is **non-decreasing** in `x`.
  - The `k`-th smallest element is the **smallest integer `x` such that `count(x) >= k`**.
- **How to compute `count(mid)` in this solution:** Since each row is already sorted, `upper_bound(matrix[i].begin(), matrix[i].end(), mid) - matrix[i].begin()` returns the exact number of elements `<= mid` in row `i` in `O(log n)` time. Sum over all `n` rows in `O(n log n)`.
- **Why `low` is guaranteed to actually exist in the matrix:** Suppose `low` were some value *not* in the matrix. Then `count(low - 1) == count(low) >= k`, contradicting the fact that `low` is the **smallest** value with `count >= k`! Thus `count` can only first reach `>= k` at an actual matrix element.
- **Note on even faster alternatives:**
  - The counting step can be improved from `O(n log n)` to `O(n)` using a **staircase walk** starting at the bottom-left (or top-right) corner — leveraging the sorted columns too — giving `O(n log(max - min))` total time and `O(1)` space.
  - A Min-Heap of size `min(n, k)` solves it in `O(k log n)` time and `O(n)` space.
  - Note that the submitted solution achieves **`O(1)` extra space**, satisfying the memory follow-up!

## F. Step-by-Step Dry Run

Trace on Example 1: `matrix = [[1,5,9], [10,11,13], [12,13,15]]`, `k = 8`.
Initial range: `low = matrix[0][0] = 1`, `high = matrix[2][2] = 15`.

| Step | `low` | `high` | `mid` | Row Counts `<= mid` | Total `count` | `count < 8`? | Action |
| :--- | :---: | :---: | :---: | :---: | :---: | :---: | :--- |
| 1 | 1 | 15 | 8 | `[2, 0, 0]` | 2 | Yes (`2 < 8`) | `low = 9` |
| 2 | 9 | 15 | 12 | `[3, 2, 1]` | 6 | Yes (`6 < 8`) | `low = 13` |
| 3 | 13 | 15 | 14 | `[3, 3, 2]` | 8 | No (`8 >= 8`) | `high = 14` |
| 4 | 13 | 14 | 13 | `[3, 3, 2]` | 8 | No (`8 >= 8`) | `high = 13` |
| End | 13 | 13 | — | — | — | `low == high` | Return `13` |

Notice how in Step 3, `14` is *not* even in the matrix yet `count(14) = 8 >= 8`. By keeping `high = mid` and continuing, binary search naturally narrows down to `13`, the smallest value with `count >= 8`, which *is* in the matrix!

## G. Visual Explanation

```mermaid
flowchart TD
    A["Start: low = matrix[0][0], high = matrix[n-1][n-1]"] --> B{"low < high?"}
    B -- "No" --> G["Return low"]
    B -- "Yes" --> C["mid = low + (high - low) / 2"]
    C --> D["count = sum of upper_bound(row, mid) across rows"]
    D --> E{"count < k?"}
    E -- "Yes" --> F["low = mid + 1"]
    E -- "No" --> H["high = mid"]
    F --> B
    H --> B
```

*Walkthrough:* Binary search guesses a candidate value `mid` between the global minimum and maximum. Counting elements `<= mid` per row tells us whether `mid` is strictly too small (`count < k`) or large enough (`count >= k`), squeezing `[low, high]` to the exact `k`-th smallest value.

## H. C++ Solution

```cpp
/*
 * Problem: 378. Kth Smallest Element in a Sorted Matrix
 * Difficulty: Medium
 * Primary Topic: Binary Search
 * Approach: Binary search on value range counting elements <= mid via upper_bound
 * Time Complexity: O(n log n * log(max - min))
 * Space Complexity: O(1)
 * Link: https://leetcode.com/problems/kth-smallest-element-in-a-sorted-matrix/
 */

class Solution {
public:
    int kthSmallest(vector<vector<int>>& matrix, int k) {
        int n = matrix.size();
        int low = matrix[0][0];
        int high = matrix[n - 1][n - 1];

        while (low < high) {
            int mid = low + (high - low) / 2;
            int count = 0;

            for (int i = 0; i < n; i++) {
                count += upper_bound(matrix[i].begin(), matrix[i].end(), mid) - matrix[i].begin();
            }

            if (count < k)
                low = mid + 1;
            else
                high = mid;
        }

        return low;
    }
};
```

**Key blocks explained:**
- `low = matrix[0][0]` and `high = matrix[n - 1][n - 1]` are guaranteed global min and max because rows and columns are sorted.
- `int mid = low + (high - low) / 2;` avoids overflow under the problem constraints (`high - low <= 2 * 10^9 < INT_MAX`). *(Caveat: if values spanned the full 32-bit `INT_MIN..INT_MAX`, `high - low` would overflow `int`, requiring `long long`.)*
- `upper_bound(...) - matrix[i].begin()` counts elements `<= mid` (NOT `lower_bound`, which would count `< mid`).
- Using `high = mid` when `count >= k` handles duplicates cleanly because multiple elements may equal `mid`.

## I. Complexity Analysis

- **Time Complexity:** `O(n log n * log(max - min))`
  - Let `D = matrix[n - 1][n - 1] - matrix[0][0]` (at most `2 * 10^9`, so `log2(D) <= 31`).
  - Each binary search iteration loops over `n` rows and runs `upper_bound` in `O(log n)` per row -> `O(n log n)`.
  - Total: `O(n log n * log D)`. (An `O(n)` staircase count would lower this to `O(n log D)`.)
- **Space Complexity:** `O(1)` — Only constant extra variables are used (meets the `O(1)` memory follow-up!).

## J. Key Learnings

- **Main DSA concept:** Binary search on the **answer space (value range)** rather than array indices.
- **Key observation:** The predicate `count(x) >= k` is monotonic, and its smallest true integer `x` is guaranteed to exist inside the matrix even with duplicates.
- **Common mistakes:**
  - Returning immediately when `count == k` — `mid` might not exist in the matrix, or duplicates might make `count` jump from `k - 1` straight to `k + 1`!
  - Using `lower_bound` instead of `upper_bound` when counting `<= mid`.
  - Using `(low + high) / 2` with negative numbers — in C++, integer division truncates **toward zero** (so `(-1 + -2) / 2 = -1`, rounding *up* instead of *down*, which can cause an **infinite loop** with `high = mid`!). `low + (high - low) / 2` avoids that bug because `high - low >= 0`.
- **When to reuse this pattern:** "Find the `k`-th smallest element" problems over implicitly sorted structures (multiplication tables, pair sums, sorted matrices).
- **Similar problems:**
  - [Find K Pairs with Smallest Sums](https://leetcode.com/problems/find-k-pairs-with-smallest-sums/) (Medium)
  - [Kth Smallest Number in Multiplication Table](https://leetcode.com/problems/kth-smallest-number-in-multiplication-table/) (Hard)
  - [Find K-th Smallest Pair Distance](https://leetcode.com/problems/find-k-th-smallest-pair-distance/) (Hard)
  - [K-th Smallest Prime Fraction](https://leetcode.com/problems/k-th-smallest-prime-fraction/) (Medium)
