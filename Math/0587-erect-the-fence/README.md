# 587. Erect the Fence

## A. Problem Overview

- **Problem #:** 587
- **Title:** Erect the Fence
- **Difficulty:** Hard
- **Topics & Patterns:** Array, Math, Geometry, Convex Hull, Polygons
- **LeetCode URL:** [https://leetcode.com/problems/erect-the-fence/](https://leetcode.com/problems/erect-the-fence/)
- **C++ Solution:** [0587-erect-the-fence.cpp](./0587-erect-the-fence.cpp)

## B. Understand the Problem

- **What is given?** A list of 2D integer points `trees`, where `trees[i] = [xi, yi]` is the position of a unique tree.
- **What to find?** All trees that lie *on the perimeter* of the shortest rope enclosing every tree in the garden.
- **Conditions:**
  - The shortest enclosing shape is the **convex hull** of the point set.
  - **Crucial detail:** Trees that sit *exactly* along a straight edge between two corners (collinear boundary points) must also be included!
  - Output order does not matter, and each coordinate should appear once.
- **Expected output?** A `vector<vector<int>>` containing every tree on the fence boundary (no duplicates).

## C. Examples

### Example 1

```text
Input: trees = [[1,1],[2,2],[2,0],[2,4],[3,3],[4,2]]
Output: [[1,1],[2,0],[4,2],[3,3],[2,4]]
Explanation: All the trees will be on the perimeter of the fence except the tree at [2, 2], which will be inside the fence.
```

The five outer points form a convex polygon enclosing `[2, 2]`, so `[2, 2]` is excluded while all five perimeter trees are returned.

### Example 2

```text
Input: trees = [[1,2],[2,2],[4,2]]
Output: [[4,2],[2,2],[1,2]]
Explanation: The fence forms a line that passes through all the trees.
```

All three trees are collinear on `y = 2`. Because collinear perimeter points are included, all three must be returned.

### Constraints

- `1 <= trees.length <= 3000`
- `trees[i].length == 2`
- `0 <= xi, yi <= 100`
- All the given positions are unique.

## D. Brute Force Approach

1. **Jarvis March (Gift Wrapping):** Start at the leftmost point. At each step, scan all `n` points to find the one that makes the most counter-clockwise turn (also collecting all collinear points along that segment). Repeat until returning to the start.
   - Time: `O(n * h)` where `h` is the number of hull points — degrades to `O(n^2)` when all trees lie on the perimeter (e.g., on a circle or straight line).
2. **Pairwise edge checking:** Test every pair of points `(A, B)` to see if all other points lie on one side of line `AB`.
   - Time: `O(n^3)`.

- **Why optimize?** Sorting first lets us build the entire convex hull in a single forward and backward pass in `O(n log n)` worst-case time, regardless of `h`.

## E. Optimized Approach

The submitted code uses **Andrew's Monotone Chain** algorithm:

- **Main observation:** Any convex hull splits naturally into a **lower hull** (going from the leftmost point to the rightmost point) and an **upper hull** (going from the rightmost point back to the leftmost point). As you walk around the hull counter-clockwise, you never make a *right* (clockwise) turn.
- **Cross product orientation test:** For three points `a, b, c`:
  - `cross(a, b, c) = (b.x - a.x) * (c.y - b.y) - (b.y - a.y) * (c.x - b.x)`
  - `> 0`: counter-clockwise (left turn) -> keep `b`
  - `== 0`: collinear (straight line) -> **keep `b`** (critical for this problem!)
  - `< 0`: clockwise (right turn) -> **pop `b`** because `b` bends inward
- **Data structures:** `vector<vector<int>> hull` used as a monotonic stack.
- **Why deduplication is needed:** Keeping collinear points means when all points lie on a single line (Example 2), both the lower pass and the upper pass walk across the same points. Calling `sort` + `unique` + `erase` guarantees every boundary tree appears exactly once.
- **Beginner intuition:** Imagine stretching a rubber band around pegs driven into a board. Sorting pegs left-to-right lets you snap the bottom half of the band into place first, then walk right-to-left to snap the top half into place. Whenever a peg bends the band *inward*, remove it.

## F. Step-by-Step Dry Run

Trace with **Example 1:** `trees = [[1,1],[2,2],[2,0],[2,4],[3,3],[4,2]]`.

After `sort(trees.begin(), trees.end())`:
`[[1,1], [2,0], [2,2], [2,4], [3,3], [4,2]]`.

### Pass 1: Lower Hull (left to right)

| Point `p` | Cross Checks (`pop` while `cross < 0`) | `hull` After Push |
| --- | --- | --- |
| `[1,1]` | size `< 2` | `[[1,1]]` |
| `[2,0]` | size `< 2` | `[[1,1], [2,0]]` |
| `[2,2]` | `cross([1,1],[2,0],[2,2]) = 1*2 - (-1)*0 = +2 >= 0` | `[[1,1], [2,0], [2,2]]` |
| `[2,4]` | `cross([2,0],[2,2],[2,4]) = 0*2 - 2*0 = 0 >= 0` | `[[1,1], [2,0], [2,2], [2,4]]` |
| `[3,3]` | `cross([2,2],[2,4],[3,3]) = 0*(-1) - 2*1 = -2 < 0` (pop `[2,4]`); `cross([2,0],[2,2],[3,3]) = 0*1 - 2*1 = -2 < 0` (pop `[2,2]`); `cross([1,1],[2,0],[3,3]) = 1*3 - (-1)*1 = +4 >= 0` | `[[1,1], [2,0], [3,3]]` |
| `[4,2]` | `cross([2,0],[3,3],[4,2]) = 1*(-1) - 3*1 = -4 < 0` (pop `[3,3]`); `cross([1,1],[2,0],[4,2]) = 1*2 - (-1)*2 = +4 >= 0` | `[[1,1], [2,0], [4,2]]` |

`lowerSize = 3`.

### Pass 2: Upper Hull (right to left, `i = 4` down to `0`)

| `i`, Point `p` | Cross Checks (`pop` while `size > 3 && cross < 0`) | `hull` After Push |
| --- | --- | --- |
| `4`, `[3,3]` | size `== lowerSize` | `[[1,1], [2,0], [4,2], [3,3]]` |
| `3`, `[2,4]` | `cross([4,2],[3,3],[2,4]) = (-1)*1 - 1*(-1) = 0 >= 0` (collinear, keep!) | `[[1,1], [2,0], [4,2], [3,3], [2,4]]` |
| `2`, `[2,2]` | `cross([3,3],[2,4],[2,2]) = (-1)*(-2) - 1*0 = +2 >= 0` | `[[1,1], [2,0], [4,2], [3,3], [2,4], [2,2]]` |
| `1`, `[2,0]` | `cross([2,4],[2,2],[2,0]) = 0*(-2) - (-2)*0 = 0 >= 0` | `[[1,1], [2,0], [4,2], [3,3], [2,4], [2,2], [2,0]]` |
| `0`, `[1,1]` | `cross([2,2],[2,0],[1,1]) = 0*1 - (-2)*(-1) = -2 < 0` (pop `[2,0]`); `cross([2,4],[2,2],[1,1]) = 0*(-1) - (-2)*(-1) = -2 < 0` (pop `[2,2]`); `cross([3,3],[2,4],[1,1]) = (-1)*(-3) - 1*(-1) = +4 >= 0` | `[[1,1], [2,0], [4,2], [3,3], [2,4], [1,1]]` |

### Cleanup

1. `hull.pop_back()` removes the duplicate closing `[1,1]`: `[[1,1], [2,0], [4,2], [3,3], [2,4]]`.
2. `sort` + `erase(unique(...))` returns `[[1,1], [2,0], [2,4], [3,3], [4,2]]`.
3. `[2,2]` was pushed and popped on *both* passes, confirming it lies strictly inside the fence.

## G. Visual Explanation

```mermaid
flowchart LR
    A["Sort points by (x, y)"] --> B["Build Lower Hull (left to right)"]
    B --> C["Pop while cross < 0 (keep collinear)"]
    C --> D["Save lowerSize"]
    D --> E["Build Upper Hull (right to left)"]
    E --> F["Pop while size > lowerSize and cross < 0"]
    F --> G["pop_back() closing point"]
    G --> H["sort + unique to remove duplicates"]
```

Because `cross < 0` leaves collinear points (`cross == 0`) on the stack, the final `sort + unique` step cleanly removes any overlapping points produced when the lower and upper chains share a straight line.

## H. C++ Solution

```cpp
/*
 * Problem: 587. Erect the Fence
 * Difficulty: Hard
 * Primary Topic: Math
 * Approach: Andrew's monotone chain convex hull including collinear points
 * Time Complexity: O(n log n)
 * Space Complexity: O(n)
 * Link: https://leetcode.com/problems/erect-the-fence/
 */

class Solution {
public:
    long long cross(vector<int>& a, vector<int>& b, vector<int>& c) {
        return 1LL * (b[0] - a[0]) * (c[1] - b[1]) -
               1LL * (b[1] - a[1]) * (c[0] - b[0]);
    }

    vector<vector<int>> outerTrees(vector<vector<int>>& trees) {
        if (trees.size() <= 1) return trees;

        sort(trees.begin(), trees.end());

        vector<vector<int>> hull;

        for (auto& p : trees) {
            while (hull.size() >= 2 &&
                   cross(hull[hull.size() - 2], hull.back(), p) < 0) {
                hull.pop_back();
            }
            hull.push_back(p);
        }

        int lowerSize = hull.size();

        for (int i = trees.size() - 2; i >= 0; i--) {
            while (hull.size() > lowerSize &&
                   cross(hull[hull.size() - 2], hull.back(), trees[i]) < 0) {
                hull.pop_back();
            }
            hull.push_back(trees[i]);
        }

        hull.pop_back();

        sort(hull.begin(), hull.end());
        hull.erase(unique(hull.begin(), hull.end()), hull.end());

        return hull;
    }
};
```

- `cross(...)` — computes the 2D cross product of vectors `AB` and `BC` using `long long` (`1LL`) to guard against overflow on larger coordinates.
- `if (trees.size() <= 1) return trees;` — handles the trivial single-tree edge case.
- First `for` loop — builds the lower hull left-to-right, keeping left turns and collinear points (`cross >= 0`).
- `int lowerSize = hull.size();` — protects the finalized lower hull points from being popped during the upper hull pass.
- Second `for` loop — walks right-to-left starting at `trees.size() - 2` (skipping the rightmost point already at `hull.back()`).
- `hull.pop_back();` — drops the repeated leftmost start point at the end of the upper hull.
- `sort` + `erase(unique(...))` — eliminates any duplicates caused by collinear segments shared between the two chains.

## I. Complexity Analysis

- **Time Complexity:** `O(n log n)` — sorting `trees` takes `O(n log n)`. Each point is pushed onto `hull` at most once per pass and popped at most once per pass, so both hull-building loops take amortized `O(n)` total time. Final `sort + unique` on `hull` (at most `2n` points) takes `O(n log n)`.
- **Space Complexity:** `O(n)` — `hull` stores at most `O(n)` points across both passes.

## J. Key Learnings

- **Main DSA concept:** Andrew's Monotone Chain convex hull algorithm with orientation via the 2D cross product.
- **Key observation:** Using `cross < 0` instead of `cross <= 0` retains collinear boundary points — essential whenever perimeter points (not just strict corners) must be returned.
- **Common mistakes:**
  - Using `cross <= 0` and accidentally dropping trees that lie straight along an edge.
  - Forgetting `sort + unique` when all points are collinear, returning duplicate coordinates.
  - Forgetting to protect the lower hull using `lowerSize` in the second loop (using `>= 2` would accidentally pop lower-hull points).
  - Using `int` instead of `long long` in the cross product (safe here for `0..100`, risky in general).
  - Minor note: `hull.size() > lowerSize` compares `size_t` with `int`; making `lowerSize` a `size_t` silences signed/unsigned compiler warnings.
- **When to reuse this pattern:** Any 2D minimum enclosing polygon, farthest pair of points (rotating calipers), or boundary point detection problem.
- **Similar problems:** [Erect the Fence II](https://leetcode.com/problems/erect-the-fence-ii/) (Hard), [Sort the Students by Their Kth Score](https://leetcode.com/problems/sort-the-students-by-their-kth-score/) (Medium).
