# 2060. Check if an Original String Exists Given Two Encoded Strings

## A. Problem Overview

| Field | Details |
| :--- | :--- |
| **Problem #** | 2060 |
| **Title** | Check if an Original String Exists Given Two Encoded Strings |
| **Difficulty** | Hard |
| **Topics & Patterns** | String, Dynamic Programming, Memoization, State Compression |
| **LeetCode URL** | [Check if an Original String Exists Given Two Encoded Strings](https://leetcode.com/problems/check-if-an-original-string-exists-given-two-encoded-strings/) |
| **C++ Solution** | [2060-check-if-an-original-string-exists-given-two-encoded-strings.cpp](./2060-check-if-an-original-string-exists-given-two-encoded-strings.cpp) |

---

## B. Understand the Problem

- **What is given?** Two encoded strings `s1` and `s2` containing only lowercase English letters and digits `'1'`–`'9'`.
  - An encoding splits an original lowercase string into non-empty chunks and optionally replaces some chunks with their decimal lengths (with **no more than 3 consecutive digits** anywhere).
  - Crucially, consecutive digits can be split **arbitrarily**! For example, `"123"` could mean `123`, `12 + 3`, `1 + 23`, or `1 + 2 + 3` wildcard letters.
- **What to find?** Return `true` if there exists **at least one** original lowercase string that can encode to **both** `s1` and `s2`; otherwise `false`.
- **Conditions:**
  - `1 <= s1.length, s2.length <= 40`
  - Digits are strictly `'1'`–`'9'` (no `'0'`).
  - At most 3 consecutive digits in either string.
- **Expected output:** A boolean (`true` or `false`).

---

## C. Examples

### Example 1
```text
Input: s1 = "internationalization", s2 = "i18n"
Output: true
Explanation: It is possible that "internationalization" was the original string.
- "internationalization"
  -> Split:       ["internationalization"]
  -> Do not replace any element
  -> Concatenate:  "internationalization", which is s1.
- "internationalization"
  -> Split:       ["i", "nternationalizatio", "n"]
  -> Replace:     ["i", "18",                 "n"]
  -> Concatenate:  "i18n", which is s2
```

### Example 2
```text
Input: s1 = "l123e", s2 = "44"
Output: true
Explanation: It is possible that "leetcode" was the original string.
- "leetcode"
  -> Split:      ["l", "e", "et", "cod", "e"]
  -> Replace:    ["l", "1", "2",  "3",   "e"]
  -> Concatenate: "l123e", which is s1.
- "leetcode"
  -> Split:      ["leet", "code"]
  -> Replace:    ["4",    "4"]
  -> Concatenate: "44", which is s2.
```

### Example 3
```text
Input: s1 = "a5b", s2 = "c5b"
Output: false
Explanation: It is impossible.
- The original string encoded as s1 must start with the letter 'a'.
- The original string encoded as s2 must start with the letter 'c'.
```

### Constraints
- `1 <= s1.length, s2.length <= 40`
- `s1` and `s2` consist of digits `1-9` (inclusive), and lowercase English letters only.
- The number of consecutive digits in `s1` and `s2` does not exceed `3`.

---

## D. Brute Force Approach

1. Recursively expand every digit run in `s1` and `s2` into all possible concrete wildcard counts (e.g., `"123"` → `6`, `15`, `24`, `123` wildcards).
2. Materialize both expanded strings (up to ~1000+ characters each) and check if they can align character-by-character.

- **Time Complexity:** Exponential in the number of digit groups (each 3-digit run creates up to 4 splits).
- **Space Complexity:** Exponential / huge string allocations.
- **Why optimization is needed:** We never need to remember *which* letters matched wildcards—we only need to know **how many wildcards ahead one string currently is**!

---

## E. Optimized Approach

- **Main Observation (Signed Length-Difference DP):**
  Define `solve(i, j, diff)` = can `s1[i..]` and `s2[j..]` match if:
  - **`diff > 0`**: `s1` currently has `diff` pending wildcard characters **ahead** of `s2` (so `s2` must consume `diff` more characters to catch up).
  - **`diff < 0`**: `s2` currently has `|diff|` pending wildcard characters **ahead** of `s1` (so `s1` must consume `|diff|` more characters to catch up).
  - **`diff == 0`**: Both pointers are perfectly aligned at the exact same position in the original string.
- **Transitions:**
  1. **Base case:** If `i == s1.size() && j == s2.size()`, return `diff == 0`.
  2. **Expand digits in `s1`:** If `s1[i]` is a digit, read 1, 2, or 3 consecutive digits into `num` (up to `k < i + 3`) and try `solve(k + 1, j, diff + num)`.
  3. **Expand digits in `s2`:** If `s2[j]` is a digit, read 1, 2, or 3 consecutive digits into `num` (up to `k < j + 3`) and try `solve(i, k + 1, diff - num)`.
  4. **Consume a literal letter:**
     - If `diff > 0` and `s2[j]` is lowercase: match `s2[j]` against one wildcard of `s1` → `solve(i, j + 1, diff - 1)`.
     - Else if `diff < 0` and `s1[i]` is lowercase: match `s1[i]` against one wildcard of `s2` → `solve(i + 1, j, diff + 1)`.
     - Else if `diff == 0` and both are in bounds: they must match (`s1[i] == s2[j]`) → `solve(i + 1, j + 1, 0)`.
- **Data Structures:** Memoization map `unordered_map<string, bool> dp` keyed by `"i,j,diff"`.
- **Why `diff` stays bounded:** Since there are at most 3 consecutive digits, each digit expansion adds at most `999` and we consume literals as soon as possible, so `|diff|` stays bounded by `D` (≤ ~1000).
- **Subtle Optimization / Caveat:**
  - Using `unordered_map<string, bool>` with string concatenation is very readable and avoids offset bugs, though a fixed 3D array `int dp[41][41][2000]` (with offset `+1000`) has significantly lower constant overhead.
  - Note also that when `s1[i]` is a digit and `s2[j]` is a letter with `diff > 0`, falling through to the `else if` block after the `s1` digit loop finishes is harmless (it still preserves correctness because digit expansion and letter consumption commute with respect to `diff`), though returning early when a digit position has no valid expansion would trim a bit of extra recursion.

---

## F. Step-by-Step Dry Run

Trace the winning execution path on **Example 2**: `s1 = "l123e"`, `s2 = "44"`.

| Call `(i, j, diff)` | `s1[i]` | `s2[j]` | Action Taken | Next Call |
| :---: | :---: | :---: | :--- | :---: |
| `(0, 0, 0)` | `'l'` | `'4'` | `s2[0]` is digit → pick `num = 4` (`k = 0`) | `(0, 1, -4)` |
| `(0, 1, -4)` | `'l'` | `'4'` | `s2[1]` is digit → pick `num = 4` (`k = 1`) | `(0, 2, -8)` |
| `(0, 2, -8)` | `'l'` | end | `diff < 0`, consume literal `'l'` (`diff + 1`) | `(1, 2, -7)` |
| `(1, 2, -7)` | `'1'` | end | `s1[1]` is digit → pick `num = 1` (`k = 1`) | `(2, 2, -6)` |
| `(2, 2, -6)` | `'2'` | end | `s1[2]` is digit → pick `num = 2` (`k = 2`) | `(3, 2, -4)` |
| `(3, 2, -4)` | `'3'` | end | `s1[3]` is digit → pick `num = 3` (`k = 3`) | `(4, 2, -1)` |
| `(4, 2, -1)` | `'e'` | end | `diff < 0`, consume literal `'e'` (`diff + 1`) | `(5, 2, 0)` |
| `(5, 2, 0)` | end | end | Base case: `diff == 0` | **`true`** |

Other splits of `"123"` (`12 + 3 = 15`, `1 + 23 = 24`, `123`) leave `diff > 0` when both strings end and return `false`, whereas `1 + 2 + 3` balances `4 + 4 - 1 - 1 = 6` exactly!

---

## G. Visual Explanation

```mermaid
flowchart TD
    A["solve(i, j, diff)"] --> B{"(i,j,diff) in dp?"}
    B -->|Yes| C["Return dp[key]"]
    B -->|No| D{"i == m and j == n?"}
    D -->|Yes| E["Return diff == 0"]
    D -->|No| F{"s1[i] is digit?"}
    F -->|Yes| G["Try 1..3 digit num: solve(k+1, j, diff+num)"]
    F -->|No| H{"s2[j] is digit?"}
    G --> H
    H -->|Yes| I["Try 1..3 digit num: solve(i, k+1, diff-num)"]
    H -->|No| J{"Compare diff sign"}
    I --> J
    J -->|"diff > 0"| K["Consume s2[j]: diff - 1"]
    J -->|"diff < 0"| L["Consume s1[i]: diff + 1"]
    J -->|"diff == 0 and s1[i] == s2[j]"| M["Advance both: diff = 0"]
```

**Walkthrough:** Tracking only the relative wildcard balance `diff` avoids constructing any concrete original string. Whenever both pointers hit digits, we branch on 1–3 digit interpretations; whenever literals appear, `diff` absorbs them until both pointers align at `(m, n, 0)`.

---

## H. C++ Solution

```cpp
/*
 * Problem: 2060. Check if an Original String Exists Given Two Encoded Strings
 * Difficulty: Hard
 * Primary Topic: Dynamic Programming
 * Approach: Top-down memoized DP tracking indices and length difference
 * Time Complexity: O(m * n * D)
 * Space Complexity: O(m * n * D)
 * Link: https://leetcode.com/problems/check-if-an-original-string-exists-given-two-encoded-strings/
 */

class Solution {
public:
    unordered_map<string, bool> dp;

    bool solve(string &s1, string &s2, int i, int j, int diff) {
        string key = to_string(i) + "," + to_string(j) + "," + to_string(diff);

        if (dp.count(key)) return dp[key];

        if (i == s1.size() && j == s2.size()) {
            return diff == 0;
        }

        bool ans = false;

        if (i < s1.size() && isdigit(s1[i])) {
            int num = 0;

            for (int k = i; k < s1.size() && k < i + 3 && isdigit(s1[k]); k++) {
                num = num * 10 + (s1[k] - '0');

                if (solve(s1, s2, k + 1, j, diff + num)) {
                    return dp[key] = true;
                }
            }
        }

        if (j < s2.size() && isdigit(s2[j])) {
            int num = 0;

            for (int k = j; k < s2.size() && k < j + 3 && isdigit(s2[k]); k++) {
                num = num * 10 + (s2[k] - '0');

                if (solve(s1, s2, i, k + 1, diff - num)) {
                    return dp[key] = true;
                }
            }
        }

        if (diff > 0 && j < s2.size() && islower(s2[j])) {
            ans = solve(s1, s2, i, j + 1, diff - 1);
        }
        else if (diff < 0 && i < s1.size() && islower(s1[i])) {
            ans = solve(s1, s2, i + 1, j, diff + 1);
        }
        else if (diff == 0 && i < s1.size() && j < s2.size()) {
            if (s1[i] == s2[j]) {
                ans = solve(s1, s2, i + 1, j + 1, 0);
            }
        }

        return dp[key] = ans;
    }

    bool possiblyEquals(string s1, string s2) {
        dp.clear();
        return solve(s1, s2, 0, 0, 0);
    }
};
```

### Code Breakdown
- **`unordered_map<string, bool> dp;`** — Caches visited `(i, j, diff)` states; cleared at the start of `possiblyEquals` so multiple calls stay isolated.
- **`if (i == s1.size() && j == s2.size()) return diff == 0;`** — Succeeds only when both strings finish with zero leftover wildcard debt.
- **Digit loops (`k < i + 3 && isdigit(...)`)** — Parses all valid 1-, 2-, and 3-digit prefixes, pushing `diff` positive for `s1` and negative for `s2`.
- **`diff > 0` / `diff < 0` / `diff == 0` branches** — Consumes one lowercase letter against the opposite string's wildcard credit, or checks exact character equality when aligned.

---

## I. Complexity Analysis

- **Time Complexity: $O(m \cdot n \cdot D)$**
  Where $m = |s1| \le 40$, $n = |s2| \le 40$, and $D$ is the range of reachable `diff` values (in the worst case $\approx 2000$ since consecutive digit runs are capped at 3 digits, so max step is 999). Each state performs at most $O(1)$ work (up to 3 digits checked per side). *Note: hashing string keys adds a small constant factor compared to a flat 3D `bool` array.*
- **Space Complexity: $O(m \cdot n \cdot D)$**
  For storing memoized `(i, j, diff)` entries in `dp` plus up to $O(m + n)$ recursion stack depth.

---

## J. Key Learnings

- **Main DSA Concept:** State-Compression Memoization using a Signed Offset (`diff`).
- **Key Observation:** Two pointers don't have to move in lockstep on the original string—a single signed integer `diff` encodes exactly how many wildcard characters one string owes the other.
- **Common Mistakes:**
  - Forgetting that consecutive digits like `"123"` can be partitioned in multiple ways (`1+2+3`, `12+3`, `1+23`, `123`).
  - Returning `true` at `i == m && j == n` without checking `diff == 0`.
  - Accidentally checking `s1[i] == s2[j]` when `diff == 0` without verifying neither index is out of bounds.
  - Using `dp[i][j]` without clearing `dp` between test cases.
- **When to Reuse This Pattern:** Comparing run-length or wildcard-compressed strings without expanding them (e.g., Valid Word Abbreviation, Wildcard Matching variations).
- **Similar Problems:**
  - [Valid Word Abbreviation](https://leetcode.com/problems/valid-word-abbreviation/) (Easy)
  - [Check If Two String Arrays are Equivalent](https://leetcode.com/problems/check-if-two-string-arrays-are-equivalent/) (Easy)
