# 149. Max Points on a Line

## A. Problem Overview

- **Problem Number:** 149
- **Title:** Max Points on a Line
- **Difficulty:** Hard
- **Topics & Patterns:** Array, Hash Table, Math, Geometry, Euclidean Algorithm, Greatest Common Divisor
- **LeetCode URL:** [https://leetcode.com/problems/max-points-on-a-line/](https://leetcode.com/problems/max-points-on-a-line/)
- **C++ Solution:** [./0149-max-points-on-a-line.cpp](./0149-max-points-on-a-line.cpp)

## B. Understand the Problem

- **What is given?** An array `points` of unique 2D integer coordinates `points[i] = [xi, yi]`.
- **What do we need to find?** The **maximum number of points** that all lie on the exact same straight line.
- **Important conditions:**
  - `1 <= points.length <= 300`.
  - Any 1 or 2 points trivially lie on a single line.
  - Vertical lines (`dx = 0`) and horizontal lines (`dy = 0`) are valid straight lines.
  - All input points are unique.
- **Expected output:** An integer — the largest collinear subset size.

## C. Examples

**Example 1:**

- **Input:** `points = [[1,1],[2,2],[3,3]]`
- **Output:** `3`
- **Explanation:** All three points satisfy `y = x`, so all 3 lie on the same line.

**Example 2:**

- **Input:** `points = [[1,1],[3,2],[5,3],[4,1],[2,3],[1,4]]`
- **Output:** `4`
- **Explanation:** The four points `[4,1], [3,2], [2,3], [1,4]` all satisfy `x + y = 5` (slope `-1/1`).

**Constraints:**

- `1 <= points.length <= 300`
- `points[i].length == 2`
- `-10^(4) <= xi, yi <= 10^(4)`
- All the points are unique.

## D. Brute Force Approach

Pick every pair of points `(i, j)` to define a line, then iterate through every third point `k` and check collinearity using the cross product `(xj - xi)*(yk - yi) == (yj - yi)*(xk - xi)`.

- **Time Complexity:** `O(n^3)`
- **Space Complexity:** `O(1)`
- **Why optimize?** With `n <= 300`, `O(n^3)` is up to ~27 million checks. Grouping slopes from each anchor point in a hash map eliminates the entire inner third loop, cutting the runtime to `O(n^2)`.

## E. Optimized Approach

The submitted solution **anchors each point `i` and counts normalized reduced-fraction slopes `(dy/dx)` using `std::gcd` and a hash map**.

- **Main observation:** Two points `j` and `k` lie on the same line through anchor point `i` if and only if vectors `(dx_j, dy_j)` and `(dx_k, dy_k)` have the **exact same slope**.
- **Why NOT use floating-point slope `double(dy) / dx`?** Floating-point division suffers from precision rounding errors (especially for large coordinates or nearly-equal slopes like `1/3` vs `3333/10000`) and divides by zero on vertical lines!
- **Exact canonical slope representation:**
  1. Compute `dx = xj - xi` and `dy = yj - yi`.
  2. Divide both by `g = gcd(abs(dx), abs(dy))` to reduce the fraction to lowest terms (e.g., `(4, 2)` and `(2, 1)` both become `(2, 1)`).
  3. Normalize signs so `dx >= 0`: if `dx < 0`, flip both signs (`dx = -dx; dy = -dy;`). Thus `(-1, 1)` and `(1, -1)` both become `(1, -1)`.
  4. Canonicalize vertical (`dx == 0 -> dy = 1`) and horizontal (`dy == 0 -> dx = 1`) lines so `(0, 5)` and `(0, -3)` both map to `"1/0"`.
  5. Store key `to_string(dy) + "/" + to_string(dx)` in a fresh `unordered_map<string, int> mp` for anchor `i`.
- **Why loop `j` from `i + 1` to `n - 1`?** Any line containing points with indices `< i` was already fully counted when the *earliest* point on that line was used as anchor `i`!
- **Code notes:**
  - `std::gcd` requires **C++17** (`<numeric>`).
  - The `duplicate` counter is defensive good practice (though constraints guarantee unique points, so it stays `0`).
  - Packing `(dy, dx)` into a 64-bit integer key avoids heap string allocations, though strings are already very fast for `n <= 300`.

## F. Step-by-Step Dry Run

Trace on Example 2: `points = [[1,1], [3,2], [5,3], [4,1], [2,3], [1,4]]`.

**Anchor `i = 0` (`[1,1]`):**

| `j` | Point `j` | Raw `(dx, dy)` | `g` | Normalized `(dx, dy)` | Key `"dy/dx"` | `mp[key]` | `best` |
|----:|-----------|----------------|----:|-----------------------|---------------|-----------|-------:|
| 1 | `[3,2]` | `(2, 1)` | 1 | `(2, 1)` | `"1/2"` | 1 | 1 |
| 2 | `[5,3]` | `(4, 2)` | 2 | `(2, 1)` | `"1/2"` | 2 | 2 |
| 3 | `[4,1]` | `(3, 0)` | 3 | `(1, 0)` | `"0/1"` | 1 | 2 |
| 4 | `[2,3]` | `(1, 2)` | 1 | `(1, 2)` | `"2/1"` | 1 | 2 |
| 5 | `[1,4]` | `(0, 3)` | 3 | `(0, 1)` | `"1/0"` | 1 | 2 |

`ans = max(0, 2 + 0 + 1) = 3`.

**Anchor `i = 1` (`[3,2]`):**

| `j` | Point `j` | Raw `(dx, dy)` | `g` | Normalized `(dx, dy)` | Key `"dy/dx"` | `mp[key]` | `best` |
|----:|-----------|----------------|----:|-----------------------|---------------|-----------|-------:|
| 2 | `[5,3]` | `(2, 1)` | 1 | `(2, 1)` | `"1/2"` | 1 | 1 |
| 3 | `[4,1]` | `(1, -1)` | 1 | `(1, -1)` | `"-1/1"` | 1 | 1 |
| 4 | `[2,3]` | `(-1, 1)` | 1 | `(1, -1)` (flipped) | `"-1/1"` | 2 | 2 |
| 5 | `[1,4]` | `(-2, 2)` | 2 | `(1, -1)` (flipped) | `"-1/1"` | 3 | 3 |

`ans = max(3, 3 + 0 + 1) = 4`.

Remaining anchors (`i = 2, 3, 4, 5`) achieve `best` values `1, 2, 1, 0` (at most `3` points), so `ans` stays **`4`**.

## G. Visual Explanation

```mermaid
flowchart TD
    A["Input: points (size n)"] --> B{"n <= 2?"}
    B -- "Yes" --> C["Return n"]
    B -- "No" --> D["For each anchor i = 0..n-1"]
    D --> E["Reset slope map mp, duplicate = 0, best = 0"]
    E --> F["For each j = i+1..n-1"]
    F --> G["dx = xj - xi, dy = yj - yi"]
    G --> H{"dx == 0 and dy == 0?"}
    H -- "Yes" --> I["duplicate++"]
    H -- "No" --> J["Divide dx, dy by gcd(|dx|, |dy|)"]
    J --> K["Normalize signs (dx >= 0) and zero axes"]
    K --> L["key = dy + '/' + dx; mp[key]++; best = max(best, mp[key])"]
    I --> M{"More j?"}
    L --> M
    M -- "Yes" --> F
    M -- "No" --> N["ans = max(ans, best + duplicate + 1)"]
    N --> O{"More i?"}
    O -- "Yes" --> D
    O -- "No" --> P["Return ans"]
```

Normalizing `(dx, dy)` by GCD and sign maps every pair of collinear rays — even pointing in opposite directions — to the exact same hash key.

## H. C++ Solution

```cpp
/*
 * Problem: 149. Max Points on a Line
 * Difficulty: Hard
 * Primary Topic: Math
 * Approach: Anchor each point and count normalized GCD slopes in hash map
 * Time Complexity: O(n^2)
 * Space Complexity: O(n)
 * Link: https://leetcode.com/problems/max-points-on-a-line/
 */

class Solution {
public:
    int maxPoints(vector<vector<int>>& points) {
        int n = points.size();
        if (n <= 2) return n;

        int ans = 0;

        for (int i = 0; i < n; i++) {
            unordered_map<string, int> mp;
            int duplicate = 0, best = 0;

            for (int j = i + 1; j < n; j++) {
                int dx = points[j][0] - points[i][0];
                int dy = points[j][1] - points[i][1];

                if (dx == 0 && dy == 0) {
                    duplicate++;
                    continue;
                }

                int g = gcd(abs(dx), abs(dy));
                dx /= g;
                dy /= g;

                if (dx < 0) {
                    dx = -dx;
                    dy = -dy;
                }

                if (dx == 0) dy = 1;
                if (dy == 0) dx = 1;

                string slope = to_string(dy) + "/" + to_string(dx);

                mp[slope]++;
                best = max(best, mp[slope]);
            }

            ans = max(ans, best + duplicate + 1);
        }

        return ans;
    }
};
```

**Code Walkthrough:**

- Early return `if (n <= 2) return n;` handles 1 or 2 points immediately.
- For each anchor `i`, we create a fresh slope frequency map `mp` — remember that two parallel lines with the same slope at *different* anchors are different lines, so `mp` must be reset per anchor!
- `gcd(abs(dx), abs(dy))` reduces the fraction; sign normalization ensures `(-dy, -dx)` matches `(dy, dx)`.
- `if (dx == 0) dy = 1;` and `if (dy == 0) dx = 1;` eliminate ambiguity between `+1/0` vs `-1/0` and `0/1` vs `0/-1`.
- Adding `+ 1` at the end includes the anchor point `i` itself.

## I. Complexity Analysis

- **Time Complexity:** `O(n^2)`
  - Two nested loops inspect `n * (n - 1) / 2` pairs.
  - Each `gcd` call takes `O(log(max(|dx|, |dy|)))`, bounded by a small constant since coordinates are within `[-10^4, 10^4]`.
  - Hash map insert/lookup is `O(1)` average.
- **Space Complexity:** `O(n)` for the per-anchor slope map `mp` (stores at most `n - 1` distinct slopes).

## J. Key Learnings

- **Main DSA Concept:** Exact geometric hashing using **GCD-reduced normalized fractions**.
- **Key Observation:** Never compare slopes with floating-point `double` division when coordinates are integers — use `(dy / g, dx / g)` with canonical sign rules!
- **Common Mistakes:**
  - Sharing one global slope map across all anchor points (wrongly merges parallel lines!).
  - Failing to flip both signs when `dx < 0`, treating `(-1, 2)` and `(1, -2)` as different slopes.
  - Forgetting vertical lines (`dx == 0`) or horizontal lines (`dy == 0`), leading to `"-1/0"` vs `"1/0"`.
  - Forgetting `+ 1` for the anchor point itself.
- **When to Reuse This Pattern:** Any geometry problem grouping collinear points, rays, or directions from integer coordinates.
- **Similar Problems:**
  - [Line Reflection](https://leetcode.com/problems/line-reflection/) (Medium)
  - [Minimum Number of Lines to Cover Points](https://leetcode.com/problems/minimum-number-of-lines-to-cover-points/) (Medium)
  - [Minimum Lines to Represent a Line Chart](https://leetcode.com/problems/minimum-lines-to-represent-a-line-chart/) (Medium)
  - [Count Special Subsequences](https://leetcode.com/problems/count-special-subsequences/) (Medium)
