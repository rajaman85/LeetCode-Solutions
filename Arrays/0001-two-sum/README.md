# 1. Two Sum

## A. Problem Overview

| Field | Value |
| :--- | :--- |
| **Problem Number** | 1 |
| **Title** | Two Sum |
| **Difficulty** | Easy |
| **Topics & Patterns** | Array, Hash Table |
| **LeetCode URL** | https://leetcode.com/problems/two-sum/ |
| **C++ Solution** | [`0001-two-sum.cpp`](./0001-two-sum.cpp) |

## B. Understand the Problem

- **What is given?** An integer array `nums` and a single integer `target`.
- **What do we need to find?** The indices `[i, j]` of two **different** elements in `nums` whose values add up to `target`.
- **Conditions:**
  - Every input is guaranteed to have **exactly one** valid solution.
  - You cannot use the same element twice (`i != j`).
  - You may return the two indices in any order.
- **Expected output:** A 2-element integer array containing the matching indices.

## C. Examples

**Example 1:**
```text
Input: nums = [2,7,11,15], target = 9
Output: [0,1]
Explanation:
The sum of nums[0] and nums[1] is 2 + 7 = 9, which equals the target. Therefore, the indices [0, 1] are returned.
```

**Example 2:**
```text
Input: nums = [3,2,4], target = 6
Output: [1,2]
Explanation:
The sum of nums[1] and nums[2] is 2 + 4 = 6, which equals the target. Therefore, the indices [1, 2] are returned.
```

**Example 3:**
```text
Input: nums = [3,3], target = 6
Output: [0,1]
Explanation:
The sum of nums[0] and nums[1] is 3 + 3 = 6, which equals the target. Therefore, the indices [0, 1] are returned.
```

**Constraints:**
- `2 <= nums.length <= 10^(4)`
- `-10^(9) <= nums[i] <= 10^(9)`
- `-10^(9) <= target <= 10^(9)`
- Only one valid answer exists.

**Follow-up:** Can you come up with an algorithm that is less than `O(n^(2))` time complexity?

## D. Brute Force Approach

The most direct way to solve Two Sum is to test every unique pair of indices `(i, j)` where `i < j`:

1. Loop `i` from `0` to `n - 2`.
2. For each `i`, loop `j` from `i + 1` to `n - 1`.
3. Check whether `nums[i] + nums[j] == target`.
4. As soon as a match is found, return `{i, j}`.
5. If no pair matches (only reachable if input violates the problem guarantee), return `{}`.

Starting `j` at `i + 1` guarantees two things: we never pair an element with itself (`i != j`), and we never test the same pair twice in reversed order.

- **Time Complexity:** `O(n^2)` — there are `n * (n - 1) / 2` pairs in the worst case.
- **Space Complexity:** `O(1)` — only loop counters are used.
- **Why optimization is needed:** For `n = 10^4`, `n * (n - 1) / 2` is about `5 * 10^7` checks, which still passes here but grows quadratically for larger inputs. The follow-up explicitly asks for a sub-quadratic solution.

## E. Optimized Approach

> **Honest Note on the Submitted Solution:** The saved C++ solution in [`0001-two-sum.cpp`](./0001-two-sum.cpp) actually implements the **Brute Force** nested-loop approach (`O(n^2)` time, `O(1)` space). It is accepted on LeetCode because `n <= 10^4`.

To achieve the optimal **`O(n)` time** solution requested by the follow-up, use a **Hash Table (`unordered_map<int, int>`)**:

- **Main observation:** When standing at `nums[i]`, we do not need to scan the rest of the array to find a partner. We already know the exact number we need: `complement = target - nums[i]`.
- **Data structure:** An `unordered_map<int, int>` mapping each previously seen value to its index (`value -> index`).
- **Why it works:** For each index `i`, check if `complement` is already in the map.
  - If yes, return `{seen[complement], i}` immediately.
  - If no, insert `seen[nums[i]] = i` and continue.
  - Because we check **before** inserting, an element can never match with itself (handling Example 3 `[3, 3], target = 6` cleanly).
- **Beginner intuition:** Think of it as keeping a guestbook of numbers you already passed. Each new number simply asks, "Has my exact missing partner already signed the book?"
- **Complexity of the textbook optimal approach:** `O(n)` average time, `O(n)` space.

## F. Step-by-Step Dry Run

Tracing the **submitted brute-force code** on Example 2: `nums = [3, 2, 4]`, `target = 6` (`n = 3`):

