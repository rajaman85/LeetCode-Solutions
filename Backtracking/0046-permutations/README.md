# 46. Permutations

## A. Problem Overview

- **Problem #:** 46
- **Title:** Permutations
- **Difficulty:** Medium
- **Topics & Patterns:** Array, Backtracking
- **LeetCode URL:** [https://leetcode.com/problems/permutations/](https://leetcode.com/problems/permutations/)
- **C++ Solution File:** [0046-permutations.cpp](./0046-permutations.cpp)

## B. Understand the Problem

- **What is given?** An array `nums` of **distinct** integers.
- **What to find?** All possible **permutations** (orderings) of the elements in `nums`.
- **Conditions:**
  - Every permutation must contain every element of `nums` exactly once.
  - Order **matters**: `[1, 2]` and `[2, 1]` are distinct permutations.
  - Return the answer in any order.
- **Constraints:**
  - `1 <= nums.length <= 6`
  - `-10 <= nums[i] <= 10`
  - All the integers of `nums` are unique.
- **Expected output:** `vector<vector<int>>` containing all `n!` permutations.

## C. Examples

### Example 1

```text
Input: nums = [1,2,3]
Output: [[1,2,3],[1,3,2],[2,1,3],[2,3,1],[3,1,2],[3,2,1]]
```

Explanation: With `n = 3` distinct elements, there are `3! = 6` possible orderings.

### Example 2

```text
Input: nums = [0,1]
Output: [[0,1],[1,0]]
```

Explanation: With `n = 2` distinct elements, there are `2! = 2` possible orderings.

### Example 3

```text
Input: nums = [1]
Output: [[1]]
```

Explanation: A single element has only `1! = 1` ordering.

## D. Brute Force Approach

Since the output itself contains all `n!` permutations of length `n`, any algorithm must generate all `n!` results. You could build `n^n` length-`n` arrays allowing repeats and filter out ones with duplicate elements, which wastes massive effort for larger `n` (`6^6 = 46,656` vs `6! = 720`).

- **Time Complexity:** `O(n * n^n)` if generating with repeats and filtering.
- **Space Complexity:** `O(n)` auxiliary.
- **Why optimization is needed:** Tracking which elements are already placed avoids ever trying a used element, cutting the search tree strictly down to valid partial permutations.

## E. Optimized Approach

The solution uses **DFS Backtracking with a `vis` (visited) array**:

1. Keep a partial permutation `temp` and a marker array `vis` of size `n` initialized to `0`.
2. **Base case:** When `temp.size() == nums.size()`, push `temp` to `ans` and return.
3. **Choose an unused element:** Loop `i` from `0` to `n - 1`. If `!vis[i]`:
   - Mark `vis[i] = 1` and push `nums[i]` onto `temp`.
   - Recurse with `solve(nums, temp, vis)`.
   - **Backtrack:** Pop from `temp` and reset `vis[i] = 0` so `nums[i]` can be used in other positions later.
4. Notice why the loop starts at **`i = 0`** every time (unlike combinations, which start at `index`): permutations care about order, so `[2, 1]` must be allowed to pick `1` after picking `2`.

- **Beginner intuition:** Imagine filling `n` empty seats from left to right. At each seat, pick any person not already seated, sit them down, recursively fill the remaining seats, then stand them back up so someone else can try that seat.
- **Textbook alternative:** **In-place swap backtracking** swaps `nums[idx]` with `nums[i]` (`i >= idx`), removing the `vis` vector (still `O(n)` stack space and `O(n * n!)` time). C++ also offers `std::next_permutation` on a sorted array.

## F. Step-by-Step Dry Run

Tracing **Example 1**: `nums = [1, 2, 3]`.

| Step | Action | `i` | `vis` | `temp` | `ans` Count |
| ---: | :--- | :---: | :---: | :--- | :---: |
| 1 | Pick `1` | 0 | `[1, 0, 0]` | `[1]` | 0 |
| 2 | Pick `2` | 1 | `[1, 1, 0]` | `[1, 2]` | 0 |
| 3 | Pick `3` | 2 | `[1, 1, 1]` | `[1, 2, 3]` | **1** (saved) |
| 4 | Undo `3`, undo `2` | — | `[1, 0, 0]` | `[1]` | 1 |
| 5 | Pick `3` | 2 | `[1, 0, 1]` | `[1, 3]` | 1 |
| 6 | Pick `2` | 1 | `[1, 1, 1]` | `[1, 3, 2]` | **2** (saved) |
| 7 | Undo `2`, undo `3`, undo `1` | — | `[0, 0, 0]` | `[]` | 2 |
| 8 | Pick `2` | 1 | `[0, 1, 0]` | `[2]` | 2 |
| 9 | Pick `1` | 0 | `[1, 1, 0]` | `[2, 1]` | 2 |
| 10 | Pick `3` | 2 | `[1, 1, 1]` | `[2, 1, 3]` | **3** (saved) |
| 11 | Undo `3`, undo `1` | — | `[0, 1, 0]` | `[2]` | 3 |
| 12 | Pick `3` | 2 | `[0, 1, 1]` | `[2, 3]` | 3 |
| 13 | Pick `1` | 0 | `[1, 1, 1]` | `[2, 3, 1]` | **4** (saved) |
| 14 | Undo `1`, undo `3`, undo `2` | — | `[0, 0, 0]` | `[]` | 4 |
| 15 | Pick `3` -> `1` -> `2` | 2,0,1 | `[1, 1, 1]` | `[3, 1, 2]` | **5** (saved) |
| 16 | Undo `2`, undo `1`, pick `2` -> `1` | 1,0 | `[1, 1, 1]` | `[3, 2, 1]` | **6** (saved) |

Final output: `[[1,2,3],[1,3,2],[2,1,3],[2,3,1],[3,1,2],[3,2,1]]`.

## G. Visual Explanation

```mermaid
flowchart TD
    R["[]"] --> A["[1]"]
    R --> B["[2]"]
    R --> C["[3]"]
    A --> A1["[1,2]"]
    A --> A2["[1,3]"]
    A1 --> A1a["[1,2,3]"]
    A2 --> A2a["[1,3,2]"]
    B --> B1["[2,1]"]
    B --> B2["[2,3]"]
    B1 --> B1a["[2,1,3]"]
    B2 --> B2a["[2,3,1]"]
    C --> C1["[3,1]"]
    C --> C2["[3,2]"]
    C1 --> C1a["[3,1,2]"]
    C2 --> C2a["[3,2,1]"]
```

Level 0 has `3` choices, level 1 has `2` remaining unvisited choices, and level 2 has `1` choice — producing `3 x 2 x 1 = 6` leaves.

## H. C++ Solution

```cpp
/*
 * Problem: 46. Permutations
 * Difficulty: Medium
 * Primary Topic: Backtracking
 * Approach: DFS backtracking with a visited array
 * Time Complexity: O(n * n!)
 * Space Complexity: O(n)
 * Link: https://leetcode.com/problems/permutations/
 */

class Solution {
public:
    vector<vector<int>> ans;

    void solve(vector<int>& nums, vector<int>& temp, vector<int>& vis) {
        if (temp.size() == nums.size()) {
            ans.push_back(temp);
            return;
        }

        for (int i = 0; i < nums.size(); i++) {
            if (!vis[i]) {
                vis[i] = 1;
                temp.push_back(nums[i]);

                solve(nums, temp, vis);

                temp.pop_back();
                vis[i] = 0;
            }
        }
    }

    vector<vector<int>> permute(vector<int>& nums) {
        ans.clear();

        vector<int> temp;
        vector<int> vis(nums.size(), 0);

        solve(nums, temp, vis);

        return ans;
    }
};
```

### Code Breakdown

- **`ans.clear()`:** Properly resets the member vector before starting so repeated calls on the same `Solution` instance stay clean.
- **`vis(nums.size(), 0)`:** Tracks which indices are currently inside `temp`.
- **`if (temp.size() == nums.size())`:** All elements placed — copy `temp` into `ans`.
- **Do / Recurse / Undo:** `vis[i] = 1; temp.push_back(nums[i]);` -> `solve(...)` -> `temp.pop_back(); vis[i] = 0;`.

## I. Complexity Analysis

- **Time Complexity:** `O(n * n!)`.
  - There are `n!` complete permutations, and copying each `temp` vector of length `n` into `ans` takes `O(n)`. The internal loops also scan `n` indices across roughly `e * n!` nodes, which is bounded by `O(n * n!)`.
- **Space Complexity:** `O(n)` auxiliary space.
  - `temp` (`O(n)`), `vis` (`O(n)`), and the recursion stack (depth `n`). Storing the final answer `ans` requires `O(n * n!)` output space.

## J. Key Learnings

- **Main DSA concept:** Permutation generation using choose–explore–unchoose backtracking.
- **Key observation:** Unlike combinations (which pass a moving `index`), permutations loop from `0` every time and rely on a `vis` array to avoid reusing elements.
- **Common mistakes:**
  - Forgetting to reset `vis[i] = 0` after the recursive call.
  - Starting the loop at `index` instead of `0` (which only generates combinations).
  - Forgetting `ans.clear()` when `ans` is a class member.
- **When to reuse this pattern:** Generating orderings, traveling-salesperson/assignment small-`n` brute force, or any arrangement puzzle with `n <= 10`.
- **Similar problems:**
  - [Next Permutation](https://leetcode.com/problems/next-permutation/) (Medium)
  - [Permutations II](https://leetcode.com/problems/permutations-ii/) (Medium)
  - [Permutation Sequence](https://leetcode.com/problems/permutation-sequence/) (Hard)
  - [Combinations](https://leetcode.com/problems/combinations/) (Medium)
