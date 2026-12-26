# 139. Word Break

## A. Problem Overview

- **Problem Number:** 139
- **Title:** Word Break
- **Difficulty:** Medium
- **Topics & Patterns:** Array, Hash Table, String, Dynamic Programming, Trie, Memoization
- **LeetCode URL:** https://leetcode.com/problems/word-break/
- **Solution Code:** [0139-word-break.cpp](./0139-word-break.cpp)

---

## B. Understand the Problem

- **What is given?** A string `s` and a list of unique dictionary words `wordDict`.
- **What do we need to find?** Whether `s` can be split into a sequence of one or more words from `wordDict` with no leftover characters.
- **Conditions / Rules:**
  - The same word from `wordDict` may be reused any number of times.
  - Every character of `s` must belong to exactly one chosen dictionary word.
  - `1 <= s.length <= 300`, `1 <= wordDict.length <= 1000`, `1 <= wordDict[i].length <= 20`.
- **Expected output:** `true` if a valid segmentation exists, `false` otherwise.

---

## C. Examples

### Example 1

```
Input: s = "leetcode", wordDict = ["leet","code"]
Output: true
Explanation: Return true because "leetcode" can be segmented as "leet code".
```

### Example 2

```
Input: s = "applepenapple", wordDict = ["apple","pen"]
Output: true
Explanation: Return true because "applepenapple" can be segmented as "apple pen apple".
Note that you are allowed to reuse a dictionary word.
```

### Example 3

```
Input: s = "catsandog", wordDict = ["cats","dog","sand","and","cat"]
Output: false
```

### Constraints

- `1 <= s.length <= 300`
- `1 <= wordDict.length <= 1000`
- `1 <= wordDict[i].length <= 20`
- `s` and `wordDict[i]` consist of only lowercase English letters.
- All the strings of `wordDict` are unique.

---

## D. Brute Force Approach

Try every possible split index from `start`: whenever `s[start..end]` is in `wordDict`, recursively solve the remaining suffix starting at `end + 1`.

- **Time Complexity:** `O(2^n)` — e.g., `s = "aaaa...b"` with `wordDict = ["a", "aa", "aaa", ...]` branches exponentially over overlapping suffixes that all eventually fail at `'b'`.
- **Space Complexity:** `O(n + D)` (recursion stack plus dictionary set).
- **Why optimization is needed:** We repeatedly check whether the exact same prefix/suffix is breakable.

---

## E. Optimized Approach

- **Core Observation:** A prefix `s[0..i-1]` (of length `i`) can be segmented if and only if there exists **some** earlier split point `j` (`0 <= j < i`) such that:
  1. `s[0..j-1]` is already segmentable (`dp[j] == true`), **AND**
  2. the remaining substring `s[j..i-1]` (`s.substr(j, i - j)`) exists in `wordDict`.
- **Data Structures:**
  - `unordered_set<string> st` for average `O(L)` word lookup (where `L` is substring length).
  - `vector<bool> dp(n + 1, false)` where `dp[i]` means prefix of length `i` is breakable.
- **Base Case:** `dp[0] = true` (the empty prefix is trivially breakable).
- **Beginner Intuition:** Imagine walking across stepping stones from index `0` to `n`. Stone `i` is reachable if you can jump to it from any already-reachable stone `j` using a single dictionary word as a bridge.
- **Optimization Note:** The submitted code checks every `j` from `0` to `i - 1`, so worst-case `i - j` can reach `n` (giving worst-case `O(n^3)` substring creation/hashing, or `O(n^2 * L)` as noted in the code comment when `L` denotes the substring length). Since `wordDict[i].length <= 20`, skipping substrings longer than `maxWordLen` (or iterating `j` from `i - 1` down to `max(0, i - maxWordLen)`) tightens the runtime to `O(n * L^2)`. A Trie can tighten it further to `O(n * L)`.

---

## F. Step-by-Step Dry Run

Using **Example 1**: `s = "leetcode"` (`n = 8`), `wordDict = {"leet", "code"}`.

Initial state: `dp = [T, F, F, F, F, F, F, F, F]` (indices `0..8`).

| `i` | Prefix `s[0..i-1]` | Valid `j` checked (`dp[j] == true`) | `s.substr(j, i - j)` | In `st`? | `dp[i]` |
| --- | --- | --- | --- | --- | --- |
| 1 | `"l"` | `j = 0` | `"l"` | No | `F` |
| 2 | `"le"` | `j = 0` | `"le"` | No | `F` |
| 3 | `"lee"` | `j = 0` | `"lee"` | No | `F` |
| 4 | `"leet"` | `j = 0` | `"leet"` | **Yes** (break) | **T** |
| 5 | `"leetc"` | `j = 0`, `j = 4` | `"leetc"`, `"c"` | No, No | `F` |
| 6 | `"leetco"` | `j = 0`, `j = 4` | `"leetco"`, `"co"` | No, No | `F` |
| 7 | `"leetcod"` | `j = 0`, `j = 4` | `"leetcod"`, `"cod"` | No, No | `F` |
| 8 | `"leetcode"` | `j = 0`, `j = 4` | `"leetcode"`, `"code"` | No, **Yes** (break) | **T** |

