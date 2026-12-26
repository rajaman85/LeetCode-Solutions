# 43. Multiply Strings

## A. Problem Overview

- **Problem Number:** 43
- **Title:** Multiply Strings
- **Difficulty:** Medium
- **Topics & Patterns:** Math, String, Simulation
- **LeetCode URL:** [https://leetcode.com/problems/multiply-strings/](https://leetcode.com/problems/multiply-strings/)
- **C++ Solution:** [./0043-multiply-strings.cpp](./0043-multiply-strings.cpp)

## B. Understand the Problem

- **What is given?** Two non-negative integers `num1` and `num2` represented as digit strings (each up to 200 digits long, no leading zeros except `"0"` itself).
- **What do we need to find?** Their exact product `num1 * num2`, returned as a string.
- **Important conditions:**
  - You must **not** use built-in BigInteger libraries or convert the whole strings directly into integers (they can easily exceed 64-bit integer limits!).
- **Expected output:** A string representing the product with no leading zeros (except `"0"` if the product is zero).

## C. Examples

**Example 1:**

- **Input:** `num1 = "2", num2 = "3"`
- **Output:** `"6"`
- **Explanation:** `2 * 3 = 6`.

**Example 2:**

- **Input:** `num1 = "123", num2 = "456"`
- **Output:** `"56088"`
- **Explanation:** `123 * 456 = 49200 + 6150 + 738 = 56088`.

**Constraints:**

- `1 <= num1.length, num2.length <= 200`
- `num1` and `num2` consist of digits only.
- Both `num1` and `num2` do not contain any leading zero, except the number `0` itself.

## D. Brute Force Approach

Simulate grade-school multiplication by generating `m` separate partial-product strings (one per digit of `num2`, shifted by trailing zeros) and repeatedly calling a string-addition helper to sum them all together.

- **Time Complexity:** `O(n * m + m * (n + m))` = `O(m * (n + m))` with extra string allocations on every row.
- **Space Complexity:** `O(n + m)` (or higher if storing all intermediate rows before summing).
- **Why optimize?** Storing intermediate strings and repeatedly adding them creates unnecessary code and overhead. Writing every single-digit product directly into its exact place in one `vector<int>` of size `n + m` eliminates all helper functions!

## E. Optimized Approach

The submitted solution uses **direct index-mapped grade-school multiplication** in a single `vector<int> res(n + m, 0)`.

- **Main observation:**
  - The product of an `n`-digit number and an `m`-digit number has **at most `n + m` digits**.
  - When multiplying digit `num1[i]` and digit `num2[j]` (0-indexed from the left), their product ALWAYS lands at indices **`i + j`** (tens/carry digit) and **`i + j + 1`** (ones digit) in `res`!
  - Double check with `num1 = "123"` (`n=3`), `num2 = "456"` (`m=3`):
    - Ones × Ones: `i = 2, j = 2` -> ones position `2 + 2 + 1 = 5` (last index of size-6 vector!).
    - Hundreds × Hundreds: `i = 0, j = 0` -> tens position `0 + 0 = 0`, ones position `0 + 0 + 1 = 1`.
- **Carry propagation happens automatically:** Adding `mul + res[i + j + 1]` gives `sum`. Storing `sum % 10` at `res[i + j + 1]` and adding `sum / 10` to `res[i + j]` keeps every cell in `[0, 9]` after the loop finishes — wait: could `res[i + j]` temporarily exceed `9`? Yes, *only until* an outer/earlier `(i, j)` iteration processes that position (since we loop `i` and `j` right-to-left, and the carry added to `i + j` is always `<= 9` when previous sums are `< 100`: wait, `9*9 + 9 = 90`, `90 / 10 = 9`!). At the very end, `res[0]` can be at most `9`. Every cell ends as a clean single digit!
- **Leading zeros:** Skip leading `0`s in `res` and convert the remaining digits to a string. (The upfront check `if (num1 == "0" || num2 == "0") return "0";` handles the zero result cleanly.)
- *(Textbook note: For extremely huge numbers with tens of thousands of digits, Karatsuba `O(n^1.585)` or FFT `O(n log n)` exist, but for `n, m <= 200`, this `O(n * m)` grade-school algorithm is optimal in clarity and speed.)*

## F. Step-by-Step Dry Run

Trace on Example 2: `num1 = "123"` (`n = 3`), `num2 = "456"` (`m = 3`).
Initial `res` (size 6): `[0, 0, 0, 0, 0, 0]`.

| `i` (`num1[i]`) | `j` (`num2[j]`) | `mul` | `res[i+j+1]` (old) | `sum` | `res[i+j+1] = sum%10` | `res[i+j] += sum/10` | `res` after step |
|----------------:|----------------:|------:|-------------------:|------:|----------------------:|---------------------:|------------------|
| `2` (`'3'`) | `2` (`'6'`) | `18` | `0` (`res[5]`) | `18` | `res[5] = 8` | `res[4] += 1` | `[0, 0, 0, 0, 1, 8]` |
| `2` (`'3'`) | `1` (`'5'`) | `15` | `1` (`res[4]`) | `16` | `res[4] = 6` | `res[3] += 1` | `[0, 0, 0, 1, 6, 8]` |
| `2` (`'3'`) | `0` (`'4'`) | `12` | `1` (`res[3]`) | `13` | `res[3] = 3` | `res[2] += 1` | `[0, 0, 1, 3, 6, 8]` |
| `1` (`'2'`) | `2` (`'6'`) | `12` | `6` (`res[4]`) | `18` | `res[4] = 8` | `res[3] += 1` | `[0, 0, 1, 4, 8, 8]` |
| `1` (`'2'`) | `1` (`'5'`) | `10` | `4` (`res[3]`) | `14` | `res[3] = 4` | `res[2] += 1` | `[0, 0, 2, 4, 8, 8]` |
| `1` (`'2'`) | `0` (`'4'`) | `8` | `2` (`res[2]`) | `10` | `res[2] = 0` | `res[1] += 1` | `[0, 1, 0, 4, 8, 8]` |
| `0` (`'1'`) | `2` (`'6'`) | `6` | `4` (`res[3]`) | `10` | `res[3] = 0` | `res[2] += 1` | `[0, 1, 1, 0, 8, 8]` |
| `0` (`'1'`) | `1` (`'5'`) | `5` | `1` (`res[2]`) | `6` | `res[2] = 6` | `res[1] += 0` | `[0, 1, 6, 0, 8, 8]` |
| `0` (`'1'`) | `0` (`'4'`) | `4` | `1` (`res[1]`) | `5` | `res[1] = 5` | `res[0] += 0` | `[0, 5, 6, 0, 8, 8]` |

Strip leading zero (`res[0] == 0`), read indices `1..5` -> `"56088"`. Exact match!

## G. Visual Explanation

```mermaid
flowchart TD
    A["Input: num1 (len n), num2 (len m)"] --> B{"num1 == '0' or num2 == '0'?"}
    B -- "Yes" --> C["Return '0'"]
    B -- "No" --> D["Allocate res(n + m, 0)"]
    D --> E["For i = n - 1 down to 0, j = m - 1 down to 0"]
    E --> F["mul = (num1[i] - '0') * (num2[j] - '0')"]
    F --> G["sum = mul + res[i + j + 1]"]
    G --> H["res[i + j + 1] = sum % 10; res[i + j] += sum / 10"]
    H --> I{"More pairs?"}
    I -- "Yes" --> E
    I -- "No" --> J["Skip leading zeros in res"]
    J --> K["Convert remaining digits to string and return"]
```

Every digit pair `(i, j)` writes straight into its permanent decimal column `(i + j, i + j + 1)` without building separate shifted rows.

## H. C++ Solution

```cpp
/*
 * Problem: 43. Multiply Strings
 * Difficulty: Medium
 * Primary Topic: Math
 * Approach: Grade-school digit multiplication into a result vector
 * Time Complexity: O(n * m)
 * Space Complexity: O(n + m)
 * Link: https://leetcode.com/problems/multiply-strings/
 */

class Solution {
public:
    string multiply(string num1, string num2) {
        if (num1 == "0" || num2 == "0")
            return "0";

        int n = num1.size(), m = num2.size();
        vector<int> res(n + m, 0);

        for (int i = n - 1; i >= 0; i--) {
            for (int j = m - 1; j >= 0; j--) {
                int mul = (num1[i] - '0') * (num2[j] - '0');
                int sum = mul + res[i + j + 1];

                res[i + j + 1] = sum % 10;
                res[i + j] += sum / 10;
            }
        }

        string ans;
        int i = 0;

        while (i < res.size() && res[i] == 0)
            i++;

        while (i < res.size())
            ans += to_string(res[i++]);

        return ans;
    }
};
```

**Code Walkthrough:**

- Early return handles `"0"` inputs cleanly so the leading-zero skip loop never produces an empty string.
- `vector<int> res(n + m, 0)` holds the maximum possible number of product digits.
- `(num1[i] - '0')` converts ASCII digit chars into integer digits `0..9`.
- Notice `res[i + j + 1] = sum % 10` (assignment, since `sum` already includes old `res[i + j + 1]`) and `res[i + j] += sum / 10` (`+=`, preserving any existing value in the carry slot!).
- Minor efficiency note: `ans.push_back('0' + res[i++]);` would avoid creating a temporary string per digit compared to `to_string(...)`.

## I. Complexity Analysis

- **Time Complexity:** `O(n * m)`
  - The nested loops visit every pair of digits `(i, j)` once: `n * m` iterations of `O(1)` work.
  - Converting `res` to `ans` takes `O(n + m)`.
- **Space Complexity:** `O(n + m)` for the `res` vector and the output string `ans`.

## J. Key Learnings

- **Main DSA Concept:** Position-indexed array simulation of **elementary multiplication**.
- **Key Observation:** `num1[i] * num2[j]` always contributes to indices `i + j` (carry) and `i + j + 1` (ones) of an `n + m` sized result array.
- **Common Mistakes:**
  - Writing `res[i + j] = sum / 10` instead of `+=`, wiping out previously accumulated digits!
  - Forgetting `res[i + j + 1] = sum % 10` after adding `res[i + j + 1]` into `sum` (double-counting).
  - Forgetting to handle `"0"` inputs or strip leading zeros.
- **When to Reuse This Pattern:** Arbitrary-precision arithmetic (big integers, polynomial multiplication, factorial of large numbers).
- **Similar Problems:**
  - [Add Two Numbers](https://leetcode.com/problems/add-two-numbers/) (Medium)
  - [Plus One](https://leetcode.com/problems/plus-one/) (Easy)
  - [Add Binary](https://leetcode.com/problems/add-binary/) (Medium)
  - [Add Strings](https://leetcode.com/problems/add-strings/) (Easy)
