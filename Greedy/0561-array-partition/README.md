## A. Problem Overview

| Field | Details |
| :--- | :--- |
| **Problem Number** | 561 |
| **Title** | Array Partition |
| **Difficulty** | Easy |
| **Topics & Patterns** | Array, Greedy, Sorting, Counting Sort |
| **LeetCode URL** | [Array Partition](https://leetcode.com/problems/array-partition/) |
| **C++ Solution** | [0561-array-partition.cpp](./0561-array-partition.cpp) |

## B. Understand the Problem

- **What is given?** An integer array `nums` containing exactly `2n` integers.
- **What to find?** Group the `2n` integers into `n` pairs `(a1, b1), (a2, b2), ..., (an, bn)` so that the sum `min(a1, b1) + min(a2, b2) + ... + min(an, bn)` is as **large as possible**.
- **Conditions:** Every element must be used in exactly one pair. Negative numbers and duplicates are allowed.
- **Expected output:** A single integer equal to the maximized sum of pair minimums.

## C. Examples

Official examples from LeetCode:

**Example 1:**

```
Input: nums = [1,4,3,2]
Output: 4
Explanation: All possible pairings (ignoring the ordering of elements) are:
1. (1, 4), (2, 3) -> min(1, 4) + min(2, 3) = 1 + 2 = 3
2. (1, 3), (2, 4) -> min(1, 3) + min(2, 4) = 1 + 2 = 3
3. (1, 2), (3, 4) -> min(1, 2) + min(3, 4) = 1 + 3 = 4
So the maximum possible sum is 4.
```

**Example 2:**

```
Input: nums = [6,2,6,5,1,2]
Output: 9
Explanation: The optimal pairing is (2, 1), (2, 5), (6, 6). min(2, 1) + min(2, 5) + min(6, 6) = 1 + 2 + 6 = 9.
```

**Constraints:**

- `1 <= n <= 10^(4)`
- `nums.length == 2 * n`
- `-10^(4) <= nums[i] <= 10^(4)`

## D. Brute Force Approach

1. Generate every distinct way to partition the `2n` numbers into `n` pairs.
2. Compute the sum of minimums for each pairing and keep the maximum.
3. **Complexity:** There are `(2n)! / (2^n * n!) = (2n - 1)!!` pairings — astronomical even for `n = 15`.
4. **Why optimization is needed:** We need a simple mathematical insight that avoids trying pairings altogether.

## E. Optimized Approach

- **Main observation:** In every pair `(a, b)` with `a <= b`, the larger number `b` is **thrown away** (it doesn't contribute to `min(a, b)`), and the **gap** `b - a` represents wasted value.
  - To maximize the sum of minimums, we want to **minimize the total wasted value** `sum(b - a)`.
  - If you pair the global smallest element with a huge number, you waste that huge number! Instead, pair the smallest element with the *second* smallest element so the largest numbers are preserved to pair with each other.
- **Greedy algorithm:**
  1. Sort `nums` in ascending order.
  2. Pair adjacent elements: `(nums[0], nums[1]), (nums[2], nums[3]), ..., (nums[2n-2], nums[2n-1])`.
  3. Since `nums` is sorted, the minimum of each pair is always the **even-indexed element**, so just sum `nums[0] + nums[2] + nums[4] + ...`.
- **Note on textbook alternative:** Because values are bounded within `[-10^4, 10^4]` (only `20,001` possible integers), **Counting Sort** can solve this in `O(n + K)` time and `O(K)` space. For typical sizes (`2n <= 20,000`), `std::sort` is concise, fast in practice, and uses only `O(log n)` stack space.
- **Beginner intuition:** Whenever you pair numbers and only keep the smaller one, always keep similar numbers together so a tiny number never drags down a giant one.

## F. Step-by-Step Dry Run

Tracing **Example 2:** `nums = [6, 2, 6, 5, 1, 2]`

After sorting: `[1, 2, 2, 5, 6, 6]`

| Index `i` | Pair `(nums[i], nums[i+1])` | `min` (even index `nums[i]`) | Running `sum` |
| :---: | :---: | :---: | :---: |
| `0` | `(1, 2)` | `1` | `0 + 1 = 1` |
| `2` | `(2, 5)` | `2` | `1 + 2 = 3` |
| `4` | `(6, 6)` | `6` | `3 + 6 = 9` |

Final result returned: **`9`**.

*(Note: Notice that the `sum` is the same regardless of duplicate ordering; `(1, 2), (2, 5), (6, 6)` matches the official explanation.)*

## G. Visual Explanation

```mermaid
flowchart LR
    A["Input: [6, 2, 6, 5, 1, 2]"] --> B["Sort ascending: [1, 2, 2, 5, 6, 6]"]
    B --> C["Pair adjacent elements: (1, 2) (2, 5) (6, 6)"]
    C --> D["Take even indices: 1 + 2 + 6"]
    D --> E["Return sum = 9"]
```

Sorting puts close values side by side so that the largest element is never sacrificed to a much smaller partner; only the element at even indices contributes to the final answer.

## H. C++ Solution

```cpp
/*
 * Problem: 561. Array Partition
 * Difficulty: Easy
 * Primary Topic: Greedy
 * Approach: Sort array and sum elements at even indices
 * Time Complexity: O(n log n)
 * Space Complexity: O(log n)
 * Link: https://leetcode.com/problems/array-partition/
 */

class Solution {
public:
    int arrayPairSum(vector<int>& nums) {
        sort(nums.begin(), nums.end());
        int sum=0;
        for(int i=0;i<nums.size();i+=2) sum += nums[i];
        return sum;
    }
};
```

**Line-by-line breakdown:**

- `sort(nums.begin(), nums.end());`: Orders the `2n` numbers ascending so adjacent elements form optimal pairs.
- `for (int i = 0; i < nums.size(); i += 2) sum += nums[i];`: Steps by `2` to pick the smaller element of each adjacent pair `(nums[i], nums[i+1])`.
- `return sum;`: Returns the total. (Max possible sum is `10^4 * 10^4 = 10^8`, which fits easily in a signed 32-bit `int`.)

## I. Complexity Analysis

- **Time Complexity: `O(n log n)`**
  Sorting the array of size `2n` takes `O(2n log(2n)) = O(n log n)` time, followed by an `O(n)` pass stepping by `2`.
- **Space Complexity: `O(log n)`**
  Only one integer variable `sum` is allocated; `O(log n)` comes from the recursion stack of C++ `std::sort`.

## J. Key Learnings

- **Main DSA concept:** Greedy pairing after sorting (minimizing wasted difference).
- **Key observation:** The sum of `min(a, b)` equals `(total sum - sum of |a - b|) / 2`. Minimizing the gaps between paired elements immediately points to sorting and pairing neighbors!
- **Common mistakes:**
  - Pairing the smallest with the largest element (that minimizes, or lowers, the sum instead of maximizing it!).
  - Stepping by `1` instead of `2`, or summing odd indices instead of even indices.
- **When to reuse this pattern:** Grouping/pairing problems where sorting minimizes differences or lets you directly select every `k`-th element.
- **Similar problems:**
  - [Minimum Difference Between Highest and Lowest of K Scores](https://leetcode.com/problems/minimum-difference-between-highest-and-lowest-of-k-scores/) (Easy)
  - [Minimum Cost of Buying Candies With Discount](https://leetcode.com/problems/minimum-cost-of-buying-candies-with-discount/) (Easy)
  - [All Divisions With the Highest Score of a Binary Array](https://leetcode.com/problems/all-divisions-with-the-highest-score-of-a-binary-array/) (Medium)
