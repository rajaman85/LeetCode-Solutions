# 78. Subsets

## A. Problem Overview

- **Problem #:** 78
- **Title:** Subsets
- **Difficulty:** Medium
- **Topics & Patterns:** Array, Backtracking, Bit Manipulation
- **LeetCode URL:** [https://leetcode.com/problems/subsets/](https://leetcode.com/problems/subsets/)
- **C++ Solution File:** [0078-subsets.cpp](./0078-subsets.cpp)
- **Interactive Visualization:** [Open interactive visualization](./visualization.html)

## B. Understand the Problem

- **What is given?** An integer array `nums` of **unique** elements.
- **What to find?** **All possible subsets** (the power set) of `nums`.
- **Conditions:**
  - Include the empty subset `[]` and the full array itself.
  - Do not return duplicate subsets (order of subsets and order inside each subset do not matter).
- **Constraints:**
  - `1 <= nums.length <= 10`
  - `-10 <= nums[i] <= 10`
  - All the numbers of `nums` are unique.
- **Expected output:** `vector<vector<int>>` containing all `2^n` subsets.

## C. Examples

### Example 1

```text
Input: nums = [1,2,3]
Output: [[],[1],[2],[1,2],[3],[1,3],[2,3],[1,2,3]]
```

Explanation: Each of the 3 elements can either be included or excluded, yielding `2^3 = 8` subsets.

### Example 2

```text
Input: nums = [0]
Output: [[],[0]]
```

Explanation: Either skip `0` (`[]`) or take `0` (`[0]`), yielding `2^1 = 2` subsets.

## D. Brute Force Approach

Since the output **must** contain all `2^n` subsets, there is no algorithm faster than `O(n * 2^n)`. Every standard approach (recursion, iterative doubling, or bitmasking `0 .. (1 << n) - 1`) enumerates all `2^n` subsets directly.

- **Time Complexity:** `O(n * 2^n)` — optimal because total output size is `n * 2^(n-1)`.
- **Space Complexity:** `O(n)` auxiliary (excluding output).

## E. Optimized Approach

The solution uses the classic **Include / Exclude binary decision tree** (DFS backtracking):

1. At index `idx`, we make a binary choice about `nums[idx]`:
   - **Branch 1 (Include):** `temp.push_back(nums[idx])` and recurse `solve(idx + 1, nums, temp)`.
   - **Backtrack:** `temp.pop_back()` to restore `temp`.
   - **Branch 2 (Exclude):** recurse `solve(idx + 1, nums, temp)` without `nums[idx]`.
2. **Base case:** When `idx == nums.size()`, every element has had its include/exclude decision made — push `temp` into `ans` and return.
3. Because every element has exactly 2 independent choices, the tree has `2^n` unique leaves, covering the entire power set with zero duplicates.

- **Beginner intuition:** Think of walking past `n` light switches (`nums[0] .. nums[n-1]`). At each switch you flip it ON (include), explore the rest, then flip it OFF (exclude) and explore the rest. When you pass the last switch, record which lights are ON.
- **Alternative textbook approaches:**
  - **Bitmasking:** Loop `mask` from `0` to `(1 << n) - 1`; include `nums[i]` whenever `(mask & (1 << i)) != 0`.
  - **Iterative doubling:** Start with `[[]]`; for each `x` in `nums`, copy every existing subset and append `x`.

## F. Step-by-Step Dry Run

Tracing **Example 1**: `nums = [1, 2, 3]` (exact execution order of the submitted code: include-first, exclude-second):

| Step | `idx` | Choice | `temp` | Action |
| ---: | :---: | :--- | :--- | :--- |
| 1 | 0 | Include `1` | `[1]` | Recurse to `idx = 1` |
| 2 | 1 | Include `2` | `[1, 2]` | Recurse to `idx = 2` |
| 3 | 2 | Include `3` | `[1, 2, 3]` | Recurse to `idx = 3` |
| 4 | 3 | Leaf | `[1, 2, 3]` | **Save `[1, 2, 3]`** |
| 5 | 2 | Exclude `3` | `[1, 2]` | Pop `3`, recurse to `idx = 3` |
| 6 | 3 | Leaf | `[1, 2]` | **Save `[1, 2]`** |
| 7 | 1 | Exclude `2` | `[1]` | Pop `2`, recurse to `idx = 2` |
| 8 | 2 | Include `3` | `[1, 3]` | Recurse to `idx = 3` |
| 9 | 3 | Leaf | `[1, 3]` | **Save `[1, 3]`** |
| 10 | 2 | Exclude `3` | `[1]` | Pop `3`, recurse to `idx = 3` |
| 11 | 3 | Leaf | `[1]` | **Save `[1]`** |
| 12 | 0 | Exclude `1` | `[]` | Pop `1`, recurse to `idx = 1` |
| 13 | 1 | Include `2` | `[2]` | Recurse to `idx = 2` |
| 14 | 2 | Include `3` | `[2, 3]` | Recurse to `idx = 3` |
| 15 | 3 | Leaf | `[2, 3]` | **Save `[2, 3]`** |
| 16 | 2 | Exclude `3` | `[2]` | Pop `3`, recurse to `idx = 3` |
| 17 | 3 | Leaf | `[2]` | **Save `[2]`** |
| 18 | 1 | Exclude `2` | `[]` | Pop `2`, recurse to `idx = 2` |
| 19 | 2 | Include `3` | `[3]` | Recurse to `idx = 3` |
| 20 | 3 | Leaf | `[3]` | **Save `[3]`** |
| 21 | 2 | Exclude `3` | `[]` | Pop `3`, recurse to `idx = 3` |
| 22 | 3 | Leaf | `[]` | **Save `[]`** |

Output order produced: `[[1,2,3],[1,2],[1,3],[1],[2,3],[2],[3],[]]` (all 8 valid subsets; any order is accepted).

## G. Visual Explanation

```mermaid
flowchart TD
    R["idx=0: []"] -->|"take 1"| A["idx=1: [1]"]
    R -->|"skip 1"| B["idx=1: []"]
    A -->|"take 2"| A1["idx=2: [1,2]"]
    A -->|"skip 2"| A2["idx=2: [1]"]
    B -->|"take 2"| B1["idx=2: [2]"]
    B -->|"skip 2"| B2["idx=2: []"]
    A1 -->|"take 3"| L1["[1,2,3]"]
    A1 -->|"skip 3"| L2["[1,2]"]
    A2 -->|"take 3"| L3["[1,3]"]
    A2 -->|"skip 3"| L4["[1]"]
    B1 -->|"take 3"| L5["[2,3]"]
    B1 -->|"skip 3"| L6["[2]"]
    B2 -->|"take 3"| L7["[3]"]
    B2 -->|"skip 3"| L8["[]"]
```

A perfect binary tree of height `n = 3` has `2^3 = 8` leaves, each corresponding to one unique subset of `[1, 2, 3]`.

[Open interactive visualization](./visualization.html)

## H. C++ Solution

```cpp
/*
 * Problem: 78. Subsets
 * Difficulty: Medium
 * Primary Topic: Backtracking
 * Approach: Include/exclude recursive DFS generating all subsets
 * Time Complexity: O(n * 2^n)
 * Space Complexity: O(n)
 * Link: https://leetcode.com/problems/subsets/
 */

class Solution {
public:
    vector<vector<int>> ans;

    void solve(int idx, vector<int>& nums, vector<int>& temp) {
        if (idx == nums.size()) {
            ans.push_back(temp);
            return;
        }

        temp.push_back(nums[idx]);
        solve(idx + 1, nums, temp);

        temp.pop_back();
        solve(idx + 1, nums, temp);
    }

    vector<vector<int>> subsets(vector<int>& nums) {
        ans.clear();
        vector<int> temp;

        solve(0, nums, temp);

        return ans;
    }
};
```

### Code Breakdown

- **`ans.clear()`:** Properly clears the class member vector before solving.
- **`if (idx == nums.size())`:** Base case after making a binary choice for every index; copies `temp` into `ans`.
- **`temp.push_back(...)` -> `solve(idx + 1, ...)` -> `temp.pop_back()` -> `solve(idx + 1, ...)`:** Explores the "include `nums[idx]`" branch completely, restores `temp`, and then explores the "exclude `nums[idx]`" branch.

## I. Complexity Analysis

- **Time Complexity:** `O(n * 2^n)`.
  - There are `2^n` leaf subsets, and copying each `temp` vector of average length `n / 2` (up to `n`) into `ans` takes `O(n)`. Internal nodes sum to `2^n - 1`, which is dominated by `O(n * 2^n)`.
- **Space Complexity:** `O(n)` auxiliary space.
  - Both `temp` and the recursion call stack reach depth at most `n` (excluding the output `ans`, which holds `O(n * 2^n)` elements).

## J. Key Learnings

- **Main DSA concept:** Include/exclude (take/not-take) backtracking — the foundation of subset DP, 0/1 knapsack, and combination search.
- **Key observation:** Every subset corresponds uniquely to a binary vector of length `n` (`take` = `1`, `skip` = `0`).
- **Common mistakes:**
  - Forgetting `temp.pop_back()` between the include and exclude calls.
  - Saving `temp` at both internal nodes and leaves (produces duplicates!).
  - Forgetting `ans.clear()` when `ans` is a class member.
- **When to reuse this pattern:** Power set generation, subset sum, partitioning, and any problem that branches on "take or skip current item".
- **Similar problems:**
  - [Subsets II](https://leetcode.com/problems/subsets-ii/) (Medium)
  - [Generalized Abbreviation](https://leetcode.com/problems/generalized-abbreviation/) (Medium)
  - [Letter Case Permutation](https://leetcode.com/problems/letter-case-permutation/) (Medium)
  - [Find Array Given Subset Sums](https://leetcode.com/problems/find-array-given-subset-sums/) (Hard)
