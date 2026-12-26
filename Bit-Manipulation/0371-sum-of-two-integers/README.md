# 371. Sum of Two Integers

## A. Problem Overview

| Field | Details |
| --- | --- |
| **Problem #** | 371 |
| **Title** | Sum of Two Integers |
| **Difficulty** | Medium |
| **Topics & Patterns** | Math, Bit Manipulation |
| **LeetCode URL** | [Sum of Two Integers](https://leetcode.com/problems/sum-of-two-integers/) |
| **C++ Solution** | [0371-sum-of-two-integers.cpp](./0371-sum-of-two-integers.cpp) |

## B. Understand the Problem

- **What is given?** Two integers `a` and `b`.
- **What to find?** Return `a + b` **without** using the `+` or `-` operators.
- **Conditions & Constraints:**
  - `-1000 <= a, b <= 1000` (so negative inputs must work properly!).
- **Expected output:** The integer sum `a + b`.

## C. Examples

### Example 1
```text
Input: a = 1, b = 2
Output: 3
```
- Binary: `01 + 10 = 11` (`3`).

### Example 2
```text
Input: a = 2, b = 3
Output: 5
```
- Binary: `010 + 011 = 101` (`5`). Notice the carry generated at bit `1` moves left to bit `2`.

## D. Brute Force Approach

Since the problem explicitly bans `+` and `-`, looping `b` times with `a++` or `a--` violates the spirit of the constraint and takes `O(|b|)` time. Hardware CPUs themselves add integers using bitwise logic gates—a **half-adder** / **full-adder** circuit—which works in `O(1)` time for 32-bit integers.

## E. Optimized Approach

- **Main observation:** Binary addition splits cleanly into two bitwise operations:
  1. **Sum without carries:** `a ^ b` (`0+0=0`, `0+1=1`, `1+0=1`, `1+1=0`).
  2. **Carries only:** `(a & b) << 1` (a carry is generated **only** when both bits are `1`, and it shifts one position to the left).
- **Iterative propagation:** Repeat `sum = a ^ b`, `carry = (a & b) << 1`, assigning `a = sum` and `b = carry`, until `b == 0` (no carries remain!).
- **Crucial C++ safety detail (negative numbers!):**
  - Left-shifting a **negative signed `int`** is **undefined behavior** in C++.
  - Casting to `unsigned int` first—`unsigned int carry = (unsigned int)(a & b) << 1;`—guarantees well-defined two's-complement wraparound shifting! When the carry shifts past bit 31, it cleanly drops off, so the loop **always terminates** in at most 32 iterations even for negative numbers like `-1 + 1`.
- **Note on optimality:** `O(1)` time and `O(1)` space is optimal.

## F. Step-by-Step Dry Run

Tracing **Example 2:** `a = 2` (`0010`), `b = 3` (`0011`).

| Iteration | `a` (bin / dec) | `b` (bin / dec) | `a & b` | `carry = (unsigned)(a & b) << 1` | New `a = a ^ b` | New `b = carry` |
| --- | --- | --- | --- | --- | --- | --- |
| Init | `0010` (`2`) | `0011` (`3`) | — | — | `2` | `3` |
| 1 | `0010` (`2`) | `0011` (`3`) | `0010` (`2`) | `0100` (`4`) | `0001` (`1`) | `0100` (`4`) |
| 2 | `0001` (`1`) | `0100` (`4`) | `0000` (`0`) | `0000` (`0`) | `0101` (`5`) | `0000` (`0`) |
| Stop | `0101` (`5`) | `0` | — | `b == 0` → exit | Return **`5`** | — |

Also verify negative inputs (`a = -3`, `b = 4` in 32-bit two's complement):
- Iter 1: `a = -3 (...1101)`, `b = 4 (...0100)` → `a & b = 4`, `carry = 8`, `a ^ b = -7 (...1001)`.
- Iter 2: `a = -7 (...1001)`, `b = 8 (...1000)` → `a & b = 8`, `carry = 16`, `a ^ b = -15 (...0001)`... carries march left until bit 31 overflows out of `unsigned int`, leaving `b = 0` and `a = 1`.

## G. Visual Explanation

```mermaid
flowchart LR
    S["Start: a, b"] --> C{"b != 0 ?"}
    C -- Yes --> A["carry = (unsigned int)(a & b) << 1"]
    A --> B["a = a ^ b (sum without carry)"]
    B --> D["b = carry"]
    D --> C
    C -- No --> E["Return a"]
```

Each loop iteration mimics one stage of a digital ripple-carry adder: XOR combines differing bits, while AND+shift pushes every `1 + 1` carry one bit to the left until no carries remain.

## H. C++ Solution

```cpp
/*
 * Problem: 371. Sum of Two Integers
 * Difficulty: Medium
 * Primary Topic: Bit Manipulation
 * Approach: Iterative XOR sum and unsigned left-shifted AND carry
 * Time Complexity: O(1)
 * Space Complexity: O(1)
 * Link: https://leetcode.com/problems/sum-of-two-integers/
 */

class Solution {
public:
    int getSum(int a, int b) {
        while (b != 0) {
            unsigned int carry = (unsigned int)(a & b) << 1;
            a = a ^ b;
            b = carry;
        }

        return a;
    }
};
```

### Code Walkthrough
- `while (b != 0)` continues while there is still a pending carry.
- `(unsigned int)(a & b) << 1` prevents C++ undefined behavior when `a & b` has its sign bit set (negative numbers) and drops any overflow beyond bit 31.
- `a = a ^ b;` computes the carry-free sum.
- `b = carry;` moves the carry into `b` for the next round.

## I. Complexity Analysis

- **Time Complexity:** `O(1)`. Because `a` and `b` are 32-bit integers and each iteration pushes the lowest set carry bit strictly left by at least 1 position, the loop runs at most `32` times.
- **Space Complexity:** `O(1)` auxiliary space—only a single `unsigned int carry`.

## J. Key Learnings

- **Main DSA concept:** Binary half-adder simulation (`sum = a ^ b`, `carry = (a & b) << 1`).
- **Key observation:** Addition is literally repeated XOR + shifted-AND until the carry becomes zero—and two's complement makes the exact same formula work for negative numbers!
- **Common mistakes:**
  - Writing `(a & b) << 1` without casting to `unsigned int`, causing runtime errors under sanitizers (UBSan) on negative inputs like `-1 + 1`.
  - Overwriting `a = a ^ b` *before* computing `carry = (a & b) << 1`.
- **When to reuse this pattern:** Bitwise arithmetic problems and low-level system design where arithmetic operators are restricted.
- **Similar problems:**
  - [Add Two Numbers](https://leetcode.com/problems/add-two-numbers/) (Medium)
