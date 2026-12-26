# 174. Dungeon Game

## A. Problem Overview

- **Problem Number:** 174
- **Title:** Dungeon Game
- **Difficulty:** Hard
- **Topics & Patterns:** Array, Dynamic Programming, Matrix
- **LeetCode URL:** https://leetcode.com/problems/dungeon-game/
- **Solution Code:** [0174-dungeon-game.cpp](./0174-dungeon-game.cpp)

---

## B. Understand the Problem

- **What is given?** An `m x n` grid `dungeon` of integers:
  - Negative value: demon (costs health)
  - `0`: empty room
  - Positive value: magic orb (restores health)
- **What do we need to find?** The **minimum initial health** the knight needs at `(0, 0)` to travel to the princess at `(m - 1, n - 1)` alive.
- **Conditions / Rules:**
  - The knight can only move **right** or **down**.
  - Health must stay **strictly positive (`>= 1`)** at **every** room, including the starting room `(0, 0)` and destination room `(m - 1, n - 1)`. If health drops to `0` or below at any point, the knight dies immediately.
  - `1 <= m, n <= 200`, `-1000 <= dungeon[i][j] <= 1000`.
- **Expected output:** A single positive integer — the minimum starting HP.

---

## C. Examples

### Example 1

```
Input: dungeon = [[-2,-3,3],[-5,-10,1],[10,30,-5]]
Output: 7
Explanation: The initial health of the knight must be at least 7 if he follows the optimal path: RIGHT-> RIGHT -> DOWN -> DOWN.
```

*(Health along `RIGHT → RIGHT → DOWN → DOWN`: start `7` → `-2` = `5` → `-3` = `2` → `+3` = `5` → `+1` = `6` → `-5` = `1`. Never drops below `1`!)*

### Example 2

```
Input: dungeon = [[0]]
Output: 1
```

*(Even with `0` damage, the knight still needs at least `1` HP to be alive.)*

### Constraints

- `m == dungeon.length`
- `n == dungeon[i].length`
- `1 <= m, n <= 200`
- `-1000 <= dungeon[i][j] <= 1000`

---

## D. Brute Force Approach

Either:
- Recursively try all down/right paths from `(0, 0)`, tracking both running HP and the lowest dip encountered, to compute the required starting HP for each path; or
- Binary search on initial HP and run DFS/DP to check survivability.

- **Time Complexity:** `O(2^(m + n))` for raw path enumeration.
- **Space Complexity:** `O(m + n)` for recursion depth.
- **Why optimization is needed:** Going **forward** with standard DP fails! Why? Because a path with a higher *current* sum might have dipped fatally low earlier, while a path with a lower *current* sum might have stayed safer — a single number cannot capture both "current HP" and "minimum HP dipped so far."

---

## E. Optimized Approach

- **Core Observation (Think Backward!):** Instead of asking "how much HP do I have after arriving at `(i, j)`?", ask:
  > **"What is the minimum HP I must have *right before entering* room `(i, j)` so I can survive from `(i, j)` all the way to the princess?"**
- **State Definition:** Let `dp[i][j]` be that minimum required HP upon entering `(i, j)`.
- **Transition:** From `(i, j)`, the knight picks the safer next room (right or down), needing `nextNeed = min(dp[i + 1][j], dp[i][j + 1])`.
  - Room `(i, j)` changes HP by `dungeon[i][j]`, so entering requires `need = nextNeed - dungeon[i][j]`.
  - Even if `dungeon[i][j]` is a huge magic orb making `need <= 0`, the knight still must enter alive, so **clamp to at least `1`**:
    ```
    dp[i][j] = max(1, min(dp[i + 1][j], dp[i][j + 1]) - dungeon[i][j])
    ```
