## A. Problem Overview

| Field | Details |
| :--- | :--- |
| **Problem Number** | 2086 |
| **Title** | Minimum Number of Food Buckets to Feed the Hamsters |
| **Difficulty** | Medium |
| **Topics & Patterns** | String, Dynamic Programming, Greedy |
| **LeetCode URL** | [Minimum Number of Food Buckets to Feed the Hamsters](https://leetcode.com/problems/minimum-number-of-food-buckets-to-feed-the-hamsters/) |
| **C++ Solution** | [2086-minimum-number-of-food-buckets-to-feed-the-hamsters.cpp](./2086-minimum-number-of-food-buckets-to-feed-the-hamsters.cpp) |

## B. Understand the Problem

- **What is given?** A 0-indexed string `hamsters` made of `'H'` (hamster) and `'.'` (empty spot).
- **What to find?** The **minimum number of food buckets** to place at empty `'.'` spots so that **every hamster** has at least one bucket immediately adjacent to it (either at `i - 1` or at `i + 1`).
- **Conditions:** Buckets can only be placed on empty `'.'` spots. If any hamster cannot be fed, return `-1`.
- **Expected output:** Minimum bucket count, or `-1` if impossible.

## C. Examples

Official examples from LeetCode:

**Example 1:**

```
Input: hamsters = "H..H"
Output: 2
Explanation: We place two food buckets at indices 1 and 2.
It can be shown that if we place only one food bucket, one of the hamsters will not be fed.
```

**Example 2:**

```
Input: hamsters = ".H.H."
Output: 1
Explanation: We place one food bucket at index 2.
```

**Example 3:**

```
Input: hamsters = ".HHH."
Output: -1
Explanation: If we place a food bucket at every empty index as shown, the hamster at index 2 will not be able to eat.
```

**Constraints:**

- `1 <= hamsters.length <= 10^(5)`
- `hamsters[i]` is either `'H'` or `'.'`.

## D. Brute Force Approach

1. For each empty index `'.'`, try either placing a bucket or leaving it empty (or try DP over `(index, prev_is_bucket, prev_hamster_needs_feed)`).
2. Check if all hamsters end up fed, and return the minimum bucket count.
3. **Complexity:** Backtracking over all empty spots takes `O(2^n)` time. DP solves it in `O(n)` time and `O(n)` (or `O(1)`) state space, but requires extra transitions.
4. **Why optimization is needed:** A simple left-to-right greedy choice is both simpler and optimal in a single `O(n)` pass.

## E. Optimized Approach

- **Main observation:** When scanning **left to right**, every hamster to the left of `i` is already fed. So when we encounter an unfed hamster at index `i`:
  1. **Already fed?** If `i > 0 && hamsters[i - 1] == 'B'`, this hamster already shares the bucket to its left — do nothing!
  2. **Prefer placing the bucket on the RIGHT (`i + 1`)!**
     Why? A bucket at `i - 1` only helps the current hamster (since all earlier hamsters are already fed). A bucket at `i + 1` feeds the current hamster **and** has a chance to also feed a future hamster at `i + 2` (just like `".H.H."` -> `".HBH."`!).
  3. **Fallback to LEFT (`i - 1`):** If `i + 1` is out of bounds or occupied by `'H'`, try placing a bucket at `i - 1` if it is `'.'`.
  4. **Otherwise impossible:** If neither side has an empty spot (e.g. `"H"`, `"HH"` at start/end, or `"HHH"` in the middle), return `-1`.
- **Implementation note:** The solution marks placed buckets directly as `'B'` in the local copy `hamsters` (passed by value in C++). That makes the "already fed" check super readable and avoids an extra array or manual index jumping.
- **Beginner intuition:** Always put a shared water bottle *ahead* of you on the trail if you can — the person behind you already drank, so placing it ahead gives the next hiker a chance to share it too!

## F. Step-by-Step Dry Run

**Trace 1 — Example 1: `hamsters = "H..H"`**

| `i` | `hamsters[i]` | Left is `'B'`? | Right is `'.'`? | Left is `'.'`? | Action | String after step | `ans` |
| :---: | :---: | :---: | :---: | :---: | :--- | :---: | :---: |
| `0` | `'H'` | No (`i == 0`) | Yes (`[1]=='.'`) | — | Place `'B'` at `1` | `"HB.H"` | `1` |
| `1` | `'B'` | — | — | — | Skip (`!= 'H'`) | `"HB.H"` | `1` |
| `2` | `'.'` | — | — | — | Skip (`!= 'H'`) | `"HB.H"` | `1` |
| `3` | `'H'` | No (`[2]=='.'`) | No (`i+1 == 4`) | Yes (`[2]=='.'`) | Place `'B'` at `2` | `"HBBH"` | `2` |

Returns **`2`**.

**Trace 2 — Example 2: `hamsters = ".H.H."`**

| `i` | `hamsters[i]` | Action | String after step | `ans` |
| :---: | :---: | :--- | :---: | :---: |
| `0` | `'.'` | Skip | `".H.H."` | `0` |
| `1` | `'H'` | Not fed; right `[2]=='.'` -> place `'B'` at `2` | `".HBH."` | `1` |
| `2` | `'B'` | Skip | `".HBH."` | `1` |
| `3` | `'H'` | Left `[2]=='B'` -> already fed, skip! | `".HBH."` | `1` |
| `4` | `'.'` | Skip | `".HBH."` | `1` |

Returns **`1`**.

**Trace 3 — Example 3: `hamsters = ".HHH."`**
- `i = 1 ('H')`: right is `'H'`, left is `'.'` -> place `'B'` at `0`, `ans = 1` (`"BHHH."`).
- `i = 2 ('H')`: left is `'H'`, right is `'H'` -> no spot available -> returns **`-1`**.

## G. Visual Explanation

```mermaid
flowchart TD
    A["Loop i from 0 to n - 1"] --> B{"hamsters[i] == 'H'?"}
    B -- "No" --> A
    B -- "Yes" --> C{"i > 0 and hamsters[i - 1] == 'B'?"}
    C -- "Yes (already fed)" --> A
    C -- "No" --> D{"i + 1 < n and hamsters[i + 1] == '.'?"}
    D -- "Yes" --> E["Place 'B' at i + 1, ans++"]
    D -- "No" --> F{"i > 0 and hamsters[i - 1] == '.'?"}
    F -- "Yes" --> G["Place 'B' at i - 1, ans++"]
    F -- "No" --> H["Return -1"]
    E --> A
    G --> A
```

Because we always prefer placing a bucket at `i + 1` before falling back to `i - 1`, every single bucket achieves maximum sharing with hamsters further to the right.

## H. C++ Solution

```cpp
/*
 * Problem: 2086. Minimum Number of Food Buckets to Feed the Hamsters
 * Difficulty: Medium
 * Primary Topic: Greedy
 * Approach: Place bucket on right of hamster when available, else left
 * Time Complexity: O(n)
 * Space Complexity: O(1)
 * Link: https://leetcode.com/problems/minimum-number-of-food-buckets-to-feed-the-hamsters/
 */

class Solution {
public:
    int minimumBuckets(string hamsters) {
        int n = hamsters.size();
        int ans = 0;

        for (int i = 0; i < n; i++) {
            if (hamsters[i] != 'H') continue;

            if (i > 0 && hamsters[i - 1] == 'B')
                continue;

            if (i + 1 < n && hamsters[i + 1] == '.') {
                hamsters[i + 1] = 'B';
                ans++;
            }
            else if (i > 0 && hamsters[i - 1] == '.') {
                hamsters[i - 1] = 'B';
                ans++;
            }
            else {
                return -1;
            }
        }

        return ans;
    }
};
```

**Line-by-line breakdown:**

- `if (hamsters[i] != 'H') continue;`: Ignores empty spots `'.'` and already-placed buckets `'B'`.
- `if (i > 0 && hamsters[i - 1] == 'B') continue;`: Skips hamsters already fed by a bucket placed for an earlier hamster (the `"H.H"` sharing pattern).
- `if (i + 1 < n && hamsters[i + 1] == '.')`: Greedy first choice — place `'B'` on the right so it might also feed `hamsters[i + 2]`.
- `else if (i > 0 && hamsters[i - 1] == '.')`: Fallback when right is blocked or at the end of the string.
- `else return -1;`: Hamster is completely boxed in by walls/other hamsters and can never be fed.

## I. Complexity Analysis

- **Time Complexity: `O(n)`**
  We scan the string exactly once from left to right with `O(1)` work per index.
- **Space Complexity: `O(1)` auxiliary**
  No extra data structures are allocated; buckets are marked directly in the function's local pass-by-value `string hamsters` parameter (the caller's string is not mutated, and only `n` and `ans` are extra variables).

## J. Key Learnings

- **Main DSA concept:** Left-to-right greedy placement to maximize coverage sharing.
- **Key observation:** When processing left-to-right, placing a resource on the **right** (`i + 1`) always weakly dominates placing it on the left (`i - 1`) because the left side is already satisfied.
- **Common mistakes:**
  - Checking `left` before `right` — fails on `".H.H."` by placing buckets at indices `0` and `2` (or `0` and `4`), giving `2` instead of `1`!
  - Forgetting to handle edge hamsters at index `0` and `n - 1` (`"H"` -> `-1`).
- **When to reuse this pattern:** Streetlamp / sensor / bucket coverage along a 1D strip where each placed item covers adjacent positions (e.g., placing minimum lights/guard towers).
- **Similar problems:**
  - [Maximum Number of People That Can Be Caught in Tag](https://leetcode.com/problems/maximum-number-of-people-that-can-be-caught-in-tag/) (Medium)
  - [Brightest Position on Street](https://leetcode.com/problems/brightest-position-on-street/) (Medium)