| Step | `i` | `j` | `nums[i]` | `nums[j]` | `nums[i] + nums[j]` | `== 6`? | Action |
| :---: | :---: | :---: | :---: | :---: | :---: | :---: | :--- |
| 1 | 0 | 1 | 3 | 2 | 5 | No | Continue inner loop (`j++`) |
| 2 | 0 | 2 | 3 | 4 | 7 | No | Inner loop ends; `i++` |
| 3 | 1 | 2 | 2 | 4 | 6 | Yes | Return `{1, 2}` |

For completeness, on Example 1 (`nums = [2, 7, 11, 15]`, `target = 9`), the very first check `(i = 0, j = 1)` finds `2 + 7 = 9` and returns `{0, 1}`.

## G. Visual Explanation

```mermaid
flowchart TD
    A["Start: n = nums.size()"] --> B["i = 0"]
    B --> C{"i < n - 1?"}
    C -- No --> D["Return empty {}"]
    C -- Yes --> E["j = i + 1"]
    E --> F{"j < n?"}
    F -- No --> G["i = i + 1"]
    G --> C
    F -- Yes --> H{"nums[i] + nums[j] == target?"}
    H -- Yes --> I["Return {i, j}"]
    H -- No --> J["j = j + 1"]
    J --> F
```

The nested loops systematically explore the upper triangle of the index pair matrix (`0 <= i < j < n`), stopping immediately on the first pair that sums to `target`.

## H. C++ Solution

```cpp
/*
 * Problem: 1. Two Sum
 * Difficulty: Easy
 * Primary Topic: Arrays
 * Approach: Brute force nested loop checking all pairs
 * Time Complexity: O(n^2)
 * Space Complexity: O(1)
 * Link: https://leetcode.com/problems/two-sum/
 */

class Solution {
public:
    vector<int> twoSum(vector<int>& nums, int target) {
        int n = nums.size();
        for(int i=0;i<n-1 ;i++){
            for(int j=i+1; j<n;j++){
                if(nums[i]+nums[j]==target){
                    return {i,j};
                }
            }
        }
        return {};
    }
};
```

**Line-by-line walkthrough:**
- `int n = nums.size();` caches the array length once before looping.
- `for (int i = 0; i < n - 1; i++)` picks the first index; it stops at `n - 2` so `j = i + 1` always remains in bounds.
- `for (int j = i + 1; j < n; j++)` picks the second index strictly after `i`, avoiding self-pairing and duplicate checks.
- `if (nums[i] + nums[j] == target) return {i, j};` checks the sum and exits immediately once the unique answer is found.
  - Note: Under `-10^9 <= nums[i] <= 10^9`, the sum lies in `[-2*10^9, 2*10^9]`, which fits safely inside a 32-bit signed `int` (`[-2,147,483,648, 2,147,483,647]`).
- `return {};` acts as a fallback return statement to satisfy the compiler.

## I. Complexity Analysis

For the **submitted solution** (`0001-two-sum.cpp`):

- **Time Complexity:** `O(n^2)`
  - The outer loop runs up to `n - 1` times and the inner loop runs `n - 1 - i` times, giving `1 + 2 + ... + (n - 1) = n(n - 1)/2` comparisons in the worst case.
- **Space Complexity:** `O(1)`
  - No extra data structures are allocated; only a constant number of integer variables (`n`, `i`, `j`) are used.

*(Textbook optimal Hash Map solution: `O(n)` average time, `O(n)` space.)*

## J. Key Learnings

- **Main DSA concept:** Pair search and the classic **space-for-time tradeoff** (Brute Force `O(n^2)/O(1)` vs. Hash Map `O(n)/O(n)`).
- **Key observation:** Searching for `target - nums[i]` turns a 2-variable search into a 1-variable lookup problem.
- **Common mistakes:**
  - Starting `j` at `0` instead of `i + 1`, which can pair an element with itself (`i == j`).
  - Returning values `{nums[i], nums[j]}` instead of indices `{i, j}`.
  - When upgrading to a hash map, inserting `nums[i]` before checking `target - nums[i]` breaks inputs with duplicate values like `[3, 3], target = 6`.
- **When to reuse this pattern:** Whenever you need to find a pair (or complement) in an unsorted array with a target relation. If the array is sorted, prefer Two Pointers for `O(n)` time and `O(1)` space.
- **Similar problems:**
  - [3Sum](https://leetcode.com/problems/3sum/) (Medium)
  - [4Sum](https://leetcode.com/problems/4sum/) (Medium)
  - [Two Sum II - Input Array Is Sorted](https://leetcode.com/problems/two-sum-ii-input-array-is-sorted/) (Medium)
  - [Two Sum III - Data structure design](https://leetcode.com/problems/two-sum-iii-data-structure-design/) (Easy)
