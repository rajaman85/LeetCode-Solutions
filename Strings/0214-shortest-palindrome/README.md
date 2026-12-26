# 214. Shortest Palindrome

## A. Problem Overview

- **Problem Number:** 214
- **Title:** Shortest Palindrome
- **Difficulty:** Hard
- **Topics & Patterns:** String, String Matching, KMP Prefix Function (LPS), Rolling Hash, Manacher, Z-Algorithm
- **LeetCode Link:** [Shortest Palindrome](https://leetcode.com/problems/shortest-palindrome/)
- **C++ Solution:** [0214-shortest-palindrome.cpp](./0214-shortest-palindrome.cpp)
- **Interactive Visualization:** [Open interactive visualization](./visualization.html)

## B. Understand the Problem

- **What is given?** A lowercase English string `s` of length `0` to `5 * 10^4`.
- **Allowed operation:** You may prepend (add in front of `s`) any characters you want — you cannot insert in the middle or append to the end.
- **What do we need to find?** The **shortest possible palindrome** created by adding characters to the front of `s`.
- **Expected output:** Return that shortest palindrome string.

## C. Examples

### Example 1

```text
Input: s = "aacecaaa"
Output: "aaacecaaa"
```

The longest prefix of `s` that is already a palindrome is `"aacecaa"` (length `7`). Only the trailing `'a'` is unmatched, so reversing it and prepending `'a'` yields `"aaacecaaa"`.

### Example 2

```text
Input: s = "abcd"
Output: "dcbabcd"
```

The longest palindromic prefix is just `"a"` (length `1`). The remaining suffix `"bcd"` reversed is `"dcb"`, so prepending `"dcb"` yields `"dcbabcd"`.

### Constraints

- `0 <= s.length <= 5 * 10^4`
- `s` consists of lowercase English letters only.

## D. Brute Force Approach

Find the **longest palindromic prefix** `s[0..len-1]` directly by testing every length `len` from `n` down to `1` and checking if `s[0..len-1]` reads the same forward and backward. Once found, take the remaining suffix `s[len..n-1]`, reverse it, and prepend it to `s`.

- **Time Complexity:** `O(n^2)` — checking up to `n` prefixes, each taking `O(n)` comparisons.
- **Space Complexity:** `O(n)` for the returned string.
- **Why optimization is needed:** For `n = 5 * 10^4`, `n^2` is `2.5 * 10^9` operations, which times out (TLE).

## E. Optimized Approach

- **Key reduction:** Prepending the fewest characters to turn `s` into a palindrome is **identical** to finding the **longest prefix of `s` that is already a palindrome**. Whatever suffix remains after that prefix must be reversed and placed at the front.
- **Main observation (KMP trick):** Let `rev = reverse(s)`. A prefix of `s` of length `L` is a palindrome **if and only if** that exact prefix matches the suffix of `rev` of length `L`!
- **Combined string:** Construct `temp = s + "#" + rev`.
  - Why is the `'#'` sentinel mandatory? It guarantees a prefix-suffix match cannot cross from `s` into `rev` (since `'#'` never appears in `s`, which contains only lowercase `'a'`–`'z'`). Without `'#'`, a string like `"aaaa"` could falsely report a match longer than `n`!
- **Using KMP's LPS (Longest Proper Prefix which is also a Suffix) array:**
  - `lps[i]` stores the length of the longest proper prefix of `temp[0..i]` that is also a suffix of `temp[0..i]`.
  - Therefore, `len = lps.back()` is **exactly** the length of the longest palindromic prefix of `s`!
- **Constructing the answer:** The unmatched suffix of `s` has length `s.size() - len`. Its reverse is simply the first `s.size() - len` characters of `rev`, i.e. `rev.substr(0, s.size() - len)`. Prepending that to `s` gives the shortest palindrome.
- **Empty string check:** If `s = ""`, `rev = ""`, `temp = "#"`, `lps = [0]`, `len = 0`, returning `""`. Clean with zero special cases!

## F. Step-by-Step Dry Run

Trace on **Example 1:** `s = "aacecaaa"` (`n = 8`).
- `rev = "aaacecaa"`
- `temp = "aacecaaa#aaacecaa"` (length `17`, indices `0..16`)

Compute `lps[i]` for every index `i`:

| `i` | `temp[i]` | Initial `j = lps[i-1]` | Fallback While `j > 0 && temp[i] != temp[j]` | Match `temp[i] == temp[j]`? | `lps[i]` |
| --- | --- | --- | --- | --- | --- |
| 0 | `'a'` | — | base case | — | 0 |
| 1 | `'a'` | 0 | — | `'a'=='a'` -> `j=1` | 1 |
| 2 | `'c'` | 1 | `'c'!='a'` -> `j=lps[0]=0` | `'c'!='a'` -> `0` | 0 |
| 3 | `'e'` | 0 | — | `'e'!='a'` -> `0` | 0 |
| 4 | `'c'` | 0 | — | `'c'!='a'` -> `0` | 0 |
| 5 | `'a'` | 0 | — | `'a'=='a'` -> `j=1` | 1 |
| 6 | `'a'` | 1 | — | `'a'=='a'` -> `j=2` | 2 |
| 7 | `'a'` | 2 | `'a'!='c'` -> `j=lps[1]=1` | `'a'=='a'` -> `j=2` | 2 |
| 8 | `'#'` | 2 | `'#'!='c'` -> `j=1`, `'#'!='a'` -> `j=0` | `'#'!='a'` -> `0` | 0 |
| 9 | `'a'` | 0 | — | `'a'=='a'` -> `j=1` | 1 |
| 10 | `'a'` | 1 | — | `'a'=='a'` -> `j=2` | 2 |
| 11 | `'a'` | 2 | `'a'!='c'` -> `j=lps[1]=1` | `'a'=='a'` -> `j=2` | 2 |
| 12 | `'c'` | 2 | — | `'c'=='c'` -> `j=3` | 3 |
| 13 | `'e'` | 3 | — | `'e'=='e'` -> `j=4` | 4 |
| 14 | `'c'` | 4 | — | `'c'=='c'` -> `j=5` | 5 |
| 15 | `'a'` | 5 | — | `'a'=='a'` -> `j=6` | 6 |
| 16 | `'a'` | 6 | — | `'a'=='a'` -> `j=7` | **7** |

- `len = lps.back() = 7` -> longest palindromic prefix is `"aacecaa"`.
- `s.size() - len = 8 - 7 = 1`.
- `rev.substr(0, 1) = "a"`.
- Return `"a" + "aacecaaa"` = **`"aaacecaaa"`**.

## G. Visual Explanation

```mermaid
flowchart TD
    A["rev = reverse(s)"] --> B["temp = s + '#' + rev"]
    B --> C["Initialize lps array of size temp.size() with 0"]
    C --> D["Loop i = 1 to temp.size() - 1"]
    D --> E["j = lps[i - 1]"]
    E --> F{"j > 0 and temp[i] != temp[j]?"}
    F -- "Yes" --> G["j = lps[j - 1]"]
    G --> F
    F -- "No" --> H{"temp[i] == temp[j]?"}
    H -- "Yes" --> I["j++"]
    H -- "No" --> J["Keep j"]
    I --> K["lps[i] = j"]
    J --> K
    K --> L{"More i < temp.size()?"}
    L -- "Yes" --> D
    L -- "No" --> M["len = lps.back()"]
    M --> N["Return rev.substr(0, s.size() - len) + s"]
```

The sentinel `'#'` ensures `lps.back()` compares a **prefix of `s`** strictly against a **suffix of `reverse(s)`**, pinpointing the exact longest palindromic prefix in a single linear pass.

[Open interactive visualization](./visualization.html)

## H. C++ Solution

```cpp
/*
 * Problem: 214. Shortest Palindrome
 * Difficulty: Hard
 * Primary Topic: Strings
 * Approach: KMP prefix function (LPS) on s + "#" + reverse(s)
 * Time Complexity: O(n)
 * Space Complexity: O(n)
 * Link: https://leetcode.com/problems/shortest-palindrome/
 */

class Solution {
public:
    string shortestPalindrome(string s) {
        string rev = s;
        reverse(rev.begin(), rev.end());

        string temp = s + "#" + rev;
        vector<int> lps(temp.size(), 0);

        for (int i = 1; i < temp.size(); i++) {
            int j = lps[i - 1];

            while (j > 0 && temp[i] != temp[j])
                j = lps[j - 1];

            if (temp[i] == temp[j])
                j++;

            lps[i] = j;
        }

        int len = lps.back();

        return rev.substr(0, s.size() - len) + s;
    }
};
```

### Code Walkthrough

- **`string temp = s + "#" + rev;`:** Concatenates `s`, a guaranteed non-alphabet separator `'#'`, and `reverse(s)` (total length `2n + 1`).
- **KMP LPS loop:** Standard prefix-function construction. Even though there is a `while` loop inside `for`, `j` increases by at most `1` per outer iteration and strictly decreases on every `while` step, guaranteeing total `O(n)` work.
- **`int len = lps.back();`:** Gives the length of the longest prefix of `s` matching a suffix of `rev` — i.e., the longest palindromic prefix of `s`.
- **`rev.substr(0, s.size() - len) + s`:** Prepends the exact reversed unmatched suffix to `s`.

## I. Complexity Analysis

- **Time Complexity:** `O(n)`
  - Reversing `s` and concatenating `temp` take `O(n)` time (`|temp| = 2n + 1`).
  - Building the `lps` array takes amortized `O(n)` time: `j` can be incremented at most `2n` times total across the whole loop, so it can also fall back via `j = lps[j - 1]` at most `2n` times total.
  - Extracting the prefix of `rev` and concatenating with `s` takes `O(n)` time.
- **Space Complexity:** `O(n)`
  - `rev`, `temp`, and `lps` each require `O(n)` space.

## J. Key Learnings

- **Main DSA concept:** KMP prefix function (`LPS` array) applied to palindrome detection via `s + "#" + reverse(s)`.
- **Key observation:** Minimizing characters prepended to make `s` a palindrome is equivalent to maximizing the palindromic prefix of `s`.
- **Common mistakes:**
  - Omitting the `'#'` separator — allows prefix-suffix matches to bleed across the boundary and exceed `s.size()`.
  - Choosing a separator that could actually appear inside `s` (safe here because `s` only has lowercase English letters).
  - Using `if` instead of `while` for `j = lps[j - 1]` when falling back on a mismatch.
- **When to reuse this pattern:** Longest prefix/suffix matching, detecting periodic structures, string border queries, and turning palindrome problems into exact string-matching problems.
- **Similar problems:**
  - [Longest Palindromic Substring](https://leetcode.com/problems/longest-palindromic-substring/) (Medium)
  - [Find the Index of the First Occurrence in a String](https://leetcode.com/problems/find-the-index-of-the-first-occurrence-in-a-string/) (Easy)
  - [Palindrome Pairs](https://leetcode.com/problems/palindrome-pairs/) (Hard)
  - [Maximum Deletions on a String](https://leetcode.com/problems/maximum-deletions-on-a-string/) (Hard)
