# 136. Single Number

## A. Problem Overview

| Field | Details |
| --- | --- |
| **Problem #** | 136 |
| **Title** | Single Number |
| **Difficulty** | Easy |
| **Topics & Patterns** | Array, Bit Manipulation |
| **LeetCode URL** | [Single Number](https://leetcode.com/problems/single-number/) |
| **C++ Solution** | [0136-single-number.cpp](./0136-single-number.cpp) |

## B. Understand the Problem

- **What is given?** A non-empty integer array `nums` where **every element appears exactly twice**, except for **one** element that appears exactly once.
- **What to find?** Return that single unique element.
- **Conditions & Constraints:**
  - Must run in linear time `O(n)` and use **constant extra space `O(1)`**.
  - `1 <= nums.length <= 3 * 10^4`.
  - `-3 * 10^4 <= nums[i] <= 3 * 10^4`.
- **Expected output:** The single integer occurring once.

## C. Examples

### Example 1
```text
Input: nums = [2,2,1]
Output: 1
```
- `2` appears twice; `1` appears once.

### Example 2
```text
Input: nums = [4,1,2,1,2]
Output: 4
```
- `1` and `2` each appear twice; `4` appears once.

### Example 3
```text
Input: nums = [1]
Output: 1
```
- Only one element exists, so it is the answer.

## D. Brute Force Approach

1. **Nested loops:** For each element, count its occurrences across the entire array. Time `O(n^2)`, Space `O(1)`.
2. **Hash map / frequency count:** Count occurrences in an `unordered_map<int, int>` and return the key with count `1`. Time `O(n)`, Space `O(n)`.
3. **Sorting:** Sort `nums` and check adjacent pairs. Time `O(n log n)`, Space `O(1)`–`O(log n)`.

None of these meet **both** `O(n)` time and `O(1)` extra space simultaneously.

## E. Optimized Approach

- **Main observation:** Bitwise **XOR (`^`)** has three magical algebraic properties:
  1. **Self-inverse:** `a ^ a = 0` (any number XORed with itself cancels out).
  2. **Identity:** `a ^ 0 = a` (XORing with `0` leaves a number unchanged).
  3. **Commutative & associative:** Order does not matter (`a ^ b ^ a = (a ^ a) ^ b = 0 ^ b = b`).
- **Why it works:** XORing every number in `nums` pairs up every duplicate—even if they are far apart in the array—so every pair cancels to `0`, leaving only `0 ^ unique = unique`!
- **Note on optimality:** `O(n)` time and `O(1)` space is provably optimal.

## F. Step-by-Step Dry Run

Tracing **Example 2:** `nums = [4, 1, 2, 1, 2]`. Initial `ans = 0`.

| Step | `num` | `ans` before (binary) | `num` (binary) | `ans ^ num` (binary) | `ans` after (decimal) |
| --- | --- | --- | --- | --- | --- |
| Init | — | `000` | — | — | `0` |
| 1 | `4` | `000` | `100` | `100` | `4` |
| 2 | `1` | `100` | `001` | `101` | `5` |
| 3 | `2` | `101` | `010` | `111` | `7` |
| 4 | `1` | `111` | `001` | `110` | `6` |
| 5 | `2` | `110` | `010` | `100` | **`4`** |

Because order doesn't matter, `(4) ^ (1 ^ 1) ^ (2 ^ 2) = 4 ^ 0 ^ 0 = 4`.

## G. Visual Explanation

```mermaid
flowchart LR
    A["ans = 0"] --> B["^ 4 -> 4"]
    B --> C["^ 1 -> 5"]
    C --> D["^ 2 -> 7"]
    D --> E["^ 1 -> 6 (1s cancel)"]
    E --> F["^ 2 -> 4 (2s cancel)"]
```

Every duplicate pair cancels itself out in-place inside `ans`, leaving the single unmatched integer.

## H. C++ Solution

```cpp
/*
 * Problem: 136. Single Number
 * Difficulty: Easy
 * Primary Topic: Bit Manipulation
 * Approach: XOR all elements so duplicates cancel out
 * Time Complexity: O(n)
 * Space Complexity: O(1)
 * Link: https://leetcode.com/problems/single-number/
 */

class Solution {
public:
    int singleNumber(vector<int>& nums) {
        int ans = 0;

        for (int num : nums) {
            ans ^= num;
        }

        return ans;
    }
};
```

### Code Walkthrough
- `int ans = 0;` initializes the XOR accumulator to the identity element `0`.
- `for (int num : nums) ans ^= num;` folds every number into `ans`. Works identically for negative numbers because XOR operates bitwise on two's-complement representation.
- Returns `ans`, the only element with an odd occurrence count (1).

## I. Complexity Analysis

- **Time Complexity:** `O(n)`, where `n = nums.length`. Single pass through the array with `O(1)` XOR per element.
- **Space Complexity:** `O(1)` auxiliary space—only a single integer `ans`.

## J. Key Learnings

- **Main DSA concept:** Bitwise XOR cancellation (`a ^ a = 0`, `a ^ 0 = a`).
- **Key observation:** Even-count duplicates cancel regardless of order or sign.
- **Common mistakes:**
  - Trying to apply this trick when duplicates appear **three** times (for count 3, use bit-counting mod 3 as in *Single Number II*).
  - Forgetting to initialize `ans = 0`.
- **When to reuse this pattern:** Finding a single unpaired element, missing number in `0..n`, or any problem where pairs cancel out.
- **Similar problems:**
  - [Single Number II](https://leetcode.com/problems/single-number-ii/) (Medium)
  - [Single Number III](https://leetcode.com/problems/single-number-iii/) (Medium)
  - [Missing Number](https://leetcode.com/problems/missing-number/) (Easy)
  - [Find the Duplicate Number](https://leetcode.com/problems/find-the-duplicate-number/) (Medium)
