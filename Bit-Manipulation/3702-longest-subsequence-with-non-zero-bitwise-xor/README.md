# 3702. Longest Subsequence With Non-Zero Bitwise XOR

## A. Problem Overview

- **Problem:** 3702. Longest Subsequence With Non-Zero Bitwise XOR
- **Difficulty:** Medium
- **Topics / Patterns:** Array, Bit Manipulation
- **Language:** C++
- **LeetCode Link:** [https://leetcode.com/problems/longest-subsequence-with-non-zero-bitwise-xor/](https://leetcode.com/problems/longest-subsequence-with-non-zero-bitwise-xor/)
- **Solution File:** [3702-longest-subsequence-with-non-zero-bitwise-xor.cpp](./3702-longest-subsequence-with-non-zero-bitwise-xor.cpp)

## B. Understand the Problem

Return the length of the longest subsequence of `nums` whose bitwise XOR is **non-zero** (or `0` if none exists).

## C. Examples

- **Example 1:** `nums = [1,2,3]` → **`2`** (`1 ^ 2 ^ 3 = 0`, removing any non-zero element makes it non-zero).
- **Example 2:** `nums = [2,3,4]` → **`3`** (`2 ^ 3 ^ 4 = 5 != 0`).

## D. Brute Force Approach

Try all `2^n` subsequences.

- **Time Complexity:** `O(n * 2^n)`.
- **Space Complexity:** `O(1)`.

## E. Optimized Approach

Just compute the total XOR `x` of the whole array and check whether any element is non-zero:
1. If **all elements are `0`**: every subsequence has XOR `0` → return **`0`**.
2. If total XOR **`x != 0`**: the entire array works → return **`n`**.
3. Otherwise (`x == 0` and at least one `num != 0`): removing that single non-zero element flips the XOR to `0 ^ num = num != 0` → return **`n - 1`**.

## F. Step-by-Step Dry Run

- `[1, 2, 3]`: `x = 0`, `nonZero = true` → return `3 - 1 =` **`2`**.
- `[2, 3, 4]`: `x = 5 != 0`, `nonZero = true` → return **`3`**.
- `[0, 0]`: `x = 0`, `nonZero = false` → return **`0`**.

## G. Visual Explanation

```mermaid
flowchart TD
    A["Compute total XOR x and nonZero flag"] --> B{"!nonZero?"}
    B -- Yes --> C["Return 0"]
    B -- No --> D{"x != 0?"}
    D -- Yes --> E["Return n"]
    D -- No --> F["Return n - 1"]
```

## H. C++ Solution

```cpp
class Solution {
public:
    int longestSubsequence(vector<int>& nums) {
        int x = 0;
        bool nonZero = false;

        for (int num : nums) {
            x ^= num;
            if (num != 0) nonZero = true;
        }

        if (!nonZero) return 0;
        return x != 0 ? nums.size() : nums.size() - 1;
    }
};
```

- Removing any non-zero value `num` from a zero-XOR array leaves `0 ^ num = num != 0`.

## I. Complexity Analysis

- **Time Complexity:** `O(n)`.
- **Space Complexity:** `O(1)`.

## J. Key Learnings

- **Main Concept:** XOR is self-inverse, so removing one non-zero value instantly breaks a total XOR of `0`.
- **Common Mistake:** Forgetting the all-zeros edge case (`[0, 0, 0]` must return `0`, not `n - 1`).
