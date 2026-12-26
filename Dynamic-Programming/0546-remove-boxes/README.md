# 546. Remove Boxes

## A. Problem Overview

| Field | Details |
| :--- | :--- |
| **Problem #** | 546 |
| **Title** | Remove Boxes |
| **Difficulty** | Hard |
| **Topics & Patterns** | Array, Dynamic Programming, Memoization, 3D Interval DP |
| **LeetCode URL** | [Remove Boxes](https://leetcode.com/problems/remove-boxes/) |
| **C++ Solution** | [0546-remove-boxes.cpp](./0546-remove-boxes.cpp) |

---

## B. Understand the Problem

- **What is given?** An array `boxes` where each positive integer represents a box color (`1 <= boxes.length <= 100`).
- **What to find?** The **maximum total points** you can earn by removing all boxes.
- **Conditions:**
  - In each move, choose a **contiguous** group of `k` boxes (`k >= 1`) that all have the **same color**.
  - Remove that group and earn `k * k` points.
  - Remaining boxes collapse together, so previously separated boxes of the same color can become adjacent and form larger groups later!
- **Expected output:** A single integer giving the maximum achievable score.

---

## C. Examples

### Example 1
```text
Input: boxes = [1,3,2,2,2,3,4,3,1]
Output: 23
Explanation:
[1, 3, 2, 2, 2, 3, 4, 3, 1]
----> [1, 3, 3, 4, 3, 1] (3*3=9 points)
----> [1, 3, 3, 3, 1] (1*1=1 points)
----> [1, 1] (3*3=9 points)
----> [] (2*2=4 points)
```
Total = `9 + 1 + 9 + 4 = 23`.

### Example 2
```text
Input: boxes = [1,1,1]
Output: 9
```
Removing all three `1`s together yields `3 * 3 = 9`.

### Example 3
```text
Input: boxes = [1]
Output: 1
```

### Constraints
- `1 <= boxes.length <= 100`
- `1 <= boxes[i] <= 100`

---

## D. Brute Force Approach

1. At each step, identify every contiguous run of identical colors in the current array.
2. Recursively remove each run, add `runLen * runLen` points, and recurse on the shortened array.
3. Return the maximum score across all removal orders.

- **Time Complexity:** Exponential (super-exponential in the number of color runs, roughly $O(n!)$).
- **Space Complexity:** $O(n^2)$ for copied arrays along the recursion stack.
- **Why optimization is needed:** Removing middle boxes joins outer boxes together, so a naive 2D interval DP `dp[l][r]` fails—it forgets whether extra boxes of color `boxes[l]` are already "attached" to the left waiting to merge!

---

## E. Optimized Approach

- **Main Observation (Why a 3rd Dimension `k` Is Needed):**
  Because `k * k` is strictly convex, merging two separated runs of the same color later is better than removing them separately (e.g., `(2 + 2)^2 = 16 > 2^2 + 2^2 = 8`).
  So define the state **`dp[l][r][k]`** as:
  > The maximum points obtainable from `boxes[l..r]` assuming there are **`k` extra boxes of color `boxes[l]`** immediately to the left of index `l` (ready to be merged with `boxes[l]`).
- **Two Decisions for `boxes[l]` (plus its `k` attached friends):**
  1. **Cash out now:** Remove `boxes[l]` together with its `k` attached boxes immediately for `(k + 1)^2` points, then solve the rest independently with `0` attached boxes:
     `solve(l + 1, r, 0) + (k + 1) * (k + 1)`
  2. **Save and merge later:** For every index `i` in `[l + 1, r]` where `boxes[i] == boxes[l]`, remove the strictly inner segment `boxes[l + 1..i - 1]` first (with `k = 0`) so that `boxes[l]` (and its `k` friends) slam directly into `boxes[i]`. Now `boxes[i]` has `k + 1` attached boxes of the same color:
     `solve(l + 1, i - 1, 0) + solve(i, r, k + 1)`
- **Data Structures:** A fixed-size 3D memo table `int dp[100][100][101]` initialized with `-1`.
- **Optional Textbook Pruning:** Many solutions first collapse consecutive identical boxes on the left (`while (l < r && boxes[l] == boxes[l + 1]) { l++; k++; }`) to cut down branches on inputs with long runs, though this submitted solution stays super concise and passes well within limits.

---

## F. Step-by-Step Dry Run

Trace the optimal decision path on **Example 1**: `boxes = [1, 3, 2, 2, 2, 3, 4, 3, 1]` (indices `0..8`).

First, note a key leaf helper for `[2, 2, 2]` (`l = 2, r = 4, k = 0`):
- `solve(2, 4, 0)` matches `i = 3` (`boxes[3] == 2`): `solve(3, 2, 0) + solve(3, 4, 1) = 0 + solve(3, 4, 1)`
- `solve(3, 4, 1)` matches `i = 4` (`boxes[4] == 2`): `solve(4, 3, 0) + solve(4, 4, 2) = 0 + (2 + 1)^2 = 9`

Now trace the winning calls from `solve(0, 8, 0)`:

| Call `(l, r, k)` | Subarray + extra left `k` | Winning Choice | Subcalls & Score Breakdown | Result |
| :---: | :--- | :--- | :--- | :---: |
| `(6, 6, 0)` | `[4]`, `k = 0` | Cash out now | `0 + (0 + 1)^2 = 1` | `1` |
| `(7, 7, 2)` | `[3]`, `k = 2` (two `3`s attached) | Cash out now | `0 + (2 + 1)^2 = 9` | `9` |
| `(5, 7, 1)` | `[3, 4, 3]`, `k = 1` | Merge `i = 7` (`3 == 3`) | `solve(6, 6, 0) + solve(7, 7, 2) = 1 + 9` | `10` |
| `(2, 4, 0)` | `[2, 2, 2]`, `k = 0` | Merge `2`s | `(2 + 1)^2 = 9` | `9` |
| `(1, 7, 0)` | `[3, 2, 2, 2, 3, 4, 3]`, `k = 0` | Merge `i = 5` (`3 == 3`) | `solve(2, 4, 0) + solve(5, 7, 1) = 9 + 10` | `19` |
| `(8, 8, 1)` | `[1]`, `k = 1` (one `1` attached) | Cash out now | `0 + (1 + 1)^2 = 4` | `4` |
| `(0, 8, 0)` | `[1, 3, 2, 2, 2, 3, 4, 3, 1]`, `k = 0` | Merge `i = 8` (`1 == 1`) | `solve(1, 7, 0) + solve(8, 8, 1) = 19 + 4` | **`23`** |

Every single score matches the official explanation: `9 + 1 + 9 + 4 = 23`!

---

## G. Visual Explanation

```mermaid
flowchart TD
    A["solve(l, r, k)"] --> B{"l > r?"}
    B -->|Yes| C["Return 0"]
    B -->|No| D{"dp[l][r][k] != -1?"}
    D -->|Yes| E["Return cached dp[l][r][k]"]
    D -->|No| F["Option 1: remove boxes[l] + k now"]
    F --> G["ans = solve(l+1, r, 0) + (k+1)*(k+1)"]
    G --> H["Loop i from l+1 to r"]
    H --> I{"boxes[i] == boxes[l]?"}
    I -->|Yes| J["Option 2: clear (l+1..i-1), merge into i"]
    J --> K["cand = solve(l+1, i-1, 0) + solve(i, r, k+1)"]
    K --> L["ans = max(ans, cand)"]
    L --> H
    I -->|No| H
    H -->|"loop done"| M["Save and return dp[l][r][k] = ans"]
```

**Walkthrough:** Attaching `k` matching boxes to `boxes[l]` lets the interval DP carry forward future merge potential. Either we score `(k + 1)^2` right away, or we clear a middle gap `(l + 1..i - 1)` so our `k + 1` boxes fuse onto `boxes[i]`.

---

## H. C++ Solution

```cpp
/*
 * Problem: 546. Remove Boxes
 * Difficulty: Hard
 * Primary Topic: Dynamic Programming
 * Approach: 3D interval DP memoizing (l, r, consecutive_count)
 * Time Complexity: O(n^4)
 * Space Complexity: O(n^3)
 * Link: https://leetcode.com/problems/remove-boxes/
 */

class Solution {
public:
    int dp[100][100][101];

    int solve(vector<int>& boxes, int l, int r, int k) {
        if (l > r) return 0;

        if (dp[l][r][k] != -1)
            return dp[l][r][k];

        int ans = solve(boxes, l + 1, r, 0) + (k + 1) * (k + 1);

        for (int i = l + 1; i <= r; i++) {
            if (boxes[i] == boxes[l]) {
                ans = max(ans,
                    solve(boxes, l + 1, i - 1, 0) +
                    solve(boxes, i, r, k + 1));
            }
        }

        return dp[l][r][k] = ans;
    }

    int removeBoxes(vector<int>& boxes) {
        memset(dp, -1, sizeof(dp));
        return solve(boxes, 0, boxes.size() - 1, 0);
    }
};
```

### Code Breakdown
- **`int dp[100][100][101];`** — Static 3D memoization array (~4 MB) sized for the constraint `n <= 100`. (`k` can reach at most `99`, so size `101` provides safe margin.)
- **`if (l > r) return 0;`** — Empty subarray yields 0 points.
- **`int ans = solve(boxes, l + 1, r, 0) + (k + 1) * (k + 1);`** — Baseline option: remove `boxes[l]` along with its `k` attached same-colored boxes immediately.
- **`if (boxes[i] == boxes[l])`** — Whenever a later box matches `boxes[l]`, try removing everything strictly between them first (`solve(l + 1, i - 1, 0)`), then solve `[i..r]` with `k + 1` matching boxes attached to `boxes[i]`.
- **`memset(dp, -1, sizeof(dp));`** — Resets the cache before starting the recursion. (Note: relies on `<cstring>` being pre-included by LeetCode's C++ environment.)

---

## I. Complexity Analysis

- **Time Complexity: $O(n^4)$**
  There are at most $O(n^3)$ distinct `(l, r, k)` states (`l <= r < n`, `k < n`). Each state scans `i` from `l + 1` to `r`, taking up to $O(n)$ work. In practice, many states are unreachable because `k` can only grow when matching colors exist, so it runs much faster than worst-case $100^4$.
- **Space Complexity: $O(n^3)$**
  The `dp[100][100][101]` table stores up to $100 \times 100 \times 101 \approx 10^6$ integers (~4 MB), plus $O(n)$ recursion stack depth.

---

## J. Key Learnings

- **Main DSA Concept:** State Augmentation in Interval Dynamic Programming.
- **Key Observation:** Whenever removing a middle segment merges left and right elements with a nonlinear reward (like $k^2$), 2D `dp[l][r]` lacks enough context. Adding `k` (pending same-color count attached to an endpoint) restores optimal substructure!
- **Common Mistakes:**
  - Trying to use a greedy rule ("always remove the longest group first")—fails on cases like Example 1 where removing the middle `4` first merges the `3`s.
  - Passing `k` instead of `0` into the inner gap `solve(l + 1, i - 1, 0)` (those `k` boxes match `boxes[l]`, *not* `boxes[l + 1]`).
  - Forgetting `memset(dp, -1, sizeof(dp))` across test cases when using a class member array.
- **When to Reuse This Pattern:** Interval DP problems where boundary elements merge after clearing inner subarrays (especially [Strange Printer](https://leetcode.com/problems/strange-printer/)).
- **Similar Problems:**
  - [Strange Printer](https://leetcode.com/problems/strange-printer/) (Hard)
  - [Number of Unique Flavors After Sharing K Candies](https://leetcode.com/problems/number-of-unique-flavors-after-sharing-k-candies/) (Medium)
