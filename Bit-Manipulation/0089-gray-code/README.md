# 89. Gray Code

## A. Problem Overview

| Field | Details |
| --- | --- |
| **Problem #** | 89 |
| **Title** | Gray Code |
| **Difficulty** | Medium |
| **Topics & Patterns** | Math, Backtracking, Bit Manipulation |
| **LeetCode URL** | [Gray Code](https://leetcode.com/problems/gray-code/) |
| **C++ Solution** | [0089-gray-code.cpp](./0089-gray-code.cpp) |

## B. Understand the Problem

- **What is given?** An integer `n` (`1 <= n <= 16`).
- **What to find?** Return **any** valid `n`-bit Gray code sequence of length `2^n`.
- **Conditions & Constraints:**
  - Every integer is in the inclusive range `[0, 2^n - 1]`.
  - The first integer is `0`.
  - No integer appears more than once.
  - Every pair of **adjacent** integers differs by **exactly one bit** in binary.
  - The **first and last** integers also differ by **exactly one bit** (cyclic property).
  - `1 <= n <= 16`.
- **Expected output:** A `vector<int>` containing `2^n` integers forming a valid Gray code.

## C. Examples

### Example 1
```text
Input: n = 2
Output: [0,1,3,2]
Explanation:
The binary representation of [0,1,3,2] is [00,01,11,10].
- 00 and 01 differ by one bit
- 01 and 11 differ by one bit
- 11 and 10 differ by one bit
- 10 and 00 differ by one bit
[0,2,3,1] is also a valid gray code sequence, whose binary representation is [00,10,11,01].
- 00 and 10 differ by one bit
- 10 and 11 differ by one bit
- 11 and 01 differ by one bit
- 01 and 00 differ by one bit
```

### Example 2
```text
Input: n = 1
Output: [0,1]
```
- Binary `[0, 1]`: differs by 1 bit both forward and wrapping around.

## D. Brute Force Approach

Use **backtracking / DFS** to try building a Hamiltonian cycle over the `2^n`-vertex hypercube:
1. Start at `0`, mark it visited.
2. Try flipping each of the `n` bits (`curr ^ (1 << b)`). If unvisited, recurse.
3. Stop when all `2^n` numbers are placed and the last number differs from `0` by 1 bit.

This requires a visited array, recursion stack, and trying up to `n` transitions per node (`O(n * 2^n)` worst-case exploration). A closed-form bit formula eliminates recursion and visited tracking completely.

## E. Optimized Approach

- **Main observation:** The standard binary-reflected Gray code has a famous one-line closed-form formula:
  ```text
  gray(i) = i ^ (i >> 1)
  ```
- **Why it works (beginner intuition):**
  - When `i` increments to `i + 1`, its binary representation flips some trailing block of `1`s to `0`s and flips the `0` just left of them to `1`—say positions `k, k-1, ..., 0`.
  - When you shift right by `1`, `i >> 1` also flips positions `k-1, ..., 0` (every bit in that block except the highest one, `k`!).
  - When you XOR `i` with `i >> 1`, the changes at positions `k-1, ..., 0` **cancel out**, leaving **only bit `k` flipped**!
  - Thus `gray(i)` and `gray(i + 1)` always differ by **exactly 1 bit**.
  - For wraparound: `gray(0) = 0` and `gray(2^n - 1) = (111...1) ^ (011...1) = 100...0` (`2^(n-1)`), which differs from `0` in only the MSB!
  - **Uniqueness:** The mapping `g(i) = i ^ (i >> 1)` is a bijection on `[0, 2^n - 1]` (every bit of `i` can be uniquely recovered top-down from `g(i)` via prefix XOR).
- **Alternative reflection construction:** Start with `[0]`, and for each bit `b` from `0` to `n - 1`, append the existing sequence in reverse order with bit `b` set (`ans[j] | (1 << b)`). Both approaches generate the exact same `[0, 1, 3, 2]` sequence.

## F. Step-by-Step Dry Run

Tracing **Example 1:** `n = 2` (`1 << 2 = 4` iterations).

| `i` | `i` (binary) | `i >> 1` (binary) | `i ^ (i >> 1)` (binary) | Decimal value | Differing bit from previous |
| --- | --- | --- | --- | --- | --- |
| `0` | `00` | `00` | `00` | `0` | (start) |
| `1` | `01` | `00` | `01` | `1` | bit `0` |
| `2` | `10` | `01` | `11` | `3` | bit `1` |
| `3` | `11` | `01` | `10` | `2` | bit `0` |

Wraparound check: `gray(3) = 10` and `gray(0) = 00` differ only in bit `1`. Output: **`[0, 1, 3, 2]`**.

## G. Visual Explanation

```mermaid
flowchart LR
    G0["00 (0)"] -- "flip bit 0" --> G1["01 (1)"]
    G1 -- "flip bit 1" --> G3["11 (3)"]
    G3 -- "flip bit 0" --> G2["10 (2)"]
    G2 -- "flip bit 1 (wrap)" --> G0
```

Each step around the 2-bit cycle flips strictly one bit, walking the edges of a 2D square (and for general `n`, a Hamiltonian cycle on an `n`-dimensional hypercube).

## H. C++ Solution

```cpp
/*
 * Problem: 89. Gray Code
 * Difficulty: Medium
 * Primary Topic: Bit Manipulation
 * Approach: Generate reflected binary sequence using i ^ (i >> 1)
 * Time Complexity: O(2^n)
 * Space Complexity: O(2^n)
 * Link: https://leetcode.com/problems/gray-code/
 */

class Solution {
public:
    vector<int> grayCode(int n) {
        vector<int> ans;

        for (int i = 0; i < (1 << n); i++) {
            ans.push_back(i ^ (i >> 1));
        }

        return ans;
    }
};
```

### Code Walkthrough
- `1 << n` computes `2^n` (for `1 <= n <= 16`, this is at most `65,536`, safely fitting in signed 32-bit `int`).
- `i ^ (i >> 1)` computes the `i`-th reflected binary Gray code in `O(1)` time.
- Minor optimization note: adding `ans.reserve(1 << n);` before the loop avoids repeated vector reallocations for larger `n`.

## I. Complexity Analysis

- **Time Complexity:** `O(2^n)`. The loop runs `2^n` times, doing constant-time bit operations per iteration. (Optimal since the output itself has `2^n` integers.)
- **Space Complexity:** `O(2^n)` for the returned `ans` vector. Auxiliary extra space beyond the output is `O(1)`.

## J. Key Learnings

- **Main DSA concept:** Reflected Binary Gray Code (`i ^ (i >> 1)`).
- **Key observation:** XORing an integer with itself shifted right by 1 collapses every binary carry cascade into a single bit flip.
- **Common mistakes:**
  - Using `1 << n` without thinking about overflow when `n >= 31` (safe here because `n <= 16`).
  - Forgetting that Gray code is **not** unique—any valid sequence meeting the 1-bit rule is accepted.
- **When to reuse this pattern:** Generating all `n`-bit subsets where consecutive states should change by only 1 element (hardware encoders, Karnaugh maps, state transitions).
- **Similar problems:**
  - [1-bit and 2-bit Characters](https://leetcode.com/problems/1-bit-and-2-bit-characters/) (Easy)
