# 5. Longest Palindromic Substring

## A. Problem Overview

- **Problem Number:** 5
- **Title:** Longest Palindromic Substring
- **Difficulty:** Medium
- **Topics & Patterns:** Two Pointers, String, Dynamic Programming, Expand Around Center, Manacher
- **LeetCode Link:** [Longest Palindromic Substring](https://leetcode.com/problems/longest-palindromic-substring/)
- **C++ Solution:** [0005-longest-palindromic-substring.cpp](./0005-longest-palindromic-substring.cpp)
- **Interactive Visualization:** [Open interactive visualization](./visualization.html)

## B. Understand the Problem

- **What is given?** A single string `s` consisting only of digits and English letters (uppercase and lowercase), with length between `1` and `1000`.
- **What do we need to find?** The longest contiguous substring of `s` that reads the exact same forward and backward (a palindrome).
- **Important conditions:**
  - A substring must be contiguous (no skipping characters).
  - Palindrome matching is case-sensitive (`'a' != 'A'`).
  - If multiple palindromic substrings share the maximum length, any one of them is a valid answer.
- **Expected output:** Return that longest palindromic substring itself.

## C. Examples

### Example 1

```text
Input: s = "babad"
Output: "bab"
Explanation: "aba" is also a valid answer.
```

Both `"bab"` (indices `0..2`) and `"aba"` (indices `1..3`) have length `3`, and no length-4 or length-5 substring is a palindrome.

### Example 2

```text
Input: s = "cbbd"
Output: "bb"
```

`"bb"` (indices `1..2`) is an even-length palindrome of length `2`. All other palindromes are single characters of length `1`.

### Constraints

- `1 <= s.length <= 1000`
- `s` consist of only digits and English letters.

## D. Brute Force Approach

1. Enumerate every substring `s[i..j]` with `0 <= i <= j < n`.
2. For each substring, check whether it is a palindrome using two pointers from `i` and `j` moving inward.
3. Track the start index and maximum length of the longest valid palindrome seen so far.

- **Time Complexity:** `O(n^3)` — `O(n^2)` substrings, each taking up to `O(n)` time to verify.
- **Space Complexity:** `O(1)` auxiliary space.
- **Why optimization is needed:** For `n = 1000`, `n^3` is roughly `10^9` operations (about `1.67 * 10^8` checks even after halving), which risks timing out in strict environments.

## E. Optimized Approach

- **Main observation:** Every palindrome mirrors symmetrically around its **center**. Instead of checking outer substrings and working inward, start at each possible center and expand outward while `s[l] == s[r]`.
- **Two types of centers:**
  - **Odd-length center:** `(i, i)` — a single character (e.g., `"aba"` expands from `'b'`).
  - **Even-length center:** `(i, i + 1)` — the gap between two adjacent characters (e.g., `"abba"` expands from the gap between the two `'b'`s).
- **Data structures used:** Only integer indices (`start`, `maxLen`, `l`, `r`) — no DP table or extra arrays needed.
- **Why it works:** There are only `n` odd centers and `n - 1` even centers (`2n - 1` total, though our loop runs `(i, i + 1)` for all `i < n` and safely skips `i = n - 1` because `r < n` fails immediately). Expanding stops the instant characters mismatch or leave bounds, so every maximal palindrome is guaranteed to be discovered.
- **Beginner intuition:** Think of dropping a pebble at each position and watching ripples spread left and right as long as both sides look identical.
- **Further optimization note:** While this submitted **Expand Around Center** solution runs in `O(n^2)` time and `O(1)` space (very fast in practice and clean for interviews), **Manacher's Algorithm** is a textbook optimal alternative that achieves `O(n)` time and `O(n)` space by reusing previously matched palindrome radii.

## F. Step-by-Step Dry Run

Trace on **Example 1:** `s = "babad"` (`n = 5`). Initially: `start = 0`, `maxLen = 1`.

| Center `i` | Mode | Initial `(l, r)` | Expansion Steps (`s[l] == s[r]`) | Best Valid Span | `start` | `maxLen` |
| --- | --- | --- | --- | --- | --- | --- |
| 0 | Odd | `(0, 0)` | `s[0]='b' == s[0]='b'` (len 1), then `l=-1` stops | `"b"` (len 1) | 0 | 1 |
| 0 | Even | `(0, 1)` | `s[0]='b' != s[1]='a'` stops | none | 0 | 1 |
| 1 | Odd | `(1, 1)` | `s[1]='a'=='a'` (1), `s[0]='b'==s[2]='b'` (3), then `l=-1` stops | `"bab"` (len 3) | **0** | **3** |
| 1 | Even | `(1, 2)` | `s[1]='a' != s[2]='b'` stops | none | 0 | 3 |
| 2 | Odd | `(2, 2)` | `s[2]='b'=='b'` (1), `s[1]='a'==s[3]='a'` (3), `s[0]='b' != s[4]='d'` stops | `"aba"` (len 3, not `> 3`) | 0 | 3 |
| 2 | Even | `(2, 3)` | `s[2]='b' != s[3]='a'` stops | none | 0 | 3 |
| 3 | Odd | `(3, 3)` | `s[3]='a'=='a'` (1), `s[2]='b' != s[4]='d'` stops | `"a"` (len 1) | 0 | 3 |
| 3 | Even | `(3, 4)` | `s[3]='a' != s[4]='d'` stops | none | 0 | 3 |
| 4 | Odd | `(4, 4)` | `s[4]='d'=='d'` (1), then `r=5` stops | `"d"` (len 1) | 0 | 3 |
| 4 | Even | `(4, 5)` | `r=5 >= n` stops immediately | none | 0 | 3 |

Final result: `s.substr(0, 3)` = **`"bab"`**. Because the update uses strict `>` (`r - l + 1 > maxLen`), `"bab"` stays chosen over `"aba"`.

## G. Visual Explanation

```mermaid
flowchart TD
    A["Input s (length n), start = 0, maxLen = 1"] --> B["Loop center i = 0 to n - 1"]
    B --> C["Odd center: l = i, r = i"]
    C --> D{"l >= 0 and r < n and s[l] == s[r]?"}
    D -- "Yes" --> E["If r - l + 1 > maxLen, update start and maxLen"]
    E --> F["Expand: l--, r++"]
    F --> D
    D -- "No" --> G["Even center: l = i, r = i + 1"]
    G --> H{"l >= 0 and r < n and s[l] == s[r]?"}
    H -- "Yes" --> I["If r - l + 1 > maxLen, update start and maxLen"]
    I --> J["Expand: l--, r++"]
    J --> H
    H -- "No" --> K{"More centers i + 1 < n?"}
    K -- "Yes" --> B
    K -- "No" --> L["Return s.substr(start, maxLen)"]
```

For each center index `i`, the algorithm runs two symmetric expansion loops — first treating `i` as a single-character odd center, then treating `(i, i + 1)` as an even center gap. Only `start` and `maxLen` are updated, avoiding repeated string slicing until the very end.

[Open interactive visualization](./visualization.html)

## H. C++ Solution

```cpp
/*
 * Problem: 5. Longest Palindromic Substring
 * Difficulty: Medium
 * Primary Topic: Strings
 * Approach: Expand around every odd and even palindrome center
 * Time Complexity: O(n^2)
 * Space Complexity: O(1)
 * Link: https://leetcode.com/problems/longest-palindromic-substring/
 */

class Solution {
public:
    string longestPalindrome(string s) {
        int n = s.size();
        int start = 0, maxLen = 1;

        for (int i = 0; i < n; i++) {
            int l = i, r = i;

            while (l >= 0 && r < n && s[l] == s[r]) {
                if (r - l + 1 > maxLen) {
                    start = l;
                    maxLen = r - l + 1;
                }
                l--;
                r++;
            }

            l = i;
            r = i + 1;

            while (l >= 0 && r < n && s[l] == s[r]) {
                if (r - l + 1 > maxLen) {
                    start = l;
                    maxLen = r - l + 1;
                }
                l--;
                r++;
            }
        }

        return s.substr(start, maxLen);
    }
};
```

### Code Walkthrough

- **`int start = 0, maxLen = 1;`:** Since `1 <= s.length <= 1000`, every non-empty string has at least a length-1 palindrome starting at index `0`.
- **First `while` loop (`l = i, r = i`):** Expands outward for **odd-length** palindromes centered at character `i`.
- **Second `while` loop (`l = i, r = i + 1`):** Expands outward for **even-length** palindromes centered between characters `i` and `i + 1`.
- **Window length formula:** When `s[l..r]` is a palindrome, its length is `r - l + 1`. Storing `(start, maxLen)` avoids constructing substrings inside the inner loop.
- **`return s.substr(start, maxLen);`:** Extracts the winning substring once at the end.

## I. Complexity Analysis

- **Time Complexity:** `O(n^2)`
  - The outer loop runs `n` times.
  - Each of the two inner `while` loops can expand up to `n / 2` steps in the worst case (for example, `s = "aaaaaa..."`).
  - Total character comparisons are bounded by `O(n^2)`.
- **Space Complexity:** `O(1)`
  - Only a fixed number of integer variables (`n`, `start`, `maxLen`, `i`, `l`, `r`) are used as auxiliary memory (excluding the output substring returned at the end).

## J. Key Learnings

- **Main DSA concept:** Center expansion (Two Pointers moving outward instead of inward).
- **Key observation:** Any palindrome is uniquely determined by its center (odd or even) and how far matching characters extend symmetrically.
- **Common mistakes:**
  - Forgetting even-length centers `(i, i + 1)` — breaks inputs like `"cbbd"` or `"abba"`.
  - Using `r - l` instead of `r - l + 1` for the palindrome length.
  - Calling `s.substr(...)` inside the inner loop, adding unnecessary allocations and copying overhead.
  - Assuming `s` could be empty in unconstrained interviews (always worth guarding `if (s.empty()) return "";` when constraints aren't given).
- **When to reuse this pattern:** Counting all palindromic substrings, checking symmetric patterns around pivot positions, or finding maximal mirrors inside strings/arrays.
- **Similar problems:**
  - [Shortest Palindrome](https://leetcode.com/problems/shortest-palindrome/) (Hard)
  - [Palindrome Permutation](https://leetcode.com/problems/palindrome-permutation/) (Easy)
  - [Palindrome Pairs](https://leetcode.com/problems/palindrome-pairs/) (Hard)
  - [Longest Palindromic Subsequence](https://leetcode.com/problems/longest-palindromic-subsequence/) (Medium)
