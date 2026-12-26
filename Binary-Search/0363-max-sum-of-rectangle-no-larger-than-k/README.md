## A. Problem Overview

- **Problem:** 363. Max Sum of Rectangle No Larger Than K
- **Difficulty:** Hard
- **Topics & Patterns:** Array, Binary Search, Matrix, Prefix Sum, Ordered Set
- **LeetCode URL:** [Max Sum of Rectangle No Larger Than K](https://leetcode.com/problems/max-sum-of-rectangle-no-larger-than-k/)
- **Solution File:** [0363-max-sum-of-rectangle-no-larger-than-k.cpp](./0363-max-sum-of-rectangle-no-larger-than-k.cpp)

## B. Understand the Problem

- **What is given?** An `m x n` integer matrix `matrix` (values may be positive, negative, or zero) and an integer `k`.
- **What do we need to find?** The **maximum possible sum** of any axis-aligned contiguous sub-rectangle whose sum is **less than or equal to `k`**.
- **Key conditions / constraints:**
  - `m == matrix.length`, `n == matrix[i].length`
  - `1 <= m, n <= 100`
  - `-100 <= matrix[i][j] <= 100`
  - `-10^5 <= k <= 10^5`
  - It is guaranteed that at least one valid rectangle with sum `<= k` exists.
  - Follow-up: What if the number of rows is much larger than the number of columns?
- **Expected output:** A single integer — the largest rectangle sum `<= k`.

## C. Examples

Official examples from LeetCode:

Example 1:

```
Input: matrix = [[1,0,1],[0,-2,3]], k = 2
Output: 2
Explanation: Because the sum of the blue rectangle [[0, 1], [-2, 3]] is 2, and 2 is the max number no larger than k (k = 2).
```

*Why:* Sub-rectangle `[[0, 1], [-2, 3]]` sums to `0 + 1 - 2 + 3 = 2`, which equals `k`. (Note: the top row `[1, 0, 1]` also sums to `2`, and the submitted algorithm hits that one first!)

Example 2:

```
Input: matrix = [[2,2,-1]], k = 3
Output: 3
```

*Why:* The entire single row `[2, 2, -1]` has sum `3 <= 3` (whereas `[2, 2]` sums to `4 > 3`).

## D. Brute Force Approach

Try every pair of top-left `(r1, c1)` and bottom-right `(r2, c2)` corners. Compute each rectangle's sum (directly or via a 2D prefix sum table in `O(1)` per query) and track the maximum sum `<= k`.

- **Time Complexity:** `O(m^2 * n^2)` with 2D prefix sums (or `O(m^3 * n^3)` without).
- **Space Complexity:** `O(m * n)` for the 2D prefix sum table.
- **Why optimize?** With `m, n = 100`, `m^2 * n^2 = 10^8` operations — too slow/tight compared to compressing one dimension and solving the 1D subproblem in `O(n log n)`.

## E. Optimized Approach

- **Main observation (2D -> 1D reduction):** Fix a pair of rows `[top..bottom]`. Collapse every column `j` between `top` and `bottom` into a single number `sum[j] = matrix[top][j] + ... + matrix[bottom][j]`. Now every rectangle spanning rows `top..bottom` corresponds to a **1D contiguous subarray** of `sum[]`!
- **Solving the 1D subproblem ("max subarray sum `<= k`"):**
  - Maintain a running prefix sum `curr` and a sorted set `prefix` containing all earlier prefix sums (initialized with `0` to allow subarrays starting at column `0`).
  - A subarray ending at the current column with previous prefix sum `p` has sum `curr - p`. We want:
    - `curr - p <= k`  ⇔  **`p >= curr - k`**
    - Maximize `curr - p`  ⇔  **Minimize `p`**
  - So we query `it = prefix.lower_bound(curr - k)`! The ordered set (`std::set`) performs binary search in `O(log n)` to find the smallest previous prefix sum `>= curr - k`.
  - If `it != prefix.end()`, update `ans = max(ans, curr - *it)`. Then insert `curr` into `prefix`.
- **Handling the follow-up (`m >> n`):** Because the outer loops enumerate `O(min_dim^2)` pairs while the inner loop runs `O(max_dim * log(max_dim))`, we **transpose the matrix if `m > n`** so the smaller dimension always drives the quadratic loop!
- **Early exit:** Since no valid answer can exceed `k`, returning immediately whenever `ans == k` saves work.
- **Possible textbook refinement:** Running 1D Kadane's algorithm before creating the `std::set` lets you skip the `O(n log n)` set work whenever the overall maximum subarray sum is already `<= k`.

## F. Step-by-Step Dry Run

Trace on Example 1: `matrix = [[1, 0, 1], [0, -2, 3]]`, `k = 2`.

- `m = 2`, `n = 3`. Since `m <= n`, no transpose is performed.
- `ans = INT_MIN`.
- Outer loop `top = 0`: `sum = [0, 0, 0]`.
- Inner loop `bottom = 0`: add row 0 -> `sum = [1, 0, 1]`. Initialize `prefix = {0}`, `curr = 0`.

| Column `j` | `x = sum[j]` | `curr` | Target `curr - k` | `lower_bound` (`*it`) | Candidate `curr - *it` | `ans` | `prefix` after insert |
| :---: | :---: | :---: | :---: | :---: | :---: | :---: | :--- |
| 0 | 1 | 1 | -1 | `0` | `1 - 0 = 1` | `1` | `{0, 1}` |
| 1 | 0 | 1 | -1 | `0` | `1 - 0 = 1` | `1` | `{0, 1}` |
| 2 | 1 | 2 | 0 | `0` | `2 - 0 = 2` | **`2`** | `{0, 1, 2}` |

Right after updating `ans = 2`, the check `if (ans == k) return k;` triggers and returns **`2`**! (The subarray `[1, 0, 1]` spans rows `0..0`, cols `0..2`, matching the optimal value `2`.)

## G. Visual Explanation

```mermaid
flowchart TD
    A["Check m > n?"] -- "Yes" --> B["Transpose matrix, swap(m, n)"]
    A -- "No" --> C["ans = INT_MIN"]
    B --> C
    C --> D["For top = 0 .. m - 1: reset sum[n] = 0"]
    D --> E["For bottom = top .. m - 1: sum[j] += matrix[bottom][j]"]
    E --> F["Init ordered set prefix = {0}, curr = 0"]
    F --> G["For each x in sum: curr += x"]
    G --> H["it = prefix.lower_bound(curr - k)"]
    H --> I{"it != prefix.end()?"}
    I -- "Yes" --> J["ans = max(ans, curr - *it)"]
    I -- "No" --> K["prefix.insert(curr)"]
    J --> K
    K --> L{"ans == k?"}
    L -- "Yes" --> M["Return k immediately"]
    L -- "No" --> N["Continue loops, finally return ans"]
```

*Walkthrough:* Transposing guarantees the double loop iterates over the smaller dimension. For every row band `[top..bottom]`, columns collapse into a 1D array `sum`, and prefix sums stored in a `std::set` let `lower_bound(curr - k)` find the best valid subarray ending at each column.

## H. C++ Solution

```cpp
/*
 * Problem: 363. Max Sum of Rectangle No Larger Than K
 * Difficulty: Hard
 * Primary Topic: Binary Search
 * Approach: Row compression with prefix sums and ordered set lower_bound
 * Time Complexity: O(min(m,n)^2 * max(m,n) * log max(m,n))
 * Space Complexity: O(max(m,n))
 * Link: https://leetcode.com/problems/max-sum-of-rectangle-no-larger-than-k/
 */

class Solution {
public:
    int maxSumSubmatrix(vector<vector<int>>& matrix, int k) {
        int m = matrix.size();
        int n = matrix[0].size();

        if (m > n) {
            vector<vector<int>> temp(n, vector<int>(m));

            for (int i = 0; i < m; i++) {
                for (int j = 0; j < n; j++) {
                    temp[j][i] = matrix[i][j];
                }
            }

            matrix = temp;
            swap(m, n);
        }

        int ans = INT_MIN;

        for (int top = 0; top < m; top++) {
            vector<int> sum(n, 0);

            for (int bottom = top; bottom < m; bottom++) {
                for (int j = 0; j < n; j++) {
                    sum[j] += matrix[bottom][j];
                }

                set<int> prefix;
                prefix.insert(0);

                int curr = 0;

                for (int x : sum) {
                    curr += x;

                    auto it = prefix.lower_bound(curr - k);

                    if (it != prefix.end()) {
                        ans = max(ans, curr - *it);
                    }

                    prefix.insert(curr);

                    if (ans == k) return k;
                }
            }
        }

        return ans;
    }
};
```

**Key blocks explained:**
- `if (m > n)` block transposes the matrix so `m <= n` always holds, answering the follow-up by keeping the `O(m^2)` row-pair loop on the smaller dimension.
- `sum[j] += matrix[bottom][j];` incrementally accumulates the vertical column sums in `O(n)` instead of recomputing from `top` each time.
- `prefix.insert(0);` represents an empty prefix before index `0`, allowing subarrays starting at column `0` to be considered.
- `prefix.lower_bound(curr - k)` finds the smallest prior prefix sum `p` such that `curr - p <= k`. Using `prefix.lower_bound(...)` (the member function, **not** `std::lower_bound(prefix.begin(), ...)`) is crucial so it runs in `O(log n)` rather than `O(n)`.
- `if (ans == k) return k;` exits early as soon as the theoretical maximum `k` is hit.

## I. Complexity Analysis

- **Time Complexity:** `O(min(m, n)^2 * max(m, n) * log(max(m, n)))`
  - Let `R = min(m, n)` and `C = max(m, n)` after the optional transpose.
  - There are `O(R^2)` pairs of `(top, bottom)` rows.
  - For each pair, updating `sum` takes `O(C)` and inserting/querying `C` elements in `std::set` takes `O(C log C)`.
  - Total: `O(R^2 * C log C)`. (The optional transpose itself takes only `O(m * n)`.)
- **Space Complexity:**
  - **Working space (row compression & ordered set):** `O(max(m, n))` for `sum` and `prefix`.
  - **Implementation caveat:** When `m > n`, the submitted code builds a temporary transposed copy `temp` of size `O(m * n)` and assigns it back to `matrix` (mutating the caller's matrix). So worst-case peak auxiliary memory is `O(m * n)` when `m > n` (you could avoid this by reading `matrix[col][row]` directly in the inner loop).

## J. Key Learnings

- **Main DSA concept:** 2D-to-1D row compression combined with prefix sums and ordered-set binary search.
- **Key observation:** Finding the largest subarray sum `<= k` reduces to finding the smallest prior prefix sum `>= curr - k`, which `set::lower_bound` answers in `O(log n)`.
- **Common mistakes:**
  - Calling `std::lower_bound(prefix.begin(), prefix.end(), ...)` on a `std::set` — that walks iterators linearly in `O(n)` and causes TLE! Always use `prefix.lower_bound(...)`.
  - Forgetting `prefix.insert(0)`, which misses all rectangles starting at column `0`.
  - Initializing `ans = 0` instead of `INT_MIN` (fails when all rectangle sums `<= k` are negative!).
  - Ignoring the `m > n` case when row count dwarfs column count.
- **When to reuse this pattern:** Subarray/submatrix sum problems with negative numbers and an upper bound `<= k` (where sliding window fails).
- **Similar problems:** Related concepts include Subarray Sum Equals K (LC 560), Count of Range Sum (LC 327), and Max Sum Circular Subarray (LC 918).
