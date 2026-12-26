# 38. Count and Say

## A. Problem Overview

- **Problem Number:** 38
- **Title:** Count and Say
- **Difficulty:** Medium
- **Topics & Patterns:** String, Run-Length Encoding (RLE), Iteration
- **LeetCode Link:** [Count and Say](https://leetcode.com/problems/count-and-say/)
- **C++ Solution:** [0038-count-and-say.cpp](./0038-count-and-say.cpp)

## B. Understand the Problem

- **What is given?** A positive integer `n` (`1 <= n <= 30`).
- **What do we need to find?** The `n`-th term in the **count-and-say** sequence:
  - Term `1` is `"1"`.
  - Every subsequent term `countAndSay(n)` is the **run-length encoding (RLE)** of `countAndSay(n - 1)`.
- **What is Run-Length Encoding (RLE)?** Group consecutive identical digits and replace each maximal group with `<group count><digit>`. For example, `"3322251"` becomes `"23" + "32" + "15" + "11" = "23321511"`.
- **Expected output:** Return the `n`-th string in the sequence.

## C. Examples

### Example 1

```text
Input: n = 4
Output: "1211"
Explanation:
countAndSay(1) = "1"
countAndSay(2) = RLE of "1" = "11"
countAndSay(3) = RLE of "11" = "21"
countAndSay(4) = RLE of "21" = "1211"
```

### Example 2

```text
Input: n = 1
Output: "1"
Explanation:
This is the base case.
```

### Constraints

- `1 <= n <= 30`

## D. Brute Force Approach

The direct recursive definition (`countAndSay(n) = RLE(countAndSay(n - 1))`) computes the exact same chain of strings from `1` up to `n`, using `O(n)` extra call-stack frames and allocating intermediate strings at each level. Since each term depends **only** on the immediately preceding term, converting recursion to an iterative loop removes the call-stack overhead cleanly.

## E. Optimized Approach

- **Main observation:** Because term `i` depends solely on term `i - 1`, we only need to maintain the current string `s` and build the next string `temp` using run-length encoding.
- **Follow-up satisfied:** The problem explicitly asks, *"Could you solve it iteratively?"* — this solution does exactly that.
- **How RLE works in one pass:**
  1. Start with `j = 0`.
  2. Record `ch = s[j]` and reset `count = 0`.
  3. Advance `j` while `j < s.size()` and `s[j] == ch`, incrementing `count`.
  4. Append `to_string(count)` followed by `ch` to `temp`.
  5. Repeat until `j == s.size()`, then replace `s = temp`.
- **Data structures used:** Only two strings (`s` and `temp`) and loop counters (`i`, `j`, `count`, `ch`).
- **Fun mathematical fact:** When starting from `"1"`, no run of `4` identical digits ever appears in any term (by Conway's Look-and-Say theorem), so every count is `1`, `2`, or `3` and string lengths grow roughly by Conway's constant `lambda ≈ 1.303577` per step. Using `to_string(count)` still keeps the code clean and general.
- **Minor C++ note:** `s = move(temp);` would avoid copying `temp` into `s` on every step.

## F. Step-by-Step Dry Run

Trace on `n = 5`. Initially: `s = "1"`.

| Term `i` | Input `s` | Groups `(count, ch)` scanned by `j` | Built `temp` | New `s` |
| --- | --- | --- | --- | --- |
| 1 (base) | — | — | — | `"1"` |
| 2 | `"1"` | `(1, '1')` | `"11"` | `"11"` |
| 3 | `"11"` | `(2, '1')` | `"21"` | `"21"` |
| 4 | `"21"` | `(1, '2')`, `(1, '1')` | `"1211"` | `"1211"` |
| 5 | `"1211"` | `(1, '1')`, `(1, '2')`, `(2, '1')` | `"111221"` | **`"111221"`** |

For Example 1 (`n = 4`), the loop stops after `i = 4` and returns **`"1211"`**. For Example 2 (`n = 1`), the loop `for (int i = 2; i <= 1; i++)` executes `0` times and returns **`"1"`**.

## G. Visual Explanation

```mermaid
flowchart TD
    A["Initialize s = '1'"] --> B["Loop i = 2 to n"]
    B --> C["temp = '', j = 0"]
    C --> D{"j < s.size()?"}
    D -- "Yes" --> E["ch = s[j], count = 0"]
    E --> F{"j < s.size() and s[j] == ch?"}
    F -- "Yes" --> G["count++, j++"]
    G --> F
    F -- "No" --> H["temp += to_string(count) + ch"]
    H --> D
    D -- "No" --> I["s = temp"]
    I --> J{"More terms i + 1 <= n?"}
    J -- "Yes" --> B
    J -- "No" --> K["Return s"]
```

The inner `while` loop consumes one complete maximal run of identical digits at a time, appending its length and digit to `temp`.

## H. C++ Solution

```cpp
/*
 * Problem: 38. Count and Say
 * Difficulty: Medium
 * Primary Topic: Strings
 * Approach: Iterative run-length encoding from 1 to n
 * Time Complexity: O(n * L)
 * Space Complexity: O(L)
 * Link: https://leetcode.com/problems/count-and-say/
 */

class Solution {
public:
    string countAndSay(int n) {
        string s = "1";

        for (int i = 2; i <= n; i++) {
            string temp;
            int j = 0;

            while (j < s.size()) {
                int count = 0;
                char ch = s[j];

                while (j < s.size() && s[j] == ch) {
                    count++;
                    j++;
                }

                temp += to_string(count);
                temp += ch;
            }

            s = temp;
        }

        return s;
    }
};
```

### Code Walkthrough

- **Base case:** Starting with `s = "1"` and looping from `i = 2` naturally handles `n = 1` without a separate `if` check.
- **Outer `while (j < s.size())`:** Processes one run of equal consecutive characters per iteration.
- **Inner `while (j < s.size() && s[j] == ch)`:** Counts the exact length of the current run; `j` advances monotonically so each character is inspected only once per term.
- **`temp += to_string(count); temp += ch;`:** Writes the RLE pair for that group.

## I. Complexity Analysis

- **Time Complexity:** `O(n * L)` as a simple upper bound, where `L` is the length of `countAndSay(n)` (and note that because lengths grow geometrically by roughly `1.3036` per step, the true sum of all term lengths `sum_{i=1}^{n} |s_i|` is even tighter: `O(L)` total, where `L` itself grows exponentially in `n`, reaching `4,462` chars at `n = 30`).
- **Space Complexity:** `O(L)`
  - Only the current string `s` and the newly built string `temp` are held in memory at once.

## J. Key Learnings

- **Main DSA concept:** Iterative simulation of Run-Length Encoding (RLE).
- **Key observation:** Two nested `while` loops sharing the same index `j` scan each character exactly once per round while naturally separating consecutive groups.
- **Common mistakes:**
  - Forgetting to flush the final group when building RLE with a `for` loop comparing `s[i]` and `s[i - 1]`. (Using a run-consuming inner `while` loop avoids this bug completely!)
  - Writing `temp += (count + '0')` without thinking about multi-digit counts in general RLE problems (`to_string(count)` is always safer).
  - Forgetting `j < s.size()` inside the inner `while` loop.
- **When to reuse this pattern:** String compression, grouping consecutive equal elements, scanning streaks/runs in arrays.
- **Similar problems:**
  - [Encode and Decode Strings](https://leetcode.com/problems/encode-and-decode-strings/) (Medium)
  - [String Compression](https://leetcode.com/problems/string-compression/) (Medium)