- **Elegant 1D Space Optimization (Used in the Submitted Code):**
  - Allocate `vector<int> dp(n + 1, INT_MAX)` and set **`dp[n - 1] = 1`**.
  - Loop `i` backward from `m - 1` down to `0`, and `j` backward from `n - 1` down to `0`.
  - Look how seamlessly the sentinel values work:
    - At `(m - 1, n - 1)`: `min(dp[n - 1], dp[n]) = min(1, INT_MAX) = 1` — princess room needs `1` HP left after exiting!
    - Along the bottom row (`i = m - 1, j < n - 1`): `dp[j]` is `INT_MAX`, so `min` picks `dp[j + 1]` (right neighbor).
    - Along the right column (`i < m - 1, j = n - 1`): `dp[n]` stays `INT_MAX` forever, so `min` picks `dp[n - 1]` (bottom neighbor).
    - Everywhere else: `dp[j]` is the bottom neighbor (from row `i + 1`), and `dp[j + 1]` is the right neighbor (already updated in row `i`).
- **Beginner Intuition:** Solve the dungeon from the **exit backwards**. At each room, check the cheaper exit path (right or down), subtract the room's orb (or add its demon damage), and if that drops below `1`, bump it back up to `1` because you can never enter a room dead!

---

## F. Step-by-Step Dry Run

Using **Example 1**: `dungeon = [[-2, -3, 3], [-5, -10, 1], [10, 30, -5]]` (`m = 3, n = 3`).

Initial state: `dp = [INF, INF, 1, INF]` (where `INF = INT_MAX`).

| `i` | `j` | `dungeon[i][j]` | `min(dp[j], dp[j+1])` | `need` | `max(1, need)` | `dp` after step (`[col0, col1, col2, pad]`) |
| --- | --- | --- | --- | --- | --- | --- |
| 2 | 2 | `-5` | `min(1, INF) = 1` | `1 - (-5) = 6` | **6** | `[INF, INF, 6, INF]` |
| 2 | 1 | `30` | `min(INF, 6) = 6` | `6 - 30 = -24` | **1** | `[INF, 1, 6, INF]` |
| 2 | 0 | `10` | `min(INF, 1) = 1` | `1 - 10 = -9` | **1** | `[1, 1, 6, INF]` |
| 1 | 2 | `1` | `min(6, INF) = 6` | `6 - 1 = 5` | **5** | `[1, 1, 5, INF]` |
| 1 | 1 | `-10` | `min(1, 5) = 1` | `1 - (-10) = 11` | **11** | `[1, 11, 5, INF]` |
| 1 | 0 | `-5` | `min(1, 11) = 1` | `1 - (-5) = 6` | **6** | `[6, 11, 5, INF]` |
| 0 | 2 | `3` | `min(5, INF) = 5` | `5 - 3 = 2` | **2** | `[6, 11, 2, INF]` |
| 0 | 1 | `-3` | `min(11, 2) = 2` | `2 - (-3) = 5` | **5** | `[6, 5, 2, INF]` |
| 0 | 0 | `-2` | `min(6, 5) = 5` | `5 - (-2) = 7` | **7** | `[7, 5, 2, INF]` |

Full effective DP grid (minimum HP required upon entering each room):

| | `j = 0` | `j = 1` | `j = 2` |
| --- | --- | --- | --- |
| **`i = 0`** | **7** | **5** | **2** |
| **`i = 1`** | 6 | 11 | **5** |
| **`i = 2`** | 1 | 1 | **6** |

**Final Output:** `dp[0] = 7`.

---

## G. Visual Explanation

```mermaid
flowchart TD
    INIT["dp = [INT_MAX, ..., INT_MAX]; dp[n - 1] = 1"] --> ROW["Loop i from m - 1 down to 0"]
    ROW --> COL["Loop j from n - 1 down to 0"]
    COL --> NEED["need = min(dp[j], dp[j + 1]) - dungeon[i][j]"]
    NEED --> CLAMP["dp[j] = max(1, need)"]
    CLAMP --> DONE{"Finished (0, 0)?"}
    DONE -- No --> COL
    DONE -- Yes --> ANS["Return dp[0]"]
```

