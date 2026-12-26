# 47. Permutations II

## A. Problem Overview

- **Problem #:** 47
- **Title:** Permutations II
- **Difficulty:** Medium
- **Topics & Patterns:** Array, Backtracking, Sorting
- **LeetCode URL:** [https://leetcode.com/problems/permutations-ii/](https://leetcode.com/problems/permutations-ii/)
- **C++ Solution File:** [0047-permutations-ii.cpp](./0047-permutations-ii.cpp)

## B. Understand the Problem

- **What is given?** An integer array `nums` that **may contain duplicate values**.
- **What to find?** All possible **unique permutations** of `nums`, in any order.
- **Conditions:**
  - Every element index is used exactly once per permutation.
  - Duplicate orderings (like two identical `[1, 1, 2]` arrays built by swapping the two `1`s) must only appear **once**.
- **Constraints:**
  - `1 <= nums.length <= 8`
  - `-10 <= nums[i] <= 10`
- **Expected output:** `vector<vector<int>>` containing every unique permutation.

## C. Examples

### Example 1

```text
Input: nums = [1,1,2]
Output:
[[1,1,2],
 [1,2,1],
 [2,1,1]]
```

Explanation: With two `1`s and one `2`, there are `3! / 2! = 3` unique permutations instead of `3! = 6`.

### Example 2

```text
Input: nums = [1,2,3]
Output: [[1,2,3],[1,3,2],[2,1,3],[2,3,1],[3,1,2],[3,2,1]]
```

Explanation: All elements are distinct, so all `3! = 6` permutations are unique.

## D. Brute Force Approach

Run standard [Permutations (#46)](../0046-permutations/README.md) ignoring duplicates, then insert all `n!` permutations into a `set<vector<int>>` to remove repeats.

- **Time Complexity:** `O(n * n! * log(n!))` — explores many completely identical subtrees (e.g. for `[1,1,1,1,1,1,1,2]`, explores `8! = 40,320` leaves just to keep `8` answers!).
- **Space Complexity:** `O(n * n!)` extra space for the set.
- **Why optimization is needed:** Sorting `nums` and skipping redundant duplicate branches prunes identical subtrees immediately instead of generating them first.

## E. Optimized Approach

The solution uses **Sorted Backtracking with `used` flags and canonical duplicate skipping**:

1. **Sort `nums` ascending** so identical values are adjacent.
2. Track `used[i]` (`vector<bool>`) to mark which indices are currently placed in `curr`.
3. Inside the loop (`i = 0 .. n - 1`):
   - Skip if `used[i]` is already `true`.
   - **Key pruning line:**
     ```cpp
     if (i > 0 && nums[i] == nums[i - 1] && !used[i - 1])
         continue;
     ```
4. **Why `!used[i - 1]` works (and is so clever!):**
   - Suppose `nums = [1a, 1b, 2]`.
   - If `1a` is **NOT currently used** (`!used[i - 1]`), that means we already finished exploring the branch where `1a` sat in this exact position (or earlier) and popped it back out! Putting `1b` here now would generate the exact same subtree. So **skip `1b`**.
   - If `1a` **IS currently used** (`used[i - 1]` is `true`), `1a` sits earlier in `curr`, so picking `1b` extends `[1a, ...]` with a second `1` — **allowed**!
   - This enforces that identical numbers are always used in **strict left-to-right index order** (`1a` before `1b` before `1c`).

- **Beginner intuition:** Give identical twins name tags `#1` and `#2`. Always require twin `#1` to appear earlier in the line than twin `#2`. Every unique arrangement still appears, and each appears exactly once.
- **Alternative textbook approach:** Count frequencies in a hash map (`unordered_map<int, int>`) and recurse over unique keys with count `> 0`. That avoids sorting and has the exact same pruned search tree.

## F. Step-by-Step Dry Run

Tracing **Example 1**: `nums = [1, 1, 2]` (already sorted). Let `1a = nums[0]`, `1b = nums[1]`, `2 = nums[2]`.

| Step | Action | `i` | `used` | `curr` | Reason |
| ---: | :--- | :---: | :---: | :--- | :--- |
| 1 | Pick `1a` | 0 | `[T, F, F]` | `[1]` | `i == 0` |
| 2 | Pick `1b` | 1 | `[T, T, F]` | `[1, 1]` | `used[0] == T`, so `1b` allowed |
| 3 | Pick `2` | 2 | `[T, T, T]` | `[1, 1, 2]` | Full -> **save `[1, 1, 2]`** |
| 4 | Undo `2`, undo `1b` | — | `[T, F, F]` | `[1]` | Loop advances to `i = 2` |
| 5 | Pick `2` | 2 | `[T, F, T]` | `[1, 2]` | Recurse |
| 6 | Pick `1b` | 1 | `[T, T, T]` | `[1, 2, 1]` | `used[0] == T`, so `1b` allowed -> **save `[1, 2, 1]`** |
| 7 | Undo `1b`, `2`, `1a` | — | `[F, F, F]` | `[]` | Loop advances to `i = 1` |
| 8 | Skip `1b` | 1 | `[F, F, F]` | `[]` | `nums[1]==nums[0]` and `!used[0]` -> **skip!** |
| 9 | Pick `2` | 2 | `[F, F, T]` | `[2]` | Recurse |
| 10 | Pick `1a` | 0 | `[T, F, T]` | `[2, 1]` | Recurse |
| 11 | Pick `1b` | 1 | `[T, T, T]` | `[2, 1, 1]` | `used[0] == T`, so `1b` allowed -> **save `[2, 1, 1]`** |
| 12 | Undo `1b`, undo `1a` | — | `[F, F, T]` | `[2]` | Loop advances to `i = 1` |
| 13 | Skip `1b` | 1 | `[F, F, T]` | `[2]` | `nums[1]==nums[0]` and `!used[0]` -> **skip!** |
| 14 | Undo `2` | — | `[F, F, F]` | `[]` | Done |

Final output: `[[1,1,2],[1,2,1],[2,1,1]]`.

## G. Visual Explanation

```mermaid
flowchart TD
    R["[]"] --> A["pick 1a: [1]"]
    R --> S1["skip 1b (!used[0])"]
    R --> B["pick 2: [2]"]
    A --> A1["pick 1b: [1,1]"]
    A --> A2["pick 2: [1,2]"]
    A1 --> A1a["pick 2: [1,1,2] (FOUND)"]
    A2 --> A2a["pick 1b: [1,2,1] (FOUND)"]
    B --> B1["pick 1a: [2,1]"]
    B --> S2["skip 1b (!used[0])"]
    B1 --> B1a["pick 1b: [2,1,1] (FOUND)"]
```

Every skipped branch (`1b` tried while `1a` is unused) would have been an exact copy of the `1a` branch right next to it.

## H. C++ Solution

```cpp
/*
 * Problem: 47. Permutations II
 * Difficulty: Medium
 * Primary Topic: Backtracking
 * Approach: Sort array and backtrack skipping duplicate branches via used flags
 * Time Complexity: O(n * n!)
 * Space Complexity: O(n)
 * Link: https://leetcode.com/problems/permutations-ii/
 */

class Solution {
public:
    vector<vector<int>> ans;

    void solve(vector<int>& nums, vector<int>& curr, vector<bool>& used) {
        if (curr.size() == nums.size()) {
            ans.push_back(curr);
            return;
        }

        for (int i = 0; i < nums.size(); i++) {
            if (used[i]) continue;

            if (i > 0 && nums[i] == nums[i - 1] && !used[i - 1])
                continue;

            used[i] = true;
            curr.push_back(nums[i]);

            solve(nums, curr, used);

            curr.pop_back();
            used[i] = false;
        }
    }

    vector<vector<int>> permuteUnique(vector<int>& nums) {
        sort(nums.begin(), nums.end());

        vector<int> curr;
        vector<bool> used(nums.size(), false);

        solve(nums, curr, used);

        return ans;
    }
};
```

### Code Breakdown

- **`sort(nums.begin(), nums.end())`:** Required so equal values are adjacent (`nums[i] == nums[i - 1]`).
- **`if (used[i]) continue;`:** Ensures no index is used twice in the same permutation.
- **`if (i > 0 && nums[i] == nums[i - 1] && !used[i - 1]) continue;`:** Canonical ordering rule preventing duplicate permutations.
- **Note on member state:** `ans` is a class member variable that is not cleared inside `permuteUnique`. LeetCode creates a new `Solution` per test case so this passes, but add `ans.clear();` (or pass `ans` locally) if reusing a `Solution` instance.

## I. Complexity Analysis

- **Time Complexity:** `O(n * n!)` in the worst case (when all elements are distinct).
  - In general, there are `n! / (c1! * c2! * ... * ck!)` unique permutations (where `c_j` is the frequency of each distinct value), and copying each takes `O(n)`. Sorting costs `O(n log n)`, which is negligible compared to `n!`.
- **Space Complexity:** `O(n)` auxiliary space.
  - `curr`, `used`, and the recursion call stack each take `O(n)` space (excluding output `ans`).

## J. Key Learnings

- **Main DSA concept:** Permutation backtracking with duplicate elimination via canonical ordering.
- **Key observation:** Requiring `!used[i - 1]` to skip enforces identical values to appear in increasing index order (`1a` before `1b`). (Interestingly, `used[i - 1]` also avoids duplicates by forcing reverse order, though `!used[i - 1]` prunes much earlier at the top of the tree!)
- **Common mistakes:**
  - Forgetting to sort `nums` first.
  - Writing `nums[i] == nums[i - 1]` without checking `!used[i - 1]` (which drops all permutations containing duplicates!).
  - Forgetting to reset class member `ans` across multiple calls.
- **When to reuse this pattern:** Any permutation problem with repeated items (anagrams, unique arrangements, string permutations).
- **Similar problems:**
  - [Next Permutation](https://leetcode.com/problems/next-permutation/) (Medium)
  - [Permutations](https://leetcode.com/problems/permutations/) (Medium)
  - [Palindrome Permutation II](https://leetcode.com/problems/palindrome-permutation-ii/) (Medium)
  - [Number of Squareful Arrays](https://leetcode.com/problems/number-of-squareful-arrays/) (Hard)
