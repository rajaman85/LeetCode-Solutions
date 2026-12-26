# 973. K Closest Points to Origin

## A. Problem Overview

- **Problem Number:** 973
- **Title:** K Closest Points to Origin
- **Difficulty:** Medium
- **Topics & Patterns:** Array, Math, Divide and Conquer, Geometry, Sorting, Heap (Priority Queue), Quickselect, K-D Tree
- **LeetCode URL:** [https://leetcode.com/problems/k-closest-points-to-origin/](https://leetcode.com/problems/k-closest-points-to-origin/)
- **C++ Solution:** [./0973-k-closest-points-to-origin.cpp](./0973-k-closest-points-to-origin.cpp)

## B. Understand the Problem

- **What is given?** An array `points` where each element `points[i] = [xi, yi]` is a 2D point, and an integer `k`.
- **What do we need to find?** The `k` points closest to the origin `(0, 0)` measured by Euclidean distance `sqrt(x^2 + y^2)`.
- **Important conditions:**
  - Answer can be returned in **any order**.
  - The set of `k` closest points is guaranteed to be unique.
- **Expected output:** A `vector<vector<int>>` containing those `k` points.

## C. Examples

**Example 1:**

- **Input:** `points = [[1,3],[-2,2]], k = 1`
- **Output:** `[[-2,2]]`
- **Explanation:** The distance between `(1, 3)` and the origin is `sqrt(10)`. The distance between `(-2, 2)` and the origin is `sqrt(8)`. Since `sqrt(8) < sqrt(10)`, `(-2, 2)` is closer to the origin. We only want the closest `k = 1` points from the origin, so the answer is just `[[-2,2]]`.

**Example 2:**

- **Input:** `points = [[3,3],[5,-1],[-2,4]], k = 2`
- **Output:** `[[3,3],[-2,4]]`
- **Explanation:** Squared distances are `18`, `26`, and `20`. The two closest points are `[3,3]` and `[-2,4]` (in either order).

**Constraints:**

- `1 <= k <= points.length <= 10^(4)`
- `-10^(4) <= xi, yi <= 10^(4)`

## D. Brute Force Approach

1. Compute the distance of every point from `(0, 0)`.
2. Sort all `n` points in ascending order of distance.
3. Return the first `k` points.

- **Time Complexity:** `O(n log n)` to sort all points.
- **Space Complexity:** `O(n)` (or `O(log n)` if sorting `points` in place).
- **Why optimize?** When `k` is much smaller than `n`, sorting every point wastes time ordering points we will immediately throw away.

## E. Optimized Approach

The submitted solution uses a **max-heap of squared distances capped at size `k`**.

- **Observation 1 (Skip `sqrt`):** Because `sqrt` is strictly increasing for non-negative numbers, comparing `x^2 + y^2` produces the exact same ordering as comparing `sqrt(x^2 + y^2)` — using pure integer math with zero floating-point inaccuracy!
- **Observation 2 (Why a max-heap?):** We want to keep the `k` **smallest** distances. Putting the **largest** of our current `k` candidates at `pq.top()` lets us evict the farthest point in `O(log k)` whenever `pq.size() > k`.
- **Observation 3 (Store index instead of coordinates):** Storing `{dist, i}` keeps heap entries small (`pair<int, int>`) and avoids copying `vector<int>` coordinates inside the heap.
- **Overflow check:** With `-10^4 <= xi, yi <= 10^4`, the maximum squared distance is `(10^4)^2 + (10^4)^2 = 2 * 10^8`, which safely fits inside a 32-bit signed `int` (max `~2.14 * 10^9`). For larger coordinates, use `long long`.
- **Alternative:** **Quickselect** finds the `k` closest points in `O(n)` average time (`O(n^2)` worst case), whereas this max-heap guarantees `O(n log k)` worst-case time with very simple code.

## F. Step-by-Step Dry Run

Trace on Example 2: `points = [[3,3], [5,-1], [-2,4]]`, `k = 2`.

| Index `i` | Point `[x, y]` | `dist = x^2 + y^2` | Pushed `{dist, i}` | `pq.size() > 2`? | Action | Max-Heap `pq` (top first) |
|----------:|----------------|-------------------:|--------------------|------------------|--------|---------------------------|
| 0 | `[3, 3]` | `9 + 9 = 18` | `{18, 0}` | No (`1 <= 2`) | Keep | `[{18, 0}]` |
| 1 | `[5, -1]` | `25 + 1 = 26` | `{26, 1}` | No (`2 <= 2`) | Keep | `[{26, 1}, {18, 0}]` |
| 2 | `[-2, 4]` | `4 + 16 = 20` | `{20, 2}` | Yes (`3 > 2`) | Pop top `{26, 1}` | `[{20, 2}, {18, 0}]` |

**Extract `ans`:**

| Step | `pq.top()` | `points[idx]` | `ans` |
|-----:|------------|---------------|-------|
| 1 | `{20, 2}` | `[-2, 4]` | `[[-2, 4]]` |
| 2 | `{18, 0}` | `[3, 3]` | `[[-2, 4], [3, 3]]` |

Valid answer matching Example 2 (`[[3,3], [-2,4]]` in any order).

## G. Visual Explanation

```mermaid
flowchart TD
    A["Input: points, k"] --> B["Create max-heap pq of (dist, index)"]
    B --> C["For i from 0 to points.size() - 1"]
    C --> D["Compute dist = x*x + y*y"]
    D --> E["Push (dist, i) into pq"]
    E --> F{"pq.size() > k?"}
    F -- "Yes" --> G["Pop farthest point at pq.top()"]
    F -- "No" --> H["Keep heap"]
    G --> H
    H --> I{"More points?"}
    I -- "Yes" --> C
    I -- "No" --> J["Pop indices and append points[i] to ans"]
    J --> K["Return ans"]
```

Notice the exact symmetry with **Top K Frequent Elements (347)**: to keep the *largest* `k` elements use a **min-heap**; to keep the *smallest* `k` elements use a **max-heap**.

## H. C++ Solution

```cpp
/*
 * Problem: 973. K Closest Points to Origin
 * Difficulty: Medium
 * Primary Topic: Heap and Priority Queue
 * Approach: Max-heap of squared distances capped at size k
 * Time Complexity: O(n log k)
 * Space Complexity: O(k)
 * Link: https://leetcode.com/problems/k-closest-points-to-origin/
 */

class Solution {
public:
    vector<vector<int>> kClosest(vector<vector<int>>& points, int k) {
        priority_queue<pair<int, int>> pq;

        for (int i = 0; i < points.size(); i++) {
            int x = points[i][0];
            int y = points[i][1];
            int dist = x * x + y * y;

            pq.push({dist, i});

            if (pq.size() > k)
                pq.pop();
        }

        vector<vector<int>> ans;

        while (!pq.empty()) {
            ans.push_back(points[pq.top().second]);
            pq.pop();
        }

        return ans;
    }
};
```

**Code Walkthrough:**

- `priority_queue<pair<int, int>> pq` is a max-heap ordered primarily by squared distance (`dist`).
- Storing `i` as the second element lets us retrieve `points[pq.top().second]` directly without duplicating coordinate vectors in the heap.
- `if (pq.size() > k) pq.pop();` immediately discards the farthest point among the `k + 1` currently held.

## I. Complexity Analysis

- **Time Complexity:** `O(n log k)`
  - We loop through all `n` points once.
  - Each iteration performs one push and at most one pop on a heap of size at most `k + 1`, taking `O(log k)`.
  - Draining `k` elements takes `O(k log k)`.
- **Space Complexity:** `O(k)` auxiliary space for the heap (`k + 1` pairs max), excluding the `O(k)` output vector.

## J. Key Learnings

- **Main DSA Concept:** Keeping the **K smallest** items using a **max-heap** of size `k`.
- **Key Observation:** Avoid `sqrt()` when only comparing distances — squared Euclidean distance preserves order without floating-point overhead.
- **Common Mistakes:**
  - Using a min-heap instead of a max-heap when capping size at `k` (that would keep the `k` *farthest* points!).
  - Ignoring integer overflow when computing `x * x + y * y` under larger constraints (safe up to `2 * 10^8` here).
- **When to Reuse This Pattern:** Any streaming or static "K closest / K smallest" problem.
- **Similar Problems:**
  - [Kth Largest Element in an Array](https://leetcode.com/problems/kth-largest-element-in-an-array/) (Medium)
  - [Top K Frequent Elements](https://leetcode.com/problems/top-k-frequent-elements/) (Medium)
  - [Top K Frequent Words](https://leetcode.com/problems/top-k-frequent-words/) (Medium)
  - [Find Nearest Point That Has the Same X or Y Coordinate](https://leetcode.com/problems/find-nearest-point-that-has-the-same-x-or-y-coordinate/) (Easy)
