# 137. Single Number II

## A. Problem Overview

| Field | Details |
| --- | --- |
| **Problem #** | 137 |
| **Title** | Single Number II |
| **Difficulty** | Medium |
| **Topics & Patterns** | Array, Bit Manipulation |
| **LeetCode URL** | [Single Number II](https://leetcode.com/problems/single-number-ii/) |
| **C++ Solution** | [0137-single-number-ii.cpp](./0137-single-number-ii.cpp) |
| **Visualization** | [Open interactive visualization](./visualization.html) |

## B. Understand the Problem

- **What is given?** An integer array `nums` where **every element appears exactly three times**, except for **one** element that appears **exactly once**.
- **What to find?** Return that single element.
- **Conditions & Constraints:**
  - Must have linear runtime complexity `O(n)` and constant extra space `O(1)`.
  - `1 <= nums.length <= 3 * 10^4`.
  - `-2^31 <= nums[i] <= 2^31 - 1` (full 32-bit signed integer range, including negative numbers and `INT_MIN`!).
- **Expected output:** The unique integer appearing once.

## C. Examples

### Example 1
```text
Input: nums = [2,2,3,2]
Output: 3
```
- `2` appears 3 times; `3` appears once.

### Example 2
```text
Input: nums = [0,1,0,1,0,1,99]
Output: 99
```
- `0` and `1` appear 3 times each; `99` appears once.

## D. Brute Force Approach

1. **Hash map:** Count frequency of each integer and return the key with count `1`. Time `O(n)`, Space `O(n)` — violates `O(1)` space requirement.
2. **Sort:** Sort `nums` and inspect elements in groups of `3`. Time `O(n log n)`, Space `O(1)`–`O(log n)` — violates `O(n)` time requirement.

Plain XOR from *Single Number* fails here because `a ^ a ^ a = a` (odd count!), so triples don't cancel.

## E. Optimized Approach

- **Main observation:** Generalize XOR (which is "count bits modulo **2**") to **count bits modulo 3**!
  - Look at any single bit position `i` (`0..31`) independently across all numbers in `nums`.
  - Every number that appears **3 times** contributes either `0` or `3` to the count of `1`-bits at position `i`.
  - Therefore, `count % 3` completely strips away all triples and leaves **strictly the `i`-th bit of the single number** (`0` or `1`)!
- **Data structures:** Zero extra arrays—just `int ans = 0` and a loop counter `count`.
- **Important C++ detail:** The code sets bit `i` using `ans |= (1u << i);` (unsigned `1u`!). Using `1 << 31` on a signed `int` is undefined behavior in C++, whereas `1u << 31` cleanly sets the sign bit (MSB) for negative answers (like `-2` or `INT_MIN`).
- **Minor C++ note:** Right-shifting negative signed `int` (`num >> i`) is implementation-defined prior to C++20, though arithmetic right shift is universal on GCC/Clang/MSVC and standardized in C++20, so `((num >> i) & 1)` reads the correct two's-complement bit.
- **Alternative textbook approach:** A single-pass bitmask finite-state machine (`ones = (ones ^ num) & ~twos; twos = (twos ^ num) & ~ones;`) achieves `O(n)` in **1 pass** instead of 32 passes, though counting bits modulo 3 is far easier to understand, prove, and generalize to any repetition count `k`!

## F. Step-by-Step Dry Run

Tracing **Example 1:** `nums = [2, 2, 3, 2]`. Binary (lowest 4 bits): `2 = 0010`, `2 = 0010`, `3 = 0011`, `2 = 0010`.

| Bit `i` | Bits of `[2, 2, 3, 2]` | `count` | `count % 3` | Set bit `i`? | `ans` (binary / decimal) |
| --- | --- | --- | --- | --- | --- |
| `0` | `0, 0, 1, 0` | `1` | `1` | Yes (`ans \|= 1u << 0`) | `0001` (`1`) |
| `1` | `1, 1, 1, 1` | `4` | `1` | Yes (`ans \|= 1u << 1`) | `0011` (`3`) |
| `2` | `0, 0, 0, 0` | `0` | `0` | No | `0011` (`3`) |
| `3..31` | all `0` | `0` | `0` | No | `0011` (**`3`**) |

Return **`3`**. Notice how for **any** negative unique number, bit `31` has `count % 3 == 1`, so `1u << 31` reconstructs the exact two's-complement negative integer!

## G. Visual Explanation

```mermaid
flowchart TD
    A["For each bit position i = 0 .. 31"] --> B["count = number of elements with bit i == 1"]
    B --> C{"count % 3 != 0 ?"}
    C -- Yes --> D["ans |= (1u << i)"]
    C -- No --> E["leave bit i as 0"]
    D --> F["Next bit position"]
    E --> F
```

Because each element appearing 3 times adds a multiple of `3` to every bit column's sum, taking each column modulo `3` isolates the exact 32-bit binary representation of the single number.

[Open interactive visualization](./visualization.html)

## H. C++ Solution

```cpp
/*
 * Problem: 137. Single Number II
 * Difficulty: Medium
 * Primary Topic: Bit Manipulation
 * Approach: Count set bits at each of 32 positions modulo 3
 * Time Complexity: O(n)
 * Space Complexity: O(1)
 * Link: https://leetcode.com/problems/single-number-ii/
 */

class Solution {
public:
    int singleNumber(vector<int>& nums) {
        int ans = 0;

        for (int i = 0; i < 32; i++) {
            int count = 0;

            for (int num : nums) {
                if ((num >> i) & 1)
                    count++;
            }

            if (count % 3)
                ans |= (1u << i);
        }

        return ans;
    }
};
```

### Code Walkthrough
- Outer loop checks every bit position `i` from `0` (LSB) to `31` (MSB / sign bit).
- Inner loop counts how many elements in `nums` have bit `i` set.
- `if (count % 3)` checks whether the unique number has bit `i` equal to `1` (since triples add `0` or `3`, leaving `count % 3` in `{0, 1}`).
- `ans |= (1u << i);` uses unsigned literal `1u` to avoid signed-shift undefined behavior when `i == 31`.

## I. Complexity Analysis

- **Time Complexity:** `O(32 * n) = O(n)`. The outer loop runs a fixed constant `32` times, and the inner loop scans `n` elements.
- **Space Complexity:** `O(1)` auxiliary space—only scalar variables `ans`, `i`, `count`, `num`.

## J. Key Learnings

- **Main DSA concept:** Per-bit modular arithmetic counting (generalized XOR for repetition factor `k`).
- **Key observation:** Bit positions are completely independent; counting `1`s mod `k` cancels every element appearing `k` times.
- **Common mistakes:**
  - Writing `1 << i` instead of `1u << i` (triggers signed overflow UB in C++ when `i == 31`).
  - Only looping up to 31 bits and breaking on negative numbers.
- **When to reuse this pattern:** Any "every element appears `k` times except one" problem (`k = 3, 4, 5, ...`).
- **Similar problems:**
  - [Single Number](https://leetcode.com/problems/single-number/) (Easy)
  - [Single Number III](https://leetcode.com/problems/single-number-iii/) (Medium)
  - [Find the XOR of Numbers Which Appear Twice](https://leetcode.com/problems/find-the-xor-of-numbers-which-appear-twice/) (Easy)
