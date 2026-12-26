# 1723. Find Minimum Time to Finish All Jobs

## A. Problem Overview

| Field | Details |
| :--- | :--- |
| **Problem #** | 1723 |
| **Title** | Find Minimum Time to Finish All Jobs |
| **Difficulty** | Hard |
| **Topics & Patterns** | Array, Dynamic Programming, Backtracking, Bit Manipulation, Bitmask DP, Submask Enumeration |
| **LeetCode URL** | [Find Minimum Time to Finish All Jobs](https://leetcode.com/problems/find-minimum-time-to-finish-all-jobs/) |
| **C++ Solution** | [1723-find-minimum-time-to-finish-all-jobs.cpp](./1723-find-minimum-time-to-finish-all-jobs.cpp) |

---

## B. Understand the Problem

- **What is given?**
  - An integer array `jobs` where `jobs[i]` is the time needed for job `i`.
  - An integer `k`, the number of workers (`1 <= k <= jobs.length <= 12`).
- **What to find?** The **minimum possible value of the maximum working time** assigned to any single worker.
- **Conditions:**
  - Every job must be assigned to **exactly one** worker.
  - A worker's working time is the sum of the durations of all jobs assigned to them.
- **Expected output:** A single integer representing the minimized maximum worker load.

---

## C. Examples

### Example 1
```text
Input: jobs = [3,2,3], k = 3
Output: 3
Explanation: By assigning each person one job, the maximum time is 3.
```

### Example 2
```text
Input: jobs = [1,2,4,7,8], k = 2
Output: 11
Explanation: Assign the jobs the following way:
Worker 1: 1, 2, 8 (working time = 1 + 2 + 8 = 11)
Worker 2: 4, 7 (working time = 4 + 7 = 11)
The maximum working time is 11.
```

### Constraints
- `1 <= k <= jobs.length <= 12`
- `1 <= jobs[i] <= 10^7`

---

## D. Brute Force Approach

1. Try assigning each of the `n` jobs to any of the `k` workers using recursion.
2. When all jobs are assigned, compute the maximum load across all `k` workers and update the global minimum.

- **Time Complexity:** $O(k^n)$ (for `n = 12, k = 12`, $12^{12} \approx 8.9 \times 10^{12}$).
- **Space Complexity:** $O(n + k)$ for the recursion stack and worker load array.
- **Why optimization is needed:** Assigning jobs one by one explores huge numbers of redundant permutations where workers simply swap identical job subsets. Since `n <= 12`, bitmask DP over job subsets compresses states dramatically!

---

## E. Optimized Approach

- **Main Observation (Bitmask DP with Submask Enumeration):**
  Represent any subset of jobs as an `n`-bit integer `b` (where bit `j` is `1` iff job `j` is included).
  1. **Precompute subset sums:** `sums[b]` = total time of all jobs in subset `b`.
  2. **DP state:** `dp[i][b]` = minimum possible maximum working time to finish job subset `b` using `i` workers.
  3. **Base case (`i = 1`):** One worker must do all jobs in `b`:
     `dp[1][b] = sums[b]`
  4. **Transition (`i >= 2`):** Give worker `i` some submask `tb` of `b`, and let the first `i - 1` workers handle the remaining jobs `b - tb`:
     `dp[i][b] = min(dp[i][b], max(sums[tb], dp[i - 1][b - tb]))`
     (Starting with `dp[i][b] = dp[i - 1][b]` handles giving worker `i` zero jobs.)
- **Submask Enumeration Trick:**
  `for (int tb = b; tb; tb = (tb - 1) & b)` visits **every non-empty submask** `tb` of `b` cleanly without wasting iterations on bits outside `b`. Across all masks `b`, the total number of `(b, tb)` pairs is exactly $3^n$ (each bit is either not in `b`, in `b` only, or in both `b` and `tb`).
- **Data Structures:** `sums` array of size $2^n$ and 2D table `dp` of size `(k + 1) x 2^n`.
- **Alternative:** Binary search on the answer combined with backtracking + pruning (sorting jobs descending, skipping duplicate worker loads) often runs even faster in practice and handles larger `k`, while this bitmask DP has a clean deterministic worst-case bound.

---

## F. Step-by-Step Dry Run

Trace on **Example 1**: `jobs = [3, 2, 3], k = 3` (`n = 3`, `1 << 3 = 8`).

### Step 1: Precompute `sums[b]` and base row `dp[1][b]`
| Mask `b` (bin) | Jobs included | `sums[b]` = `dp[1][b]` |
| :---: | :---: | :---: |
| `000` (0) | `{}` | 0 |
| `001` (1) | `{3}` | 3 |
| `010` (2) | `{2}` | 2 |
| `011` (3) | `{3, 2}` | 5 |
| `100` (4) | `{3}` | 3 |
| `101` (5) | `{3, 3}` | 6 |
| `110` (6) | `{2, 3}` | 5 |
| `111` (7) | `{3, 2, 3}` | 8 |

### Step 2: Fill `dp[2][b]` (2 workers)
| Mask `b` | Best Split (`tb`, `b - tb`) | `max(sums[tb], dp[1][b - tb])` | `dp[2][b]` |
| :---: | :---: | :---: | :---: |
| `001` | `(001, 000)` | `max(3, 0) = 3` | **3** |
| `010` | `(010, 000)` | `max(2, 0) = 2` | **2** |
| `011` | `(010, 001)` | `max(2, 3) = 3` | **3** |
| `100` | `(100, 000)` | `max(3, 0) = 3` | **3** |
| `101` | `(100, 001)` | `max(3, 3) = 3` | **3** |
| `110` | `(010, 100)` | `max(2, 3) = 3` | **3** |
| `111` | `(011, 100)` or `(110, 001)` | `max(5, 3) = 5` | **5** |

### Step 3: Fill `dp[3][111]` (3 workers, key submasks)
Start with `dp[3][111] = dp[2][111] = 5`.

| Submask `tb` | Remaining `b - tb` | `sums[tb]` | `dp[2][b - tb]` | `max(...)` | Running `dp[3][111]` |
| :---: | :---: | :---: | :---: | :---: | :---: |
| `111` | `000` | 8 | 0 | 8 | 5 |
| `110` | `001` | 5 | 3 | 5 | 5 |
| `101` | `010` | 6 | 2 | 6 | 5 |
| `100` | `011` | 3 | 3 | **3** | **3** |
| `011` | `100` | 5 | 3 | 5 | 3 |
| `010` | `101` | 2 | 3 | 3 | 3 |
| `001` | `110` | 3 | 3 | 3 | 3 |

Final answer: `dp[3][111] = 3`.

*(And on Example 2, `jobs = [1, 2, 4, 7, 8], k = 2`, the winning split for `b = 11111` is `tb = 10011` (`1+2+8 = 11`) and `b - tb = 01100` (`4+7 = 11`), giving `max(11, 11) = 11`.)*

---

## G. Visual Explanation

```mermaid
flowchart TD
    A["Precompute sums[b] for all 2^n masks"] --> B["Base case: dp[1][b] = sums[b]"]
    B --> C["For worker count i = 2 to k"]
    C --> D["For job mask b = 1 to 2^n - 1"]
    D --> E["Init dp[i][b] = dp[i - 1][b]"]
    E --> F["Enumerate submask tb = (tb - 1) & b"]
    F --> G["dp[i][b] = min(dp[i][b], max(sums[tb], dp[i - 1][b - tb]))"]
    G --> H{"tb > 0?"}
    H -->|Yes| F
    H -->|No| D
    D -->|"all masks done"| C
    C -->|"all workers done"| I["Return dp[k][(1 << n) - 1]"]
```

**Walkthrough:** Each extra worker picks a submask `tb` of jobs to absorb, trying to balance their own load (`sums[tb]`) against the optimal maximum load of the previous `i - 1` workers on the complement (`dp[i - 1][b - tb]`).

---

## H. C++ Solution

```cpp
/*
 * Problem: 1723. Find Minimum Time to Finish All Jobs
 * Difficulty: Hard
 * Primary Topic: Dynamic Programming
 * Approach: Bitmask DP enumerating submasks for k workers
 * Time Complexity: O(k * 3^n)
 * Space Complexity: O(k * 2^n)
 * Link: https://leetcode.com/problems/find-minimum-time-to-finish-all-jobs/
 */

class Solution {
public:
    int minimumTimeRequired(vector<int>& jobs, int k) {
        const int n = jobs.size();

        vector<int> sums(1<<n);
        for (int b = 0; b < (1<<n); ++b) {
            for (int i = 0; i < n; ++i) {
                if ((1<<i) & b) sums[b] += jobs[i];
            }
        }

        vector<vector<int>> dp(k+1, vector<int>(1<<n));
        for (int b = 0; b < (1<<n); ++b) dp[1][b] = sums[b];
        for (int i = 2; i <= k; ++i) {
            for (int b = 1; b < (1<<n); ++b) {
                dp[i][b] = dp[i-1][b];
                for (int tb = b; tb; tb = (tb-1)&b) {
                    dp[i][b] = min(dp[i][b], max(sums[tb], dp[i-1][b-tb]));
                }
            }
        }
        return dp[k][(1<<n)-1];
    }
};
```

### Code Breakdown
- **`vector<int> sums(1<<n);`** — Computes the sum of job durations for every subset mask `b`. Max possible sum is $12 \times 10^7 = 1.2 \times 10^8$, which fits safely inside a 32-bit signed `int`.
- **`for (int b = 0; b < (1<<n); ++b) dp[1][b] = sums[b];`** — Base case for a single worker taking the entire subset `b`.
- **`dp[i][b] = dp[i-1][b];`** — Initializes the option where worker `i` receives no jobs.
- **`for (int tb = b; tb; tb = (tb-1)&b)`** — Classic bitwise idiom iterating through all non-empty submasks of `b` in strictly descending order.
- **`b - tb`** — Because `tb` is a submask of `b`, subtraction equals bitwise XOR `b ^ tb` (the remaining unassigned jobs).
- **`return dp[k][(1<<n)-1];`** — Answer when all `n` jobs (`(1<<n)-1`) are distributed among all `k` workers.

---

## I. Complexity Analysis

- **Time Complexity: $O(k \cdot 3^n)$**
  Precomputing `sums` takes $O(n \cdot 2^n)$. For each of the `k - 1` DP layers, enumerating all submasks `tb` of all masks `b` visits $\sum_{b=0}^{2^n-1} 2^{\text{popcount}(b)} = (1 + 2)^n = 3^n$ transitions. With `n = 12, k = 12`, $k \cdot 3^n \approx 6.37 \times 10^6$ simple operations (though note space can also be rolled to $O(2^n)$ if desired).
- **Space Complexity: $O(k \cdot 2^n)$**
  Stores the `sums` vector ($2^n$) and the `dp` table (`(k + 1) x 2^n`).

---

## J. Key Learnings

- **Main DSA Concept:** Bitmask DP + Submask Enumeration ($O(3^n)$ trick).
- **Key Observation:** Partitioning `n <= 12` items into `k` groups naturally models as peeling off one subset per group via `tb = (tb - 1) & b`.
- **Common Mistakes:**
  - Writing `tb--` instead of `tb = (tb - 1) & b` (which balloons time to $O(k \cdot 4^n)$ and includes invalid bits outside `b`).
  - Forgetting `dp[i][b] = dp[i - 1][b]` (or missing `dp[1][b] = sums[b]`).
  - Thinking `sums[b]` could overflow 32-bit `int` here (it can't since $12 \times 10^7 < 2^{31}$).
- **When to Reuse This Pattern:** Any problem assigning/partitioning $n \le 12\text{--}15$ elements into `k` buckets minimizing the max load (e.g., Fair Distribution of Cookies, Minimum Number of Work Sessions).
- **Similar Problems:**
  - [Minimum Number of Work Sessions to Finish the Tasks](https://leetcode.com/problems/minimum-number-of-work-sessions-to-finish-the-tasks/) (Medium)
  - [Find Minimum Time to Finish All Jobs II](https://leetcode.com/problems/find-minimum-time-to-finish-all-jobs-ii/) (Medium)
