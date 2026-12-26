# 28. Find the Index of the First Occurrence in a String

## A. Problem Overview

- **Problem Number:** 28
- **Title:** Find the Index of the First Occurrence in a String
- **Difficulty:** Easy
- **Topics & Patterns:** Two Pointers, String, String Matching (Sliding Window; KMP / Z-Algorithm / Boyer-Moore)
- **LeetCode Link:** [Find the Index of the First Occurrence in a String](https://leetcode.com/problems/find-the-index-of-the-first-occurrence-in-a-string/)
- **C++ Solution:** [0028-find-the-index-of-the-first-occurrence-in-a-string.cpp](./0028-find-the-index-of-the-first-occurrence-in-a-string.cpp)

## B. Understand the Problem

- **What is given?** Two lowercase English strings: `haystack` (length `n`) and `needle` (length `m`), each between `1` and `10^4` characters long.
- **What do we need to find?** The smallest (0-based) starting index `i` where `needle` appears as a contiguous substring inside `haystack`.
- **Important conditions:**
  - If `needle` appears multiple times, return the **first** (leftmost) index.
  - If `needle` does not appear anywhere (including when `m > n`), return `-1`.
- **Expected output:** Return the integer starting index or `-1`.

## C. Examples

### Example 1

```text
Input: haystack = "sadbutsad", needle = "sad"
Output: 0
Explanation: "sad" occurs at index 0 and 6.
The first occurrence is at index 0, so we return 0.
```

### Example 2

```text
Input: haystack = "leetcode", needle = "leeto"
Output: -1
Explanation: "leeto" did not occur in "leetcode", so we return -1.
```

### Constraints

- `1 <= haystack.length, needle.length <= 10^4`
- `haystack` and `needle` consist of only lowercase English characters.

## D. Brute Force Approach

Slide a window of length `m` across every valid starting position `i` from `0` to `n - m` in `haystack`, comparing characters one by one (`haystack[i + j] == needle[j]`). Stop at the first `i` where all `m` characters match (`j == m`).

- **Time Complexity:** `O(n * m)` worst case (e.g. `haystack = "aaaaaaaaab"`, `needle = "aaab"` causes almost `m` comparisons at every starting index).
- **Space Complexity:** `O(1)`.
- **Note:** This exact naive sliding-window strategy is what the submitted C++ solution implements, and it is clean, zero-space, and easily fast enough for typical inputs of length up to `10^4`.

## E. Optimized Approach

- **Submitted approach (Naive Sliding Window):**
  - Store `n = haystack.size()` and `m = needle.size()` as **signed `int`** values (crucial safety detail: if `m > n`, `n - m` is negative so the `for` loop terminates immediately and returns `-1`, avoiding unsigned `size_t` underflow!).
  - At each starting index `i`, advance `j` while characters match; the instant `haystack[i + j] != needle[j]`, break out naturally and advance `i`.
  - If `j == m`, all characters matched, so return `i`.
- **Textbook linear-time optimization (KMP / Z-Algorithm):**
  - **Main observation:** When a mismatch happens after matching `j` characters, we already know those `j` characters in `haystack`. Instead of shifting `i` forward by `1` and restarting `j` at `0`, **Knuth–Morris–Pratt (KMP)** precomputes an LPS (Longest Proper Prefix which is also a Suffix) array for `needle` in `O(m)` time so `i` never moves backward.
  - **Complexity of KMP:** `O(n + m)` guaranteed worst-case time, `O(m)` space.
  - For an Easy problem or interviews where you want to avoid KMP boilerplate unless asked for guaranteed linear time, the submitted sliding-window code is standard and crystal clear.

## F. Step-by-Step Dry Run

Trace on **Example 2:** `haystack = "leetcode"` (`n = 8`), `needle = "leeto"` (`m = 5`). Valid starts: `i = 0..3`.

| Start `i` | Window `haystack[i..i+4]` | Inner Comparisons `j` | First Mismatch | `j == m` (5)? |
| --- | --- | --- | --- | --- |
| 0 | `"leetc"` | `j=0:'l'=='l'`, `j=1:'e'=='e'`, `j=2:'e'=='e'`, `j=3:'t'=='t'`, `j=4:'c'!='o'` | `j = 4` (`'c' != 'o'`) | No |
| 1 | `"eetco"` | `j=0:'e'!='l'` | `j = 0` | No |
| 2 | `"etcod"` | `j=0:'e'!='l'` | `j = 0` | No |
| 3 | `"tcode"` | `j=0:'t'!='l'` | `j = 0` | No |

All valid starting indices exhausted; loop ends and returns **`-1`**.

On **Example 1:** `haystack = "sadbutsad"`, `needle = "sad"`: at `i = 0`, `j = 0, 1, 2` all match, exiting with `j = 3 == m`, so it immediately returns **`0`**.

## G. Visual Explanation

```mermaid
flowchart TD
    A["n = haystack.size(), m = needle.size()"] --> B["i = 0"]
    B --> C{"i <= n - m?"}
    C -- "No" --> D["Return -1"]
    C -- "Yes" --> E["j = 0"]
    E --> F{"j < m and haystack[i + j] == needle[j]?"}
    F -- "Yes" --> G["j++"]
    G --> F
    F -- "No" --> H{"j == m?"}
    H -- "Yes" --> I["Return i"]
    H -- "No" --> J["i++"]
    J --> C
```

Each outer iteration anchors `needle[0]` at `haystack[i]` and matches left-to-right until either a mismatch occurs or all `m` characters match.

## H. C++ Solution

```cpp
/*
 * Problem: 28. Find the Index of the First Occurrence in a String
 * Difficulty: Easy
 * Primary Topic: Strings
 * Approach: Naive substring comparison at each starting index
 * Time Complexity: O(n * m)
 * Space Complexity: O(1)
 * Link: https://leetcode.com/problems/find-the-index-of-the-first-occurrence-in-a-string/
 */

class Solution {
public:
    int strStr(string haystack, string needle) {
        int n = haystack.size();
        int m = needle.size();

        for (int i = 0; i <= n - m; i++) {
            int j = 0;

            while (j < m && haystack[i + j] == needle[j])
                j++;

            if (j == m)
                return i;
        }

        return -1;
    }
};
```

### Code Walkthrough

- **`int n = haystack.size(); int m = needle.size();`:** Converting `size_t` to signed `int` prevents unsigned underflow in `i <= n - m` when `needle` is longer than `haystack`.
- **Outer loop bound `i <= n - m`:** Guarantees `i + j` stays within `[0, n - 1]` for every `j` in `[0, m - 1]`.
- **Inner `while` loop:** Advances `j` character-by-character from the start of `needle`, stopping on the first mismatch.
- **`if (j == m) return i;`:** Means every character of `needle` matched starting at index `i`.

## I. Complexity Analysis

- **Time Complexity:** `O(n * m)` worst case (where `n = haystack.size()`, `m = needle.size()`).
  - There are `n - m + 1` possible starting positions, and each can match up to `m` characters before failing on the last character.
- **Space Complexity:** `O(1)`
  - Only four integer variables (`n`, `m`, `i`, `j`) are used.

## J. Key Learnings

- **Main DSA concept:** Sliding-window substring search (and motivating why KMP / Z-Algorithm exist).
- **Key observation:** Storing sizes as signed `int` avoids subtle unsigned subtraction underflow when computing `n - m`.
- **Common mistakes:**
  - Writing `i <= haystack.size() - needle.size()` directly — if `needle.size() > haystack.size()`, unsigned `size_t` wraps around to a huge positive number and crashes with out-of-bounds access!
  - Using `i < n - m` instead of `i <= n - m`, missing a match at the very end of `haystack` (e.g., `haystack = "hello"`, `needle = "lo"`).
- **When to reuse this pattern:** Simple short-string matching with `O(1)` space; upgrade to KMP/Z-Algorithm when adversarial repetitive inputs could trigger `O(n * m)`.
- **Similar problems:**
  - [Shortest Palindrome](https://leetcode.com/problems/shortest-palindrome/) (Hard)
  - [Repeated Substring Pattern](https://leetcode.com/problems/repeated-substring-pattern/) (Easy)
