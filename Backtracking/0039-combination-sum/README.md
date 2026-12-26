# 39. Combination Sum

## A. Problem Overview

- **Problem #:** 39
- **Title:** Combination Sum
- **Difficulty:** Medium
- **Topics & Patterns:** Array, Backtracking
- **LeetCode URL:** [https://leetcode.com/problems/combination-sum/](https://leetcode.com/problems/combination-sum/)
- **C++ Solution File:** [0039-combination-sum.cpp](./0039-combination-sum.cpp)

## B. Understand the Problem

- **What is given?** An array `candidates` of **distinct** positive integers and an integer `target`.
- **What to find?** All **unique combinations** of numbers from `candidates` that sum exactly to `target`.
- **Conditions:**
  - You may reuse the **same** candidate an unlimited number of times.
  - Two combinations are considered the same if they have the same frequency of every number (order inside a combination does not matter, e.g. `[2, 3]` and `[3, 2]` are duplicates).
  - Return combinations in any order.
- **Constraints:**
  - `1 <= candidates.length <= 30`
  - `2 <= candidates[i] <= 40`
  - All elements of `candidates` are distinct.
  - `1 <= target <= 40`
  - Test cases guarantee fewer than 150 unique combinations exist.
- **Expected output:** `vector<vector<int>>` containing every unique valid combination.

## C. Examples

### Example 1

```text
Input: candidates = [2,3,6,7], target = 7
Output: [[2,2,3],[7]]
Explanation:
2 and 3 are candidates, and 2 + 2 + 3 = 7. Note that 2 can be used multiple times.
7 is a candidate, and 7 = 7.
These are the only two combinations.
```

### Example 2

```text
Input: candidates = [2,3,5], target = 8
Output: [[2,2,2,2],[2,3,3],[3,5]]
```

Explanation: `2+2+2+2 = 8`, `2+3+3 = 8`, and `3+5 = 8`. All three use distinct multisets of numbers from `[2, 3, 5]`.

### Example 3

```text
Input: candidates = [2], target = 1
Output: []
```

Explanation: The smallest candidate `2` is already larger than `target = 1`, so no combination can sum to `1`.

## D. Brute Force Approach

Without ordering or pruning, you could recursively try picking **any** candidate from index `0` to `n - 1` at each step while `sum < target`, then sort each found list and insert into a set to remove duplicates like `[2, 3, 2]` vs `[2, 2, 3]`.

- **Time Complexity:** Much larger than necessary because every permutation of a valid combination is explored and deduplicated with sorting/hashing.
- **Space Complexity:** Extra space for the deduplication set plus recursion depth `O(T / M)`.
- **Why optimization is needed:** Enforcing a non-decreasing starting index `i >= index` prevents permutation duplicates by construction, and sorting lets us stop the loop early as soon as `candidates[i] > target`.

## E. Optimized Approach

The solution uses **Backtracking on a sorted array with reuse and early pruning**:

1. **Sort `candidates` ascending.** This allows an instant `break` whenever `candidates[i] > target` because every subsequent element is also too large.
2. **Track a start `index`:** At each recursive call, loop `i` from `index` to `candidates.size() - 1`. This guarantees we only choose elements in non-decreasing index order, eliminating duplicate combinations like `[2, 3, 2]` and `[3, 2, 2]`.
3. **Allow unlimited reuse:** When picking `candidates[i]`, recurse with **`i`** (NOT `i + 1`) so the same number can be picked again.
4. **Shrink the remaining `target`:** Pass `target - candidates[i]` down. When `target == 0`, push `curr` into `ans` and return.
5. **Backtrack:** Call `curr.pop_back()` after the recursive call returns to restore state for the next candidate.

- **Data structures:** `curr` (current combination path) and `ans` (collected valid combinations).
- **Beginner intuition:** Think of making change using sorted coins. Once you move past the `2` coin to the `3` coin, you never go back to pick a `2` again — that way every combination is built in sorted order and counted exactly once.

## F. Step-by-Step Dry Run

Input: `candidates = [2, 3, 6, 7]` (already sorted), `target = 7`.

| Step | Action | `index` | `i` | Remaining `target` | `curr` | Notes |
| ---: | :--- | :---: | :---: | :---: | :--- | :--- |
| 1 | Pick `2` | 0 | 0 | 5 | `[2]` | Recurse with `i = 0` (reuse allowed) |
| 2 | Pick `2` | 0 | 0 | 3 | `[2, 2]` | Recurse with `i = 0` |
| 3 | Pick `2` | 0 | 0 | 1 | `[2, 2, 2]` | Recurse with `i = 0` |
| 4 | Prune | 0 | 0 | 1 | `[2, 2, 2]` | `candidates[0] = 2 > 1` -> `break` |
| 5 | Undo `2` | — | — | 3 | `[2, 2]` | Back to loop at `i = 1` |
| 6 | Pick `3` | 0 | 1 | 0 | `[2, 2, 3]` | `target == 0` -> **save `[2, 2, 3]`** |
| 7 | Undo `3` | — | — | 3 | `[2, 2]` | Next `i = 2` |
| 8 | Prune | 0 | 2 | 3 | `[2, 2]` | `candidates[2] = 6 > 3` -> `break` |
| 9 | Undo `2` | — | — | 5 | `[2]` | Next `i = 1` |
| 10 | Pick `3` | 0 | 1 | 2 | `[2, 3]` | Recurse with `i = 1` |
| 11 | Prune | 1 | 1 | 2 | `[2, 3]` | `candidates[1] = 3 > 2` -> `break` |
| 12 | Undo `3` | — | — | 5 | `[2]` | `6 > 5` -> `break`, undo `2` |
| 13 | Pick `3` | 0 | 1 | 4 | `[3]` | Recurse with `i = 1` |
| 14 | Pick `3` | 1 | 1 | 1 | `[3, 3]` | `3 > 1` -> `break`, undo `3` |
| 15 | Prune | 1 | 2 | 4 | `[3]` | `6 > 4` -> `break`, undo `3` |
| 16 | Pick `6` | 0 | 2 | 1 | `[6]` | `6 > 1` -> `break`, undo `6` |
| 17 | Pick `7` | 0 | 3 | 0 | `[7]` | `target == 0` -> **save `[7]`** |
| 18 | Undo `7` | — | — | 7 | `[]` | Loop ends |

Final output: `[[2, 2, 3], [7]]`.

## G. Visual Explanation

```mermaid
flowchart TD
    R["start: curr=[], target=7, idx=0"] --> A["pick 2: curr=[2], t=5"]
    R --> B["pick 3: curr=[3], t=4"]
    R --> C["pick 6: curr=[6], t=1"]
    R --> D["pick 7: curr=[7], t=0 (FOUND)"]
    A --> A1["pick 2: curr=[2,2], t=3"]
    A --> A2["pick 3: curr=[2,3], t=2"]
    A1 --> A1a["pick 2: curr=[2,2,2], t=1 (prune)"]
    A1 --> A1b["pick 3: curr=[2,2,3], t=0 (FOUND)"]
    A2 --> A2a["3 > 2 (break)"]
    B --> B1["pick 3: curr=[3,3], t=1 (prune)"]
    C --> C1["6 > 1 (break)"]
```

Sorting lets every branch stop as soon as the next candidate exceeds the remaining `target`. Passing `i` instead of `i + 1` allows reusing `2` in `[2, 2, 3]`, while never stepping backwards avoids duplicate permutations like `[3, 2, 2]`.

## H. C++ Solution

```cpp
/*
 * Problem: 39. Combination Sum
 * Difficulty: Medium
 * Primary Topic: Backtracking
 * Approach: Sort candidates and backtrack allowing element reuse with pruning
 * Time Complexity: O(2^(t/m))
 * Space Complexity: O(t/m)
 * Link: https://leetcode.com/problems/combination-sum/
 */

class Solution {
public:
    vector<vector<int>> ans;

    void solve(vector<int>& candidates, int target, int index, vector<int>& curr) {
        if (target == 0) {
            ans.push_back(curr);
            return;
        }

        for (int i = index; i < candidates.size(); i++) {
            if (candidates[i] > target) break;

            curr.push_back(candidates[i]);

            solve(candidates, target - candidates[i], i, curr);

            curr.pop_back();
        }
    }

    vector<vector<int>> combinationSum(vector<int>& candidates, int target) {
        sort(candidates.begin(), candidates.end());

        vector<int> curr;
        solve(candidates, target, 0, curr);

        return ans;
    }
};
```

### Code Breakdown

- **`sort(candidates.begin(), candidates.end())`:** Orders numbers ascending so `if (candidates[i] > target) break;` safely skips all remaining elements too.
- **`if (target == 0)`:** Base case — current combination sums to the original target, so append `curr` to `ans`.
- **`solve(candidates, target - candidates[i], i, curr)`:** Passing `i` allows reusing `candidates[i]`, while keeping `i >= index` prevents revisiting earlier elements.
- **`curr.pop_back()`:** Restores `curr` before testing the next candidate in the loop.
- **Note on member state:** `ans` is a class member variable that is not cleared inside `combinationSum`. LeetCode creates a fresh `Solution` per test case so this passes, but calling `combinationSum` multiple times on the same instance would append to previous results. Adding `ans.clear();` (or making `ans` local) avoids that pitfall.

## I. Complexity Analysis

Let `N = candidates.length`, `T = target`, and `M = min(candidates)`.

- **Time Complexity:** File header lists `O(2^(T/M))` as a rough intuition, while a tighter general worst-case upper bound for an `N`-ary recursion tree of maximum depth `T / M` is `O(N^(T/M + 1))` (with copying each valid combination taking up to `O(T/M)`). Sorting takes `O(N log N)`. In practice, sorting + `break` pruning keeps execution well within constraints because fewer than 150 solutions exist.
- **Space Complexity:** `O(T / M)` auxiliary space.
  - Both the recursion stack and `curr` reach maximum length `T / M` (using the smallest candidate repeatedly). Output storage `ans` is excluded as standard.

## J. Key Learnings

- **Main DSA concept:** Unbounded combination backtracking (pick/reuse with non-decreasing index order).
- **Key observation:** Passing `i` instead of `i + 1` enables unlimited reuse while still preventing permutation duplicates.
- **Common mistakes:**
  - Passing `0` instead of `i` in the recursive call, which produces duplicate permutations like `[2, 3]` and `[3, 2]`.
  - Using `continue` instead of `break` after sorting (correct, but misses the early-exit speedup).
  - Forgetting to reset a class-level `ans` vector if reusing a `Solution` object.
- **When to reuse this pattern:** Generating multisets, coin-change combinations, or target-sum searches where elements can be reused without order mattering.
- **Similar problems:**
  - [Letter Combinations of a Phone Number](https://leetcode.com/problems/letter-combinations-of-a-phone-number/) (Medium)
  - [Combination Sum II](https://leetcode.com/problems/combination-sum-ii/) (Medium)
  - [Combinations](https://leetcode.com/problems/combinations/) (Medium)
  - [Combination Sum III](https://leetcode.com/problems/combination-sum-iii/) (Medium)
