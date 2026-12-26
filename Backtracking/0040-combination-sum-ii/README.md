# 40. Combination Sum II

## A. Problem Overview

- **Problem #:** 40
- **Title:** Combination Sum II
- **Difficulty:** Medium
- **Topics & Patterns:** Array, Backtracking
- **LeetCode URL:** [https://leetcode.com/problems/combination-sum-ii/](https://leetcode.com/problems/combination-sum-ii/)
- **C++ Solution File:** [0040-combination-sum-ii.cpp](./0040-combination-sum-ii.cpp)

## B. Understand the Problem

- **What is given?** A collection of integers `candidates` (which **may contain duplicates**) and a positive integer `target`.
- **What to find?** All **unique combinations** of elements from `candidates` that sum to `target`.
- **Conditions:**
  - Each element (position) in `candidates` may be used **at most once** in a combination.
  - The solution set must **not contain duplicate combinations** (even if `candidates` has repeated numbers).
- **Constraints:**
  - `1 <= candidates.length <= 100`
  - `1 <= candidates[i] <= 50`
  - `1 <= target <= 30`
- **Expected output:** `vector<vector<int>>` containing every unique valid combination.

## C. Examples

### Example 1

```text
Input: candidates = [10,1,2,7,6,1,5], target = 8
Output:
[
[1,1,6],
[1,2,5],
[1,7],
[2,6]
]
```

Explanation: There are two `1`s in the input, so `[1, 1, 6]` is valid (uses both indices containing `1`). However, `[1, 7]` only appears once even though either `1` can pair with `7`.

### Example 2

```text
Input: candidates = [2,5,2,1,2], target = 5
Output:
[
[1,2,2],
[5]
]
```

Explanation: Only two unique combinations sum to `5`: picking `1` plus two of the three `2`s, or picking `5` alone.

## D. Brute Force Approach

Generate all `2^n` subsets of `candidates`, check which subsets sum to `target`, sort each matching subset, and insert into a `set` to deduplicate identical combinations.

- **Time Complexity:** `O(n * 2^n * log(number of solutions))` — wastes huge time exploring identical branches from duplicate values and branches whose sum already exceeds `target`.
- **Space Complexity:** Extra memory for storing duplicate subsets inside a `set`.
- **Why optimization is needed:** Sorting plus skipping repeated values at the same recursion level eliminates duplicate combinations directly during search, and `candidates[i] > target` stops hopeless branches immediately.

## E. Optimized Approach

Compare directly with [Combination Sum (#39)](../0039-combination-sum/README.md) — only two lines change:

1. **Sort `candidates` ascending.** Identical numbers become adjacent, and pruning with `break` becomes valid.
2. **Use each element at most once:** Recurse with **`i + 1`** instead of `i`.
3. **Skip same-level duplicates:** `if (i > index && candidates[i] == candidates[i - 1]) continue;`
   - Notice the subtle condition **`i > index`** (NOT `i > 0`!).
   - When `i == index`, this is the **first time** this value is chosen at the current recursion depth — **allowed** (so `[1, 2, 2]` can pick the first `2` at depth 1 and the second `2` at depth 2!).
   - When `i > index` and `candidates[i] == candidates[i - 1]`, we already started a branch with this exact value at the **same depth** and finished exploring it — **skip** to avoid duplicate combinations!
4. **Early stop:** `if (candidates[i] > target) break;` stops scanning larger numbers immediately.

- **Beginner intuition:** Think of duplicate values as interchangeable tiles at the same slot. Putting tile `#2` (value `2`) into slot 2 after you already tried tile `#1` (value `2`) in slot 2 will only produce the exact same combinations all over again. Putting tile `#2` into slot 3 *after* tile `#1` is in slot 2 is fine — that gives `[..., 2, 2]`.

## F. Step-by-Step Dry Run

Tracing **Example 2**: `candidates = [2, 5, 2, 1, 2]`, `target = 5`.
After sorting: `candidates = [1, 2, 2, 2, 5]`.

| Step | Action | `index` | `i` | `target` | `curr` | Reason |
| ---: | :--- | :---: | :---: | :---: | :--- | :--- |
| 1 | Pick `1` | 0 | 0 | 4 | `[1]` | Recurse with `i + 1 = 1` |
| 2 | Pick `2` | 1 | 1 | 2 | `[1, 2]` | First `2` at depth 1 (`i == index`) |
| 3 | Pick `2` | 2 | 2 | 0 | `[1, 2, 2]` | First `2` at depth 2 -> **save `[1, 2, 2]`** |
| 4 | Undo `2` | — | — | 2 | `[1, 2]` | Loop moves to `i = 3` |
| 5 | Skip dup | 2 | 3 | 2 | `[1, 2]` | `3 > 2 && 2 == 2` -> `continue` |
| 6 | Prune | 2 | 4 | 2 | `[1, 2]` | `5 > 2` -> `break` |
| 7 | Undo `2` | — | — | 4 | `[1]` | Loop moves to `i = 2` |
| 8 | Skip dup | 1 | 2 | 4 | `[1]` | `2 > 1 && 2 == 2` -> `continue` |
| 9 | Skip dup | 1 | 3 | 4 | `[1]` | `3 > 1 && 2 == 2` -> `continue` |
| 10 | Prune | 1 | 4 | 4 | `[1]` | `5 > 4` -> `break` |
| 11 | Undo `1` | — | — | 5 | `[]` | Loop moves to `i = 1` |
| 12 | Pick `2` | 0 | 1 | 3 | `[2]` | Recurse with `i + 1 = 2` |
| 13 | Pick `2` | 2 | 2 | 1 | `[2, 2]` | Next `i = 3`: `2 > 1` -> `break`, undo |
| 14 | Skip dup | 2 | 3 | 3 | `[2]` | `3 > 2 && 2 == 2` -> `continue` |
| 15 | Prune | 2 | 4 | 3 | `[2]` | `5 > 3` -> `break`, undo `2` |
| 16 | Skip dup | 0 | 2 | 5 | `[]` | `2 > 0 && 2 == 2` -> `continue` |
| 17 | Skip dup | 0 | 3 | 5 | `[]` | `3 > 0 && 2 == 2` -> `continue` |
| 18 | Pick `5` | 0 | 4 | 0 | `[5]` | `target == 0` -> **save `[5]`** |
| 19 | Undo `5` | — | — | 5 | `[]` | Done |

Final output: `[[1, 2, 2], [5]]`.

## G. Visual Explanation

```mermaid
flowchart TD
    R["start: sorted [1,2,2,2,5], t=5, idx=0"] --> A["i=0 pick 1: curr=[1], t=4"]
    R --> B["i=1 pick 2: curr=[2], t=3"]
    R --> C["i=2,3 skip dup 2 (i > idx)"]
    R --> D["i=4 pick 5: curr=[5], t=0 (FOUND)"]
    A --> A1["i=1 pick 2: curr=[1,2], t=2"]
    A --> A2["i=2,3 skip dup 2 (i > idx)"]
    A --> A3["i=4: 5 > 4 (break)"]
    A1 --> A1a["i=2 pick 2: curr=[1,2,2], t=0 (FOUND)"]
    A1 --> A1b["i=3 skip dup 2"]
    A1 --> A1c["i=4: 5 > 2 (break)"]
    B --> B1["i=2 pick 2: curr=[2,2], t=1 (prune)"]
    B --> B2["i=3 skip dup 2"]
```

Notice how `i = 2` (value `2`) is **allowed** inside `[1, 2]` (where `index = 2`, so `i == index`) to produce `[1, 2, 2]`, but **skipped** at depth 0 and depth 1 (where `i > index`) because an identical sibling branch already ran.

## H. C++ Solution

```cpp
/*
 * Problem: 40. Combination Sum II
 * Difficulty: Medium
 * Primary Topic: Backtracking
 * Approach: Sort candidates and backtrack skipping same-level duplicates
 * Time Complexity: O(2^n)
 * Space Complexity: O(n)
 * Link: https://leetcode.com/problems/combination-sum-ii/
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
            if (i > index && candidates[i] == candidates[i - 1])
                continue;

            if (candidates[i] > target)
                break;

            curr.push_back(candidates[i]);

            solve(candidates, target - candidates[i], i + 1, curr);

            curr.pop_back();
        }
    }

    vector<vector<int>> combinationSum2(vector<int>& candidates, int target) {
        sort(candidates.begin(), candidates.end());

        vector<int> curr;
        solve(candidates, target, 0, curr);

        return ans;
    }
};
```

### Code Breakdown

- **`sort(candidates.begin(), candidates.end())`:** Groups duplicates side by side and enables early termination.
- **`if (i > index && candidates[i] == candidates[i - 1]) continue;`:** Skips duplicate values **only horizontally** (same recursion level), never vertically (deeper levels).
- **`if (candidates[i] > target) break;`:** Stops exploring remaining larger candidates immediately.
- **`solve(candidates, target - candidates[i], i + 1, curr)`:** Advances to `i + 1` so each array element is used at most once.
- **Note on member state:** `ans` is a class member variable that is not cleared inside `combinationSum2`. Safe on LeetCode (fresh object per test case), but call `ans.clear();` if reusing the same `Solution` instance.

## I. Complexity Analysis

- **Time Complexity:** `O(2^n)` subsets explored in the worst case (file header states `O(2^n)`; including copying each valid combination of length up to `n`, the strict worst-case bound is `O(n * 2^n)`). Sorting takes `O(n log n)`, which is dominated by the backtracking search.
- **Space Complexity:** `O(n)` auxiliary space.
  - Both `curr` and the recursion call stack can grow to at most length `n` (excluding the output array `ans`).

## J. Key Learnings

- **Main DSA concept:** Combination backtracking with duplicate pruning on sorted input.
- **Key observation:** The distinction between `i > index` (skip duplicate **sibling** branches) vs `i > 0` (wrongly blocks using equal elements at **deeper** levels like `[1, 2, 2]`).
- **Common mistakes:**
  - Writing `i > 0` instead of `i > index`.
  - Passing `i` instead of `i + 1` (accidentally reusing the same index).
  - Checking `candidates[i] > target` before checking duplicates (both work, though breaking early is already fastest).
  - Forgetting to clear class-level `ans` across repeated invocations.
- **When to reuse this pattern:** Subsets II, Combination Sum II, or any "each element used once, input has duplicates, output must have unique combinations/subsets" problem.
- **Similar problems:**
  - [Combination Sum](https://leetcode.com/problems/combination-sum/) (Medium)