Final array: `dp = [T, F, F, F, T, F, F, F, T]`.

**Final Output:** `dp[8] = true`.

---

## G. Visual Explanation

```mermaid
flowchart TD
    INIT["Build hash set st; dp[0] = true"] --> OUTER["For i = 1..n"]
    OUTER --> INNER["For j = 0..i-1"]
    INNER --> CHK{"dp[j] AND s.substr(j, i - j) in st?"}
    CHK -- Yes --> SET["dp[i] = true; break inner loop"]
    CHK -- No --> NEXTJ["Next j"]
    NEXTJ --> INNER_DONE{"More j?"}
    INNER_DONE -- Yes --> INNER
    INNER_DONE -- No --> OUTER_DONE{"More i?"}
    SET --> OUTER_DONE
    OUTER_DONE -- Yes --> OUTER
    OUTER_DONE -- No --> ANS["Return dp[n]"]
```

*Walkthrough:* As soon as we find *any* valid earlier breakpoint `j` whose suffix matches a dictionary word, we mark `dp[i] = true` and `break` immediately — we only need existence, not all ways.

---

## H. C++ Solution

```cpp
/*
 * Problem: 139. Word Break
 * Difficulty: Medium
 * Primary Topic: Dynamic Programming
 * Approach: 1D bottom-up DP checking dictionary substrings via unordered_set
 * Time Complexity: O(n^2 * L)
 * Space Complexity: O(n + D)
 * Link: https://leetcode.com/problems/word-break/
 */

class Solution {
public:
    bool wordBreak(string s, vector<string>& wordDict) {
        unordered_set<string> st(wordDict.begin(), wordDict.end());

        int n = s.size();
        vector<bool> dp(n + 1, false);
        dp[0] = true;

        for (int i = 1; i <= n; i++) {
            for (int j = 0; j < i; j++) {
                if (dp[j] && st.count(s.substr(j, i - j))) {
                    dp[i] = true;
                    break;
                }
            }
        }

        return dp[n];
    }
};
```

### Line-by-Line Explanation

- `unordered_set<string> st(wordDict.begin(), wordDict.end());` — Copies all dictionary words into a hash set for fast membership queries.
- `vector<bool> dp(n + 1, false); dp[0] = true;` — `dp[i]` represents whether `s[0..i-1]` is valid; empty prefix `0` is valid.
- `for (int i = 1; i <= n; i++)` — Evaluates every prefix length from `1` to `n`.
- `for (int j = 0; j < i; j++)` — Tests all earlier split points `j`.
- `if (dp[j] && st.count(s.substr(j, i - j)))` — Short-circuits on `dp[j]` so `s.substr(...)` is only allocated when `s[0..j-1]` is actually reachable!
- `dp[i] = true; break;` — Once one valid split works, no need to check more `j` values for this `i`.
- `return dp[n];` — Answers whether the entire string `s` can be segmented.

---

## I. Complexity Analysis

- **Time Complexity:** `O(n^3)` worst case (written as `O(n^2 * L)` in the file header, where `L` is the substring length passed to `substr`/hash; without bounding `i - j <= maxWordLen`, `L` can be up to `n`, though short-circuiting on `dp[j]` and breaking early make it fast in practice for `n <= 300`).
- **Space Complexity:** `O(n + D)` — `O(n)` for the `dp` vector and `O(D)` for the hash set `st` storing total characters across `wordDict`.

---

## J. Key Learnings

- **Main DSA Concept:** 1D Prefix-Partition Dynamic Programming with Hash Set Lookup.
- **Key Observation:** Check `dp[j]` *before* calling `s.substr(j, i - j)` so unreachable split points never pay string-copy or hashing costs.
- **Common Mistakes:**
  - Using a greedy approach (always picking the longest or shortest matching prefix) — fails on inputs like `s = "cars"`, `wordDict = ["car", "ca", "rs"]`.
  - Forgetting `dp[0] = true`.
  - Passing end index instead of length to `s.substr(start, length)`.
- **When to Reuse This Pattern:** String segmentation, decoding, coin-change-style reachability over string prefixes, and "can we break this into valid chunks?" problems.
- **Similar Problems:**
  - [Word Break II](https://leetcode.com/problems/word-break-ii/) (Hard)
  - [Extra Characters in a String](https://leetcode.com/problems/extra-characters-in-a-string/) (Medium)
