# 2301. Match Substring After Replacement

## A. Problem Overview

- **Problem Number:** 2301
- **Title:** Match Substring After Replacement
- **Difficulty:** Hard
- **Topics & Patterns:** Array, Hash Table, Lookup Matrix, String, String Matching
- **LeetCode Link:** [Match Substring After Replacement](https://leetcode.com/problems/match-substring-after-replacement/)
- **C++ Solution:** [2301-match-substring-after-replacement.cpp](./2301-match-substring-after-replacement.cpp)

## B. Understand the Problem

- **What is given?**
  - A text string `s` of length `n` and a pattern string `sub` of length `m` (`1 <= m <= n <= 5000`), containing uppercase/lowercase English letters and digits.
  - A list `mappings` (`0 <= mappings.length <= 1000`) of pairs `[old_i, new_i]`, meaning you may replace an occurrence of character `old_i` inside `sub` with `new_i`.
- **Crucial rules:**
  - Each character position in `sub` can be replaced **at most once** (so replacements are **not transitive**: `a -> b` and `b -> c` does NOT allow `a -> c`).
  - Replacements are **one-way** (`old -> new` does not allow `new -> old`).
  - Different occurrences of the same character in `sub` can choose different allowed replacements (or remain unchanged).
  - For example, in Example 3, the first `'e'` becomes `'3'` and the second `'e'` can also become `'3'` or stay `'e'` independently.
- **What do we need to find?** Whether some transformed version of `sub` appears as a contiguous substring of `s`.
- **Expected output:** Return `true` if possible, otherwise `false`.

## C. Examples

### Example 1

```text
Input: s = "fool3e7bar", sub = "leet", mappings = [["e","3"],["t","7"],["t","8"]]
Output: true
Explanation: Replace the first 'e' in sub with '3' and 't' in sub with '7'.
Now sub = "l3e7" is a substring of s, so we return true.
```

### Example 2

```text
Input: s = "fooleetbar", sub = "f00l", mappings = [["o","0"]]
Output: false
Explanation: The string "f00l" is not a substring of s and no replacements can be made.
Note that we cannot replace '0' with 'o'.
```

### Example 3

```text
Input: s = "Fool33tbaR", sub = "leetd", mappings = [["e","3"],["t","7"],["t","8"],["d","b"],["p","b"]]
Output: true
Explanation: Replace the first and second 'e' in sub with '3' and 'd' in sub with 'b'.
Now sub = "l33tb" is a substring of s, so we return true.
```

### Constraints

- `1 <= sub.length <= s.length <= 5000`
- `0 <= mappings.length <= 1000`
- `mappings[i].length == 2`
- `old_i != new_i`
- `s` and `sub` consist of uppercase and lowercase English letters and digits.
- `old_i` and `new_i` are either uppercase or lowercase English letters or digits.

## D. Brute Force Approach

Generating every possible transformed version of `sub` by trying every allowed replacement choice at every character position causes an exponential blowup (`O(d^m)`, where `d` is the number of mappings per character), which is completely infeasible for `m = 5000`. Checking each alignment against `mappings` via linear search over `mappings` is `O(n * m * |mappings|)`, which also times out (`5000 * 5000 * 1000` is way too large).

## E. Optimized Approach

- **Main observation:** Do **not** generate transformed strings! For any single alignment `s[i .. i + m - 1]`, each position `j` is completely independent: we only need to ask a yes/no question:
  > *"Can `sub[j]` stay as `sub[j]` or be replaced in one step to become `s[i + j]`?"*
- **Data structure choice (`bool can[128][128]`):**
  - All valid characters are standard ASCII (`0..127`).
  - A flat `128 x 128` boolean table takes only `16 KB` (fits right inside L1 CPU cache!) and answers `can[a][b]` in a single `O(1)` memory lookup — dramatically faster than `unordered_map<char, unordered_set<char>>`.
  - Initialize the diagonal `can[i][i] = true` (leaving a character unchanged is always allowed).
  - Mark `can[old][new] = true` directly from `mappings` (no reverse edges, no transitive closure).
- **Safe indexing:** Casting characters to `(unsigned char)` guarantees non-negative array indices.
- **Why `O(n * m)` passes easily here:** Even though `n, m <= 5000` gives `n * m <= 2.5 * 10^7` in the absolute worst case (and `(n - m + 1) * m` peaks at `n^2 / 4 ≈ 6.25 * 10^6`), nearly all alignments fail on `j = 0` or `j = 1` with a single L1-cache lookup and `break` immediately!

## F. Step-by-Step Dry Run

Trace on **Example 1:** `s = "fool3e7bar"` (`n = 10`), `sub = "leet"` (`m = 4`), `mappings = [['e','3'], ['t','7'], ['t','8']]`.

Non-diagonal `true` entries in `can`: `can['e']['3'] = true`, `can['t']['7'] = true`, `can['t']['8'] = true` (plus `can[c][c] = true` for every ASCII `c`).

| Start `i` | Window `s[i..i+3]` | Check `j = 0..3` via `can[sub[j]][s[i+j]]` | Result |
| --- | --- | --- | --- |
| 0 | `"fool"` | `j=0`: `can['l']['f']` = **false** (break) | No |
| 1 | `"ool3"` | `j=0`: `can['l']['o']` = **false** (break) | No |
| 2 | `"ol3e"` | `j=0`: `can['l']['o']` = **false** (break) | No |
| 3 | `"l3e7"` | `j=0`: `can['l']['l']`=T, `j=1`: `can['e']['3']`=T, `j=2`: `can['e']['e']`=T, `j=3`: `can['t']['7']`=T | **Match! Return `true`** |

All 4 characters matched at `i = 3`, so the function returns **`true`** immediately without testing `i = 4..6`.

## G. Visual Explanation

```mermaid
flowchart TD
    A["Build 128x128 table can (all false)"] --> B["Set can[i][i] = true for i = 0..127"]
    B --> C["For each [old, new] in mappings: can[old][new] = true"]
    C --> D["n = s.size(), m = sub.size()"]
    D --> E{"m > n?"}
    E -- "Yes" --> F["Return false"]
    E -- "No" --> G["Loop start index i = 0 to n - m"]
    G --> H["match = true, check j = 0 to m - 1"]
    H --> I{"can[sub[j]][s[i + j]]?"}
    I -- "No" --> J["match = false, break"]
    I -- "Yes" --> K{"More j < m?"}
    K -- "Yes" --> H
    K -- "No" --> L{"match == true?"}
    J --> M{"More i <= n - m?"}
    L -- "Yes" --> N["Return true"]
    L -- "No" --> M
    M -- "Yes" --> G
    M -- "No" --> O["Return false"]
```

Precomputing the `128 x 128` adjacency matrix turns every character-replacement check into one constant-time array read inside the sliding window loop.

## H. C++ Solution

```cpp
/*
 * Problem: 2301. Match Substring After Replacement
 * Difficulty: Hard
 * Primary Topic: Strings
 * Approach: 128x128 replacement lookup table with substring matching
 * Time Complexity: O(n * m)
 * Space Complexity: O(1)
 * Link: https://leetcode.com/problems/match-substring-after-replacement/
 */

class Solution {
public:
    bool matchReplacement(string s, string sub, vector<vector<char>>& mappings) {
        bool can[128][128] = {};

        for (int i = 0; i < 128; i++)
            can[i][i] = true;

        for (auto &p : mappings)
            can[(unsigned char)p[0]][(unsigned char)p[1]] = true;

        int n = s.size(), m = sub.size();

        if (m > n) return false;

        for (int i = 0; i <= n - m; i++) {
            bool match = true;

            for (int j = 0; j < m; j++) {
                unsigned char a = sub[j];
                unsigned char b = s[i + j];

                if (!can[a][b]) {
                    match = false;
                    break;
                }
            }

            if (match) return true;
        }

        return false;
    }
};
```

### Code Walkthrough

- **`bool can[128][128] = {};`:** Zero-initializes a tiny `16 KB` lookup table covering all standard ASCII characters.
- **Identity loop `can[i][i] = true;`:** Allows every character in `sub` to remain unchanged ("zero or more replacements").
- **Mapping loop:** Sets directed one-step edges `old -> new` only (enforcing both directionality and non-transitivity).
- **Sliding window with early break:** Checks each alignment `i = 0..n - m`, breaking immediately on the first position `j` where `sub[j]` cannot become `s[i + j]`.

## I. Complexity Analysis

- **Time Complexity:** `O(|mappings| + n * m)` (often summarized as `O(n * m)` since `|mappings| <= 1000` while `n * m` can reach `2.5 * 10^7`).
  - Initializing `can[128][128]` takes constant `O(128^2)` time.
  - Loading `mappings` takes `O(|mappings|)` time.
  - Sliding `sub` across `s` checks at most `(n - m + 1) * m` pairs, each in `O(1)` time.
- **Space Complexity:** `O(1)`
  - The `128 x 128` boolean matrix is constant size (`16,384` bytes), independent of input lengths.

## J. Key Learnings

- **Main DSA concept:** Fixed-size ASCII lookup matrix + sliding-window matching with early exit.
- **Key observation:** Per-character replacement rules are independent at every index, so checking feasibility is far faster than generating candidate strings.
- **Common mistakes:**
  - Treating `mappings` as bidirectional (`can[new][old] = true` fails Example 2!).
  - Applying Floyd-Warshall / transitive closure (violates "each character in `sub` cannot be replaced more than once").
  - Forgetting `can[i][i] = true` (disallowing unchanged characters).
  - Using heavy nested hash maps (`unordered_map<char, unordered_set<char>>`), which causes unnecessary hashing overhead and can trigger TLE compared to a flat `bool[128][128]` table.
- **When to reuse this pattern:** Wildcard/rule-based substring matching where character equivalence is directed and the alphabet is bounded (ASCII).
- **Similar problems:**
  - [Design Add and Search Words Data Structure](https://leetcode.com/problems/design-add-and-search-words-data-structure/) (Medium)
  - [Number of Subarrays That Match a Pattern II](https://leetcode.com/problems/number-of-subarrays-that-match-a-pattern-ii/) (Hard)
