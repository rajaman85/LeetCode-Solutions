# 473. Matchsticks to Square

## A. Problem Overview

- **Problem #:** 473
- **Title:** Matchsticks to Square
- **Difficulty:** Medium
- **Topics & Patterns:** Array, Dynamic Programming, Backtracking, Bit Manipulation, Bitmask
- **LeetCode URL:** [https://leetcode.com/problems/matchsticks-to-square/](https://leetcode.com/problems/matchsticks-to-square/)
- **C++ Solution File:** [0473-matchsticks-to-square.cpp](./0473-matchsticks-to-square.cpp)

## B. Understand the Problem

- **What is given?** An integer array `matchsticks` where `matchsticks[i]` is the length of the `i`-th stick.
- **What to find?** Return `true` if **all** matchsticks can be placed end-to-end to form **one square** (4 sides of equal total length), or `false` otherwise.
- **Conditions:**
  - Do **not** break any stick.
  - Every stick must be used **exactly once**.
  - Multiple sticks may be combined to make one side.
- **Constraints:**
  - `1 <= matchsticks.length <= 15`
  - `1 <= matchsticks[i] <= 10^(8)`
- **Expected output:** `bool` (`true` or `false`).

## C. Examples

### Example 1

```text
Input: matchsticks = [1,1,2,2,2]
Output: true
Explanation: You can form a square with length 2, one side of the square came two sticks with length 1.
```

Explanation: Total length is `8`, so each side must sum to `8 / 4 = 2`. Partition: `[2], [2], [2], [1, 1]`.

### Example 2

```text
Input: matchsticks = [3,3,3,3,4]
Output: false
Explanation: You cannot find a way to form a square with all the matchsticks.
```

Explanation: Total length is `16`, target side is `4`. Even though `16 % 4 == 0`, placing `4` leaves four `3`s that cannot be grouped into three sides of length `4`.

## D. Brute Force Approach

Assign every stick independently to one of the 4 sides (`4^n` assignments) without sorting, overflow checks, or symmetry pruning, and verify at the leaf whether all 4 sides are equal.

- **Time Complexity:** `O(4^n)` with huge constant factor — times out easily at `n = 15` (`4^15 ≈ 1.07 billion`).
- **Space Complexity:** `O(n)` recursion depth.
- **Why optimization is needed:** Checking divisibility by 4, trying the longest sticks first, and pruning symmetric empty sides dramatically collapse the search tree.

## E. Optimized Approach

The solution uses **Descending Backtracking with Feasibility & Symmetry Pruning** (notice it is the exact `k = 4` special case of [Partition to K Equal Sum Subsets (#698)](../0698-partition-to-k-equal-sum-subsets/README.md)!):

1. **Quick impossibility checks:**
   - If `sum % 4 != 0`, return `false`.
   - Set `target = sum / 4`.
   - **Sort descending** (`matchsticks.rbegin(), matchsticks.rend()`). Trying the longest sticks first causes impossible placements to exceed `target` right near the root instead of deep in the tree!
   - If `matchsticks[0] > target`, return `false` immediately.
2. **DFS assigning `matchsticks[index]` to one of 4 sides (`sides[0..3]`):**
   - Only place on side `i` if `sides[i] + matchsticks[index] <= target`.
   - Recurse to `index + 1`. If it returns `true`, propagate `true` immediately!
   - Backtrack by subtracting `matchsticks[index]`.
3. **Zero-side symmetry pruning (`if (sides[i] == 0) break;`):**
   - All empty sides are completely identical! If putting the current stick into an **empty** side `i` failed to produce a square, trying it in another empty side `j > i` is guaranteed to fail in the exact same way — so `break` immediately!
4. **Base case:** When `index == matchsticks.size()`, every stick fit inside its side without exceeding `target`. Because `sum == 4 * target`, all 4 sides are guaranteed to equal `target` — return `true`!

- **Beginner intuition:** Pack the biggest furniture into the 4 moving boxes first. If a huge item doesn't fit in the first empty box with the remaining items, it definitely won't fit in another identical empty box.
- **Stronger pruning & textbook alternatives:** Adding `if (i > 0 && sides[i] == sides[i - 1])` (or checking all previous sides `j < i` for equal sums) skips duplicate non-zero side sums too. Bitmask DP achieves `O(n * 2^n)` worst-case time (`15 * 32,768` states).

## F. Step-by-Step Dry Run

Tracing **Example 1**: `matchsticks = [1, 1, 2, 2, 2]`.
- `sum = 8`, `8 % 4 == 0`, `target = 2`.
- Sorted descending: `[2, 2, 2, 1, 1]`. `matchsticks[0] = 2 <= 2` (OK).

| Step | `index` | Stick | Side Tried | `sides[i] + stick <= 2`? | `sides` After |
| ---: | :---: | :---: | :---: | :---: | :--- |
| 1 | 0 | `2` | `0` | `0 + 2 <= 2` (Yes) | `[2, 0, 0, 0]` |
| 2 | 1 | `2` | `0` (skip), `1` | `0 + 2 <= 2` (Yes) | `[2, 2, 0, 0]` |
| 3 | 2 | `2` | `0, 1` (skip), `2` | `0 + 2 <= 2` (Yes) | `[2, 2, 2, 0]` |
| 4 | 3 | `1` | `0, 1, 2` (skip), `3` | `0 + 1 <= 2` (Yes) | `[2, 2, 2, 1]` |
| 5 | 4 | `1` | `0, 1, 2` (skip), `3` | `1 + 1 <= 2` (Yes) | `[2, 2, 2, 2]` |
| 6 | 5 | — | Base case | `index == 5` | **Return `true`!** |

And briefly on **Example 2** (`[3, 3, 3, 3, 4]`, `sum = 16`, `target = 4`, sorted `[4, 3, 3, 3, 3]`):
- Stick `4` goes to side `0` -> `[4, 0, 0, 0]`.
- Sticks `3, 3, 3` go to sides `1, 2, 3` -> `[4, 3, 3, 3]`.
- Final stick `3` fits nowhere (`4+3 > 4`, `3+3 > 4`). Backtracking hits `sides[i] == 0` breaks everywhere -> returns `false`.

## G. Visual Explanation

```mermaid
flowchart TD
    A["sum = accumulate; sum % 4 == 0?"] -->|"No"| F["return false"]
    A -->|"Yes"| B["target = sum / 4; sort descending"]
    B --> C{"matchsticks[0] > target?"}
    C -->|"Yes"| F
    C -->|"No"| D["dfs(index=0, sides=[0,0,0,0])"]
    D --> E{"index == n?"}
    E -->|"Yes"| T["return true (all 4 sides == target)"]
    E -->|"No"| G["For side i = 0..3"]
    G --> H{"sides[i] + stick <= target?"}
    H -->|"Yes"| I["Add stick, recurse index + 1"]
    I -->|"true"| T
    I -->|"false"| J["Subtract stick"]
    H -->|"No"| K{"sides[i] == 0?"}
    J --> K
    K -->|"Yes"| L["break (skip identical empty sides)"]
    K -->|"No"| G
```

Every pruning check (`sum % 4`, descending sort, `sides[i] + stick <= target`, and `sides[i] == 0` break) keeps the search tiny in practice.

## H. C++ Solution

```cpp
/*
 * Problem: 473. Matchsticks to Square
 * Difficulty: Medium
 * Primary Topic: Backtracking
 * Approach: Sort descending and backtrack filling 4 sides with zero-side pruning
 * Time Complexity: O(4^n)
 * Space Complexity: O(n)
 * Link: https://leetcode.com/problems/matchsticks-to-square/
 */

class Solution {
public:
    bool dfs(vector<int>& matchsticks, vector<int>& sides, int index, int target) {
        if (index == matchsticks.size()) {
            return true;
        }

        for (int i = 0; i < 4; i++) {
            if (sides[i] + matchsticks[index] <= target) {
                sides[i] += matchsticks[index];

                if (dfs(matchsticks, sides, index + 1, target))
                    return true;

                sides[i] -= matchsticks[index];
            }

            if (sides[i] == 0)
                break;
        }

        return false;
    }

    bool makesquare(vector<int>& matchsticks) {
        int sum = 0;

        for (int x : matchsticks)
            sum += x;

        if (sum % 4 != 0)
            return false;

        int target = sum / 4;

        sort(matchsticks.rbegin(), matchsticks.rend());

        if (matchsticks[0] > target)
            return false;

        vector<int> sides(4, 0);

        return dfs(matchsticks, sides, 0, target);
    }
};
```

### Code Breakdown

- **`sort(matchsticks.rbegin(), matchsticks.rend())`:** Places longest sticks first so dead ends fail fast.
- **`if (matchsticks[0] > target) return false;`:** Immediately rejects inputs containing a stick longer than one side of the square.
- **`if (sides[i] == 0) break;`:** Crucial symmetry breaker — never try the same stick in two different empty sides.
- **Note on integer range:** `int sum` can reach up to `15 * 10^8 = 1.5 * 10^9`, which fits safely inside a 32-bit signed `int` (`INT_MAX ≈ 2.14 * 10^9`), though using `long long` is a good defensive habit for similar problems with larger bounds.

## I. Complexity Analysis

- **Time Complexity:** `O(4^n)` worst case (`n <= 15`).
  - Each matchstick can be tried in up to 4 sides. Sorting descending plus `sides[i] == 0` pruning reduces actual nodes visited dramatically (and note: skipping equal non-zero side values or using bitmask DP in `O(n * 2^n)` gives stronger worst-case guarantees).
- **Space Complexity:** `O(n)` auxiliary space.
  - The recursion stack reaches depth `n`; `sides` always has fixed size `4` (`O(1)`).

## J. Key Learnings

- **Main DSA concept:** Partition backtracking with greedy descending ordering and symmetry pruning.
- **Key observation:** Sorting **descending** and breaking on `sides[i] == 0` turn a naive `O(4^n)` timeout into a fast accepted solution.
- **Common mistakes:**
  - Sorting **ascending** instead of descending (wastes massive time fitting tiny sticks before hitting a huge stick that doesn't fit!).
  - Omitting `if (sides[i] == 0) break;` (explores `4! = 24x` redundant empty-side permutations).
  - Forgetting to check `sum % 4 != 0` or `matchsticks[0] > target`.
- **When to reuse this pattern:** Partitioning a small array (`n <= 16`) into `k` equal-sum buckets or bin-packing feasibility checks.
- **Similar problems:**
  - [Maximum Rows Covered by Columns](https://leetcode.com/problems/maximum-rows-covered-by-columns/) (Medium)
