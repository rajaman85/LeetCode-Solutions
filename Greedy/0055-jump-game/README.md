## A. Problem Overview

| Field | Details |
| :--- | :--- |
| **Problem Number** | 55 |
| **Title** | Jump Game |
| **Difficulty** | Medium |
| **Topics & Patterns** | Array, Dynamic Programming, Greedy |
| **LeetCode URL** | [Jump Game](https://leetcode.com/problems/jump-game/) |
| **C++ Solution** | [0055-jump-game.cpp](./0055-jump-game.cpp) |

## B. Understand the Problem

- **What is given?** An integer array `nums` where you start at index `0`, and each value `nums[i]` represents the maximum forward jump length allowed from index `i`.
- **What to find?** Whether it is **possible** to reach the last index (`n - 1`).
- **Conditions:** You may jump any distance from `0` up to `nums[i]` forward from index `i`. Values can be `0`, which act as dead-ends if you cannot jump over them.
- **Expected output:** `true` if the last index is reachable, otherwise `false`.

## C. Examples

Official examples from LeetCode:

**Example 1:**

```
Input: nums = [2,3,1,1,4]
Output: true
Explanation: Jump 1 step from index 0 to 1, then 3 steps to the last index.
```

**Example 2:**

```
Input: nums = [3,2,1,0,4]
Output: false
Explanation: You will always arrive at index 3 no matter what. Its maximum jump length is 0, which makes it impossible to reach the last index.
```

**Constraints:**

- `1 <= nums.length <= 10^(4)`
- `0 <= nums[i] <= 10^(5)`

## D. Brute Force Approach

1. **DFS / Backtracking:** From index `0`, recursively try every jump length `1` to `nums[i]`. Return `true` as soon as any branch lands on `n - 1`.
2. **Dynamic Programming:** Maintain a boolean array `canReach[i]` telling whether index `i` is reachable. Mark `canReach[0] = true` and propagate forward.
3. **Complexity:** Plain recursion can take exponential `O(2^n)` time (or worse with large `nums[i]`). DP reduces time to `O(n^2)` (or `O(n * maxJump)`) with `O(n)` space.
4. **Why optimization is needed:** We don't need to know *every* reachable path — only whether the reachable frontier ever gets stuck before `n - 1`. A single greedy variable handles this in `O(n)` time and `O(1)` space.

## E. Optimized Approach

- **Main observation:** The set of reachable indices always forms a **contiguous prefix** `[0, farthest]`. If you can reach index `k`, you can also reach every index smaller than `k` by simply taking a shorter jump.
- **Data structure:** Just one integer variable `farthest` initialized to `0`.
- **Why it works:**
  - While iterating `i` from left to right, if we ever reach an index `i > farthest`, it means no earlier index could jump far enough to reach `i` — so `i` (and everything past it, including `n - 1`) is unreachable. Return `false` immediately.
  - Otherwise, `i` is reachable, so we can extend the frontier with `farthest = max(farthest, i + nums[i])`.
  - As soon as `farthest >= nums.size() - 1`, we know the last index is reachable and return `true` early.
- **Beginner intuition:** Imagine walking forward with a flashlight whose beam reaches `farthest`. As long as your foot `i` stays inside the lit area, you can keep pushing the beam farther ahead. If you step into darkness (`i > farthest`), you're stuck forever.

## F. Step-by-Step Dry Run

**Trace 1 — Example 1: `nums = [2, 3, 1, 1, 4]`** (`lastIndex = 4`)

| `i` | `nums[i]` | `i > farthest`? | `farthest = max(farthest, i + nums[i])` | `farthest >= 4`? | Result |
| :---: | :---: | :---: | :---: | :---: | :--- |
| `0` | `2` | No (`0 <= 0`) | `max(0, 0 + 2) = 2` | No | Continue |
| `1` | `3` | No (`1 <= 2`) | `max(2, 1 + 3) = 4` | Yes (`4 >= 4`) | Return `true` |

**Trace 2 — Example 2: `nums = [3, 2, 1, 0, 4]`** (`lastIndex = 4`)

| `i` | `nums[i]` | `i > farthest`? | `farthest = max(farthest, i + nums[i])` | `farthest >= 4`? | Result |
| :---: | :---: | :---: | :---: | :---: | :--- |
| `0` | `3` | No (`0 <= 0`) | `max(0, 0 + 3) = 3` | No | Continue |
| `1` | `2` | No (`1 <= 3`) | `max(3, 1 + 2) = 3` | No | Continue |
| `2` | `1` | No (`2 <= 3`) | `max(3, 2 + 1) = 3` | No | Continue |
| `3` | `0` | No (`3 <= 3`) | `max(3, 3 + 0) = 3` | No | Continue |
| `4` | `4` | Yes (`4 > 3`) | — | — | Return `false` |

In Example 2, index `3` has value `0` and none of indices `0, 1, 2` can jump past index `3`, so `farthest` stalls at `3`.

## G. Visual Explanation

```mermaid
flowchart TD
    A["Start: farthest = 0, i = 0"] --> B{"i > farthest?"}
    B -- "Yes" --> C["Return false"]
    B -- "No" --> D["farthest = max(farthest, i + nums[i])"]
    D --> E{"farthest >= n - 1?"}
    E -- "Yes" --> F["Return true"]
    E -- "No" --> G["i = i + 1"]
    G --> H{"i < n?"}
    H -- "Yes" --> B
    H -- "No" --> F
```

The greedy check runs in one pass: every index either stops the algorithm because it lies beyond `farthest` (`false`), pushes `farthest` past the goal (`true`), or extends the reachable prefix.

## H. C++ Solution

```cpp
/*
 * Problem: 55. Jump Game
 * Difficulty: Medium
 * Primary Topic: Greedy
 * Approach: Single pass maintaining the farthest reachable index
 * Time Complexity: O(n)
 * Space Complexity: O(1)
 * Link: https://leetcode.com/problems/jump-game/
 */

class Solution {
public:
    bool canJump(vector<int>& nums) {
        int farthest = 0;

        for (int i = 0; i < nums.size(); i++) {
            if (i > farthest)
                return false;

            farthest = max(farthest, i + nums[i]);

            if (farthest >= nums.size() - 1)
                return true;
        }

        return true;
    }
};
```

**Line-by-line breakdown:**

- `int farthest = 0;`: Initially only index `0` is known to be reachable.
- `if (i > farthest) return false;`: If the current index is beyond our maximum reach, there is an impassable gap (caused by one or more `0`s), so return `false`.
- `farthest = max(farthest, i + nums[i]);`: Update the farthest index reachable from anywhere in `[0..i]`.
- `if (farthest >= nums.size() - 1) return true;`: Early exit as soon as the last index falls inside our reachable range (safe from unsigned underflow since `nums.length >= 1`).
- `return true;`: Fallback return (handles completion if loop finishes without returning `false`).

## I. Complexity Analysis

- **Time Complexity: `O(n)`**
  The loop visits each element at most once and often terminates early once `farthest >= n - 1` or `i > farthest`.
- **Space Complexity: `O(1)`**
  Only a single integer `farthest` and the loop index `i` are allocated.

## J. Key Learnings

- **Main DSA concept:** Greedy frontier tracking (reachable interval maintenance).
- **Key observation:** Reachability from index `0` is always a continuous prefix `[0, farthest]`. You never need to backtrack.
- **Common mistakes:**
  - Checking `nums[i] == 0` alone and immediately returning `false` (you might be able to jump *over* the `0` from an earlier index, or the `0` might be at the last index itself!).
  - Comparing `farthest >= nums.size() - 1` when a container could be empty (safe here because `1 <= nums.length`, though using signed `int n = nums.size()` is safer in general).
- **When to reuse this pattern:** Anytime movement lets you reach any index in `[i, i + k]` and you only need to know if a target index is reachable.
- **Similar problems:**
  - [Jump Game II](https://leetcode.com/problems/jump-game-ii/) (Medium)
  - [Jump Game III](https://leetcode.com/problems/jump-game-iii/) (Medium)
  - [Jump Game VII](https://leetcode.com/problems/jump-game-vii/) (Medium)
  - [Jump Game VIII](https://leetcode.com/problems/jump-game-viii/) (Medium)