*Walkthrough:* Sweeping from bottom-right back to top-left means both exit choices (down = old `dp[j]`, right = `dp[j + 1]`) are already resolved when computing `(i, j)`. The sentinel `INT_MAX` automatically prevents stepping off the bottom or right border.

---

## H. C++ Solution

```cpp
/*
 * Problem: 174. Dungeon Game
 * Difficulty: Hard
 * Primary Topic: Dynamic Programming
 * Approach: Space-optimized reverse 1D bottom-up DP from destination
 * Time Complexity: O(m * n)
 * Space Complexity: O(n)
 * Link: https://leetcode.com/problems/dungeon-game/
 */

class Solution {
public:
    int calculateMinimumHP(vector<vector<int>>& dungeon) {
        int m = dungeon.size();
        int n = dungeon[0].size();

        vector<int> dp(n + 1, INT_MAX);

        dp[n - 1] = 1;

        for (int i = m - 1; i >= 0; i--) {
            for (int j = n - 1; j >= 0; j--) {
                int need = min(dp[j], dp[j + 1]) - dungeon[i][j];
                dp[j] = max(1, need);
            }
        }

        return dp[0];
    }
};
```

### Line-by-Line Explanation

- `vector<int> dp(n + 1, INT_MAX);` — Creates a 1D row with an extra `INT_MAX` padding cell at index `n` to act as a wall on the right border.
- `dp[n - 1] = 1;` — Seeds the destination requirement so the princess's room computes `min(1, INT_MAX) = 1`.
- Reverse nested loops (`i = m-1..0`, `j = n-1..0`) — Guarantees both downstream neighbors are already computed.
- `int need = min(dp[j], dp[j + 1]) - dungeon[i][j];` — Chooses the easier exit direction and subtracts the current room's health delta (negative rooms increase `need`; positive orbs reduce it).
- `dp[j] = max(1, need);` — Clamps required HP to at least `1` because health can never drop to `0` or below.
- `return dp[0];` — Minimum HP needed before entering `(0, 0)`.

---

## I. Complexity Analysis

- **Time Complexity:** `O(m * n)` — Visits every cell in the `m x n` dungeon exactly once with `O(1)` work.
- **Space Complexity:** `O(n)` — Uses only a single 1D array of size `n + 1`.

---

## J. Key Learnings

- **Main DSA Concept:** Reverse Dynamic Programming on a 2D Grid + 1D Space Optimization with Sentinel Padding.
- **Key Observation:** Forward DP fails when future survival depends on both current value *and* minimum prefix dip. Reversing the direction (from destination back to origin) collapses the state to a single scalar: "minimum HP needed to enter here."
- **Common Mistakes:**
  - Trying to solve top-left to bottom-right like Minimum Path Sum (fails on examples where a huge orb appears late or early).
  - Forgetting `max(1, need)` — a huge orb at `(2, 1)` would falsely allow the knight to enter with `-24` HP!
  - Setting `dp[n] = 1` instead of `dp[n - 1] = 1` (that would also work at `(m-1, n-1)` on row `m-1`, **until** row `m-2` where `dp[n]` would stay `1` and falsely let the knight step off the right edge!). Setting `dp[n - 1] = 1` avoids that bug completely.
- **When to Reuse This Pattern:** Anytime a forward objective has path-dependent survival/threshold constraints (health, fuel, battery, minimum balance) that become clean single-variable recurrences when computed backward.
- **Similar Problems:**
  - [Unique Paths](https://leetcode.com/problems/unique-paths/) (Medium)
  - [Minimum Path Sum](https://leetcode.com/problems/minimum-path-sum/) (Medium)
  - [Cherry Pickup](https://leetcode.com/problems/cherry-pickup/) (Hard)
  - [Minimum Path Cost in a Grid](https://leetcode.com/problems/minimum-path-cost-in-a-grid/) (Medium)
