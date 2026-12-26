# 1947. Maximum Compatibility Score Sum

## A. Problem Overview

- **Problem #:** 1947
- **Title:** Maximum Compatibility Score Sum
- **Difficulty:** Medium
- **Topics & Patterns:** Array, Dynamic Programming, Backtracking, Bit Manipulation, Bitmask, Hungarian Algorithm, Bipartite Graph, Matching (Graph), Minimum-Cost Flow
- **LeetCode URL:** [https://leetcode.com/problems/maximum-compatibility-score-sum/](https://leetcode.com/problems/maximum-compatibility-score-sum/)
- **C++ Solution File:** [1947-maximum-compatibility-score-sum.cpp](./1947-maximum-compatibility-score-sum.cpp)

## B. Understand the Problem

- **What is given?**
  - `students`: an `m x n` binary grid (`0` or `1`) of `m` students answering `n` survey questions.
  - `mentors`: an `m x n` binary grid (`0` or `1`) of `m` mentors answering the same `n` questions.
- **What to find?** The **maximum possible sum** of compatibility scores when pairing every student with a unique mentor (1-to-1 matching).
- **Conditions:**
  - The compatibility score of `(student i, mentor j)` equals the count of question indices `k` where `students[i][k] == mentors[j][k]`.
  - Each student gets exactly one mentor, and each mentor gets exactly one student.
- **Constraints:**
  - `m == students.length == mentors.length`
  - `n == students[i].length == mentors[j].length`
  - `1 <= m, n <= 8`
  - `students[i][k]` is either `0` or `1`.
  - `mentors[j][k]` is either `0` or `1`.
- **Expected output:** An `int` representing the maximum total compatibility score.

*(Naming note: the problem statement calls the count of students/mentors `m` and questions `n`, while the C++ code swaps those local names: `n = students.size()` and `m = students[0].size()`. Both refer to the same `1..8` bounds.)*

## C. Examples

### Example 1

```text
Input: students = [[1,1,0],[1,0,1],[0,0,1]], mentors = [[1,0,0],[0,0,1],[1,1,0]]
Output: 8
Explanation: We assign students to mentors in the following way:
- student 0 to mentor 2 with a compatibility score of 3.
- student 1 to mentor 0 with a compatibility score of 2.
- student 2 to mentor 1 with a compatibility score of 3.
The compatibility score sum is 3 + 2 + 3 = 8.
```

### Example 2

```text
Input: students = [[0,0],[0,0],[0,0]], mentors = [[1,1],[1,1],[1,1]]
Output: 0
Explanation: The compatibility score of any student-mentor pair is 0.
```

## D. Brute Force Approach

Without precomputation, recursively try every permutation of mentors assigned to students and recompute each `(student, mentor)` match score from scratch inside the recursion.

- **Time Complexity:** `O(n! * n * m)` (using code's `n` = students/mentors, `m` = questions).
- **Space Complexity:** `O(n)`.
- **Why optimization is needed:** Recomputing `students[i][k] == mentors[j][k]` over and over across identical pairs wastes work. Precomputing a `points[i][j]` lookup matrix once turns each lookup inside backtracking into `O(1)`.

## E. Optimized Approach

The solution uses **Score Precomputation + Bitmask Backtracking**:

1. **Precompute compatibility matrix `points[i][j]`:**
   - For every student `i` and mentor `j`, count matching answers across all `m` survey questions.
2. **Backtrack over students `idx = 0 .. n - 1` using an integer bitmask `mask`:**
   - Bit `j` of `mask` is `1` if mentor `j` is already assigned, `0` if still free.
   - Because `mask` is passed **by value**, setting `mask | (1 << j)` in the recursive call automatically "undoes" the assignment when the call returns — zero manual pop/reset needed!
3. **Base case:** When `idx == n`, all students have been paired — update `ans = max(ans, score)`.

- **Beginner intuition:** Think of `mask` as a tiny checklist of `n` switches stored inside a single integer. Since `n <= 8`, a 32-bit `int` easily tracks which mentors are taken!
- **Even stronger textbook alternatives:**
  - **Bitmask DP:** Memoizing `(mask)` (since `idx == popcount(mask)`) avoids re-solving identical mentor subsets reached in different orders, improving time to `O(n^2 * m + n * 2^n)` (`8 * 256 = 2,048` ops vs `8! = 40,320` permutations).
  - **Hungarian Algorithm (Min-Cost Matching):** Solves arbitrary `n` in polynomial `O(n^3)` time!

## F. Step-by-Step Dry Run

Tracing **Example 1**:
`students = [[1,1,0], [1,0,1], [0,0,1]]`
`mentors  = [[1,0,0], [0,0,1], [1,1,0]]`

**Step 1 — Precomputed `points[i][j]` matrix:**

| Student \ Mentor | Mentor 0 `[1,0,0]` | Mentor 1 `[0,0,1]` | Mentor 2 `[1,1,0]` |
| :---: | :---: | :---: | :---: |
| **Student 0 `[1,1,0]`** | `2` | `0` | **`3`** |
| **Student 1 `[1,0,1]`** | **`2`** | `2` | `1` |
| **Student 2 `[0,0,1]`** | `1` | **`3`** | `0` |

**Step 2 — All `3! = 6` bitmask backtracking leaves:**

| Assignment `(s0->m, s1->m, s2->m)` | Score Breakdown | Final `mask` | Total `score` | `ans` |
| :--- | :--- | :---: | :---: | :---: |
| `(0->0, 1->1, 2->2)` | `2 + 2 + 0` | `111` | `4` | `4` |
| `(0->0, 1->2, 2->1)` | `2 + 1 + 3` | `111` | `6` | `6` |
| `(0->1, 1->0, 2->2)` | `0 + 2 + 0` | `111` | `2` | `6` |
| `(0->1, 1->2, 2->0)` | `0 + 1 + 1` | `111` | `2` | `6` |
| **`(0->2, 1->0, 2->1)`** | **`3 + 2 + 3`** | `111` | **`8`** | **`8`** |
| `(0->2, 1->1, 2->0)` | `3 + 2 + 1` | `111` | `6` | `8` |

Final output: `8`.

## G. Visual Explanation

```mermaid
flowchart TD
    R["idx=0, mask=000, score=0"] -->|"s0->m0 (+2)"| A["idx=1, mask=001, s=2"]
    R -->|"s0->m1 (+0)"| B["idx=1, mask=010, s=0"]
    R -->|"s0->m2 (+3)"| C["idx=1, mask=100, s=3"]
    A -->|"s1->m1 (+2)"| A1["s2->m2 (+0) => 4"]
    A -->|"s1->m2 (+1)"| A2["s2->m1 (+3) => 6"]
    B -->|"s1->m0 (+2)"| B1["s2->m2 (+0) => 2"]
    B -->|"s1->m2 (+1)"| B2["s2->m0 (+1) => 2"]
    C -->|"s1->m0 (+2)"| C1["s2->m1 (+3) => 8 (MAX)"]
    C -->|"s1->m1 (+2)"| C2["s2->m0 (+1) => 6"]
```

Bitmask `mask` encodes the set of taken mentors directly inside an integer parameter, so every branch explores only unset bits `!(mask & (1 << j))`.

## H. C++ Solution

```cpp
/*
 * Problem: 1947. Maximum Compatibility Score Sum
 * Difficulty: Medium
 * Primary Topic: Backtracking
 * Approach: Precompute pair scores and backtrack with bitmask
 * Time Complexity: O(n^2 * m + n!)
 * Space Complexity: O(n^2)
 * Link: https://leetcode.com/problems/maximum-compatibility-score-sum/
 */

class Solution {
public:
    int ans = 0;

    void solve(int idx, int mask, int score, vector<vector<int>>& points) {
        int n = points.size();

        if (idx == n) {
            ans = max(ans, score);
            return;
        }

        for (int j = 0; j < n; j++) {
            if (!(mask & (1 << j))) {
                solve(idx + 1, mask | (1 << j),
                      score + points[idx][j], points);
            }
        }
    }

    int maxCompatibilitySum(vector<vector<int>>& students,
                            vector<vector<int>>& mentors) {
        int n = students.size();
        int m = students[0].size();

        vector<vector<int>> points(n, vector<int>(n, 0));

        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                for (int k = 0; k < m; k++) {
                    if (students[i][k] == mentors[j][k]) {
                        points[i][j]++;
                    }
                }
            }
        }

        ans = 0;
        solve(0, 0, 0, points);

        return ans;
    }
};
```

### Code Breakdown

- **Precomputation (`points`):** Triple loop computes pairwise compatibility in `O(n^2 * m)` (`8 * 8 * 8 = 512` ops max!).
- **`ans = 0`:** Properly resets the member variable before running `solve`.
- **`!(mask & (1 << j))`:** Checks if mentor `j` is currently unassigned in `O(1)`.
- **`mask | (1 << j)`:** Passes a **new** mask by value with bit `j` turned on, automatically backtracking when the recursive call returns.

## I. Complexity Analysis

Using the code's variable names (`n` = number of students/mentors, `m` = number of questions; note the statement swaps `m` and `n`):

- **Time Complexity:** `O(n^2 * m + n!)` (as noted in header; strictly counting the inner `for (int j = 0; j < n; j++)` loop across all internal nodes of the permutation tree adds a factor of `n`, giving `O(n^2 * m + n * n!)`). For `n <= 8`, `8! = 40,320` is super fast.
- **Space Complexity:** `O(n^2)` auxiliary space.
  - The `points` table takes `O(n^2)` space; the recursion stack takes `O(n)` (`n <= n^2`).

## J. Key Learnings

- **Main DSA concept:** Assignment/bipartite-matching backtracking with a bitmask `used` set.
- **Key observation:** Whenever `n <= 8` (permutation backtracking) or `n <= 20` (bitmask DP), passing `mask | (1 << j)` by value replaces a `vector<bool> used` array cleanly and eliminates manual undo steps.
- **Common mistakes:**
  - Operator precedence bug: writing `!mask & (1 << j)` instead of `!(mask & (1 << j))`!
  - Forgetting to reset `ans = 0` before calling `solve`.
  - Confusing `m` and `n` when translating between the problem statement and code.
- **When to reuse this pattern:** Small-`n` optimal 1-to-1 matching / assignment problems (job-worker assignment, pairing puzzles, TSP).
- **Similar problems:** No official similar questions listed on LeetCode; classic follow-ups include Bitmask DP optimization and the Hungarian Algorithm for larger `n`.
