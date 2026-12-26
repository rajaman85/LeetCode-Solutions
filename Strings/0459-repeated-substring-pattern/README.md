# 459. Repeated Substring Pattern

## A. Problem Overview

- **Problem Number:** 459
- **Title:** Repeated Substring Pattern
- **Difficulty:** Easy
- **Topics & Patterns:** String, String Matching, Rotation Trick (KMP / Z-Algorithm alternative)
- **LeetCode Link:** [Repeated Substring Pattern](https://leetcode.com/problems/repeated-substring-pattern/)
- **C++ Solution:** [0459-repeated-substring-pattern.cpp](./0459-repeated-substring-pattern.cpp)

## B. Understand the Problem

- **What is given?** A non-empty lowercase English string `s` of length `1` to `10^4`.
- **What do we need to find?** Whether `s` can be formed by taking some **proper** non-empty substring `p` (strictly shorter than `s`) and repeating `p` two or more times to produce `s` exactly.
- **Expected output:** Return `true` if such a repeating pattern exists, otherwise `false`.

## C. Examples

### Example 1

```text
Input: s = "abab"
Output: true
Explanation: It is the substring "ab" twice.
```

### Example 2

```text
Input: s = "aba"
Output: false
```

### Example 3

```text
Input: s = "abcabcabcabc"
Output: true
Explanation: It is the substring "abc" four times or the substring "abcabc" twice.
```

### Constraints

- `1 <= s.length <= 10^4`
- `s` consists of lowercase English letters.

## D. Brute Force Approach

Try every divisor `len` of `n = s.size()` with `1 <= len <= n / 2`. For each divisor, check whether `s[i] == s[i % len]` for all `i` from `len` to `n - 1` (or build the repeated pattern and compare with `s`).

- **Time Complexity:** `O(n * d(n))` where `d(n)` is the number of divisors of `n` (up to `O(n * sqrt(n))` in the worst case, or `O(n^2)` if checking every `len`).
- **Space Complexity:** `O(1)` if comparing in place via modulo indexing.
- **Why optimization is needed:** A mathematical periodicity observation reduces the entire check to just 3 lines of code!

## E. Optimized Approach

- **Main observation (Doubled String Trick):**
  - If `s` consists of a substring `p` repeated `k >= 2` times (`s = p^k`), then `s + s = p^{2k}`.
  - Removing the **first** character and the **last** character destroys the trivial copies of `s` starting at index `0` and index `n`, leaving `(p') + p^{2k - 2} + (p'')`.
  - Since `k >= 2`, `2k - 2 >= k`, so `s = p^k` **still appears** strictly inside `(s + s)[1 .. 2n - 2]`!
  - **Conversely:** If `s` appears inside `(s + s)` at some shift `1 <= shift < n`, then `s` equals a non-trivial cyclic rotation of itself (`s[i] == s[(i + shift) % n]`). By number theory, that forces `s` to have a repeating period dividing `gcd(n, shift) < n`, so `s` is composed of repeated copies of a proper substring!
- **Edge case check (`n = 1`):** For `s = "a"`, `s + s = "aa"`, `substr(1, 0)` is `""`, and `"".find("a")` returns `string::npos`, so it safely returns `false`. (Constraints guarantee `n >= 1`, avoiding unsigned underflow on `temp.size() - 2` for empty strings.)
- **Complexity caveat & KMP alternative:** The C++ standard does not guarantee linear time for `std::string::find()` — naive implementations can take `O(n^2)` worst case on adversarial strings like `"aaa...ab"`. If guaranteed worst-case `O(n)` time is required, compute the **KMP LPS array** of `s` and check `len = lps[n - 1]; return len > 0 && n % (n - len) == 0;`.

## F. Step-by-Step Dry Run

Compare **Example 1** (`"abab"`) and **Example 2** (`"aba"`):

| Input `s` | `s + s` | `temp = (s+s).substr(1, 2n-2)` | Does `temp` contain `s`? | Return |
| --- | --- | --- | --- | --- |
| `"abab"` | `"abababab"` | `"bababa"` | Yes! `"abab"` found at index `1` (`b[abab]a`) | **`true`** |
| `"aba"` | `"abaaba"` | `"baab"` | No (`"aba"` not in `"baab"`) | **`false`** |
| `"abcabcabcabc"` | `"abc...abc"` (len 24) | `"bc...ab"` (len 22) | Yes! Found at index `2` (shift `3`) | **`true`** |
| `"a"` | `"aa"` | `""` | No (`""` cannot contain `"a"`) | **`false`** |

## G. Visual Explanation

```mermaid
flowchart TD
    A["Input string s (length n >= 1)"] --> B["Build temp = s + s (length 2n)"]
    B --> C["Strip first and last char: temp = temp.substr(1, temp.size() - 2)"]
    C --> D{"temp.find(s) != string::npos?"}
    D -- "Yes" --> E["Return true (non-trivial rotation matches s)"]
    D -- "No" --> F["Return false"]
```

Trimming the boundary characters blocks the two trivial matches (`0` and `n`), so any surviving match of `s` inside `temp` proves `s` is made of a smaller repeating block.

## H. C++ Solution

```cpp
/*
 * Problem: 459. Repeated Substring Pattern
 * Difficulty: Easy
 * Primary Topic: Strings
 * Approach: Check whether s appears inside (s + s) excluding first and last char
 * Time Complexity: O(n) avg, O(n^2) worst
 * Space Complexity: O(n)
 * Link: https://leetcode.com/problems/repeated-substring-pattern/
 */

class Solution {
public:
    bool repeatedSubstringPattern(string s) {
        string temp = s + s;
        temp = temp.substr(1, temp.size() - 2);

        return temp.find(s) != string::npos;
    }
};
```

### Code Walkthrough

- **`string temp = s + s;`:** Creates all cyclic rotations of `s` as length-`n` substrings starting at indices `0..n`.
- **`temp = temp.substr(1, temp.size() - 2);`:** Removes index `0` and index `2n - 1` so only **non-trivial** rotations remain.
- **`return temp.find(s) != string::npos;`:** Returns `true` if `s` equals any of its non-trivial rotations.

## I. Complexity Analysis

- **Time Complexity:** `O(n)` average case, `O(n^2)` worst case depending on `std::string::find` implementation.
  - Creating `s + s` and `substr` takes `O(n)`.
  - Searching `s` in `temp` (length `2n - 2`) runs in linear time with KMP/two-way algorithms or `O(n^2)` worst case in naive standard-library `find()`.
- **Space Complexity:** `O(n)`
  - `temp` stores `2n` characters (plus temporary copy from `substr`).

## J. Key Learnings

- **Main DSA concept:** String periodicity and the doubled-string rotation trick (`s + s`).
- **Key observation:** A string `s` is periodic (`p^k`, `k >= 2`) if and only if `s` occurs inside `(s + s)[1 .. 2n - 2]`.
- **Common mistakes:**
  - Forgetting to drop the first and last character (then `s + s` *always* contains `s` trivially!).
  - Dropping only the first character or only the last character — you must remove *both* so neither trivial copy at index `0` nor index `n` survives.
  - Relying on `temp.size() - 2` if `s` could be empty (`0 - 2` underflows unsigned `size_t`).
- **When to reuse this pattern:** Checking cyclic rotations (LeetCode 796), detecting periodic signals/strings, and reducing rotation equality to substring search.
- **Similar problems:**
  - [Find the Index of the First Occurrence in a String](https://leetcode.com/problems/find-the-index-of-the-first-occurrence-in-a-string/) (Easy)
  - [Repeated String Match](https://leetcode.com/problems/repeated-string-match/) (Medium)
