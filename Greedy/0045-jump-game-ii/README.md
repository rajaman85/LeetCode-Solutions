## A. Problem Overview

| Field | Details |
| :--- | :--- |
| **Problem Number** | 45 |
| **Title** | Jump Game II |
| **Difficulty** | Medium |
| **Topics & Patterns** | Array, Dynamic Programming, Greedy |
| **LeetCode URL** | [Jump Game II](https://leetcode.com/problems/jump-game-ii/) |
| **C++ Solution** | [0045-jump-game-ii.cpp](./0045-jump-game-ii.cpp) |
| **Interactive Visualization** | [Open interactive visualization](./visualization.html) |

## B. Understand the Problem

- **What is given?** A 0-indexed integer array `nums` of length `n`. You start at index `0`, and `nums[i]` tells you the maximum number of steps you can jump forward from index `i` (so you can land on any index `i + j` with `0 <= j <= nums[i]` and `i + j < n`).
- **What to find?** The **minimum number of jumps** needed to reach the last index `n - 1`.
- **Key condition / guarantee:** Every test case is guaranteed to have a valid path to `n - 1`.
- **Expected output:** A single integer representing that minimum jump count.

## C. Examples

Official examples from LeetCode:

**Example 1:**

```
Input: nums = [2,3,1,1,4]
Output: 2
Explanation: The minimum number of jumps to reach the last index is 2. Jump 1 step from index 0 to 1, then 3 steps to the last index.
```

**Example 2:**

```
Input: nums = [2,3,0,1,4]
Output: 2
```

**Why Example 2 outputs 2:** From index `0` (`nums[0] = 2`), you can reach indices `1` or `2`. Choosing index `1` (`nums[1] = 3`) lets you jump straight to index `4` (the last index) in a total of 2 jumps.

**Constraints:**

- `1 <= nums.length <= 10^(4)`
- `0 <= nums[i] <= 1000`
- It's guaranteed that you can reach `nums[n - 1]`.

## D. Brute Force Approach

1. **Recursive / Backtracking exploration:** Starting from index `0`, try every possible jump length `j` from `1` to `nums[i]` (staying within bounds) and recursively compute `1 + minJumps(i + j)`. Return the minimum across all branches.
2. **Dynamic Programming improvement:** Store `dp[i]` = minimum jumps needed to reach index `i`, updating `dp[i + j] = min(dp[i + j], dp[i] + 1)` for every reachable position.
3. **Complexity:** Pure recursion takes exponential time `O(k^n)` where `k` is the max jump length. Even bottom-up DP takes `O(n^2)` time (in the worst case where every element can reach almost the end) and `O(n)` space.
4. **Why optimization is needed:** Since `n` can be up to `10^4`, an `O(n^2)` DP loop does up to ~`10^8` operations, and recursion times out immediately. We want an `O(n)` time, `O(1)` space solution.

## E. Optimized Approach

- **Main observation (BFS levels on an array):** Think of each jump as expanding a **layer** (level) in Breadth-First Search:
  - Layer 0: `[0]` (0 jumps).
  - Layer 1: every index reachable in 1 jump from Layer 0.
  - Layer 2: every index reachable in 2 jumps from Layer 1, and so on.
  Because all indices in a layer are contiguous, we do not need a queue — just two boundaries:
  - `end`: the rightmost index reachable with the current number of `jumps`.
  - `farthest`: the rightmost index reachable with `jumps + 1` jumps seen so far while scanning the current layer.
- **How to arrive at it:** Notice that whenever `i` reaches `end`, you have finished checking every launchpad available in the current jump layer. To move further, you *must* commit to one more jump (`jumps++`), and your new layer boundary becomes `end = farthest`.
- **Why the loop stops at `nums.size() - 1`:** We never need to jump *from* the last index `n - 1`. Stopping at `i < nums.size() - 1` also ensures that if `end` lands right on `n - 1`, we do not trigger an extra unnecessary jump.
- **Edge case `n = 1`:** The loop runs 0 times and immediately returns `0`, which is exact since you start at the last index.
- **Beginner intuition:** You don't commit to *which* index you jump to right away. Instead, you scan your current fuel range `[0..end]`, keep track of the best refueling station (`farthest`), and only count a jump when you hit the edge of your current range.

## F. Step-by-Step Dry Run

Tracing `nums = [2, 3, 1, 1, 4]` (`n = 5`, loop runs for `i = 0, 1, 2, 3`):

| Step (`i`) | `nums[i]` | `i + nums[i]` | `farthest` (updated) | `i == end`? | Action | `jumps` | `end` |
| :---: | :---: | :---: | :---: | :---: | :--- | :---: | :---: |
| Init | — | — | `0` | — | Start at index `0` | `0` | `0` |
| `0` | `2` | `2` | `max(0, 2) = 2` | Yes (`0 == 0`) | Close layer 0, jump to `[1..2]` | `1` | `2` |
| `1` | `3` | `4` | `max(2, 4) = 4` | No (`1 != 2`) | Keep scanning current layer | `1` | `2` |
| `2` | `1` | `3` | `max(4, 3) = 4` | Yes (`2 == 2`) | Close layer 1, jump to `[3..4]` | `2` | `4` |
| `3` | `1` | `4` | `max(4, 4) = 4` | No (`3 != 4`) | Keep scanning current layer | `2` | `4` |

Final result returned: **`2`**.

**Quick check on Example 2** (`nums = [2, 3, 0, 1, 4]`):
- `i = 0`: `farthest = 2`, `i == end` -> `jumps = 1, end = 2`.
- `i = 1`: `farthest = max(2, 4) = 4`.
- `i = 2`: `farthest = max(4, 2) = 4`, `i == end` -> `jumps = 2, end = 4`.
- `i = 3`: `farthest = max(4, 4) = 4`.
- Returns **`2`**.

## G. Visual Explanation

[Open interactive visualization](./visualization.html)

```mermaid
flowchart TD
    A["Start: jumps = 0, farthest = 0, end = 0"] --> B["Loop i from 0 to n - 2"]
    B --> C["farthest = max(farthest, i + nums[i])"]
    C --> D{"Is i == end?"}
    D -- "Yes" --> E["jumps = jumps + 1, end = farthest"]
    D -- "No" --> F["Next i"]
    E --> F
    F --> G{"i < n - 1?"}
    G -- "Yes" --> C
    G -- "No" --> H["Return jumps"]
```

The flowchart shows the greedy layer expansion: every index updates `farthest`, and only when `i` finishes the current jump window (`i == end`) do we increment `jumps` and slide `end` forward to `farthest`.

## H. C++ Solution

```cpp
/*
 * Problem: 45. Jump Game II
 * Difficulty: Medium
 * Primary Topic: Greedy
 * Approach: Track farthest reachable index per BFS-style jump layer
 * Time Complexity: O(n)
 * Space Complexity: O(1)
 * Link: https://leetcode.com/problems/jump-game-ii/
 */

class Solution {
public:
    int jump(vector<int>& nums) {
        int jumps = 0;
        int farthest = 0;
        int end = 0;

        for (int i = 0; i < nums.size() - 1; i++) {
            farthest = max(farthest, i + nums[i]);

            if (i == end) {
                jumps++;
                end = farthest;
            }
        }

        return jumps;
    }
};
```

**Line-by-line breakdown:**

- `int jumps = 0, farthest = 0, end = 0;`: Initializes the jump count, the best reach discovered so far, and the boundary of the current jump layer.
- `for (int i = 0; i < nums.size() - 1; i++)`: Scans every index except the destination itself (safe from unsigned underflow because constraint guarantees `nums.length >= 1`).
- `farthest = max(farthest, i + nums[i]);`: Extends the reach of the *next* jump layer using the current index's jump capability.
- `if (i == end) { jumps++; end = farthest; }`: Once we reach the end of our current jump's range, we take one more jump and extend the boundary to the best reach we saw inside that range.
- `return jumps;`: Returns the total jumps committed to cover index `n - 1`.

## I. Complexity Analysis

- **Time Complexity: `O(n)`**
  We make a single linear pass through `nums` from index `0` to `n - 2`, doing constant `O(1)` work per element.
- **Space Complexity: `O(1)`**
  Only three integer variables (`jumps`, `farthest`, `end`) are used regardless of input size.

## J. Key Learnings

- **Main DSA concept:** Implicit BFS / Greedy Window Expansion on an array.
- **Key observation:** You don't need to pick the exact landing index at each jump — tracking the maximum reach within the current layer guarantees the fewest jumps.
- **Common mistakes:**
  - Looping up to `i < nums.size()` instead of `i < nums.size() - 1`, which causes an off-by-one extra jump when `end == n - 1`.
  - Forgetting that `n = 1` should return `0` (not `1`).
  - Writing `nums.size() - 1` when an array could be empty in other problems (here `n >= 1` is guaranteed, though casting to signed `int n = nums.size()` is safer habit).
- **When to reuse this pattern:** Minimum-step reachability problems on 1D ranges (e.g., Video Stitching, Minimum Number of Taps to Open to Water a Garden).
- **Similar problems:**
  - [Jump Game](https://leetcode.com/problems/jump-game/) (Medium)
  - [Jump Game III](https://leetcode.com/problems/jump-game-iii/) (Medium)
  - [Jump Game VII](https://leetcode.com/problems/jump-game-vii/) (Medium)
  - [Jump Game VIII](https://leetcode.com/problems/jump-game-viii/) (Medium)
