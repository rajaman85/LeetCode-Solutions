# 140. Word Break II

## A. Problem Overview

- **Problem Number:** 140
- **Title:** Word Break II
- **Difficulty:** Hard
- **Topics & Patterns:** Array, Hash Table, String, Dynamic Programming, Backtracking, Trie, Memoization
- **LeetCode URL:** https://leetcode.com/problems/word-break-ii/
- **Solution Code:** [0140-word-break-ii.cpp](./0140-word-break-ii.cpp)

---

## B. Understand the Problem

- **What is given?** A string `s` (`1 <= s.length <= 20`) and a list of unique words `wordDict`.
- **What do we need to find?** **All possible sentences** formed by inserting spaces into `s` so that every space-separated token is a valid word in `wordDict`.
- **Conditions / Rules:**
  - Dictionary words may be reused any number of times.
  - Sentences can be returned in **any order**.
  - `1 <= s.length <= 20`, `1 <= wordDict.length <= 1000`, `1 <= wordDict[i].length <= 10`.
  - Output length is guaranteed not to exceed `10^5`.
- **Expected output:** `vector<string>` containing every valid sentence (or `{}` if none exist).

---

## C. Examples

### Example 1

```
Input: s = "catsanddog", wordDict = ["cat","cats","and","sand","dog"]
Output: ["cats and dog","cat sand dog"]
```

### Example 2

```
Input: s = "pineapplepenapple", wordDict = ["apple","pen","applepen","pine","pineapple"]
Output: ["pine apple pen apple","pineapple pen apple","pine applepen apple"]
Explanation: Note that you are allowed to reuse a dictionary word.
```

### Example 3

```
Input: s = "catsandog", wordDict = ["cats","dog","sand","and","cat"]
Output: []
```

### Constraints

- `1 <= s.length <= 20`
- `1 <= wordDict.length <= 1000`
- `1 <= wordDict[i].length <= 10`
- `s` and `wordDict[i]` consist of only lowercase English letters.
- All the strings of `wordDict` are unique.
- Input is generated in a way that the length of the answer doesn't exceed `10^5`.

---

## D. Brute Force Approach

Run plain backtracking/DFS from `start = 0` building a `currentSentence`: try every prefix `s[start..i]` in `wordDict`, append it, recurse on `i + 1`, and record when `start == s.size()`.

- **Time Complexity:** `O(n * 2^n)` — worst case every split point works (e.g., `"aaaa..."` with `["a", "aa", ...]`), AND on unbreakable strings with many valid prefixes (like `"aaaa...b"`), plain DFS wastes exponential time re-exploring dead-end suffixes.
- **Space Complexity:** `O(n * 2^n)` to hold output sentences (plus `O(n)` stack).
- **Why optimization is needed:** Memoizing the list of valid suffix sentences for each `start` index prevents recomputing both valid *and* dead-end suffixes!

---

## E. Optimized Approach

- **Core Observation:** The set of valid sentences that can be formed from suffix `s[start..n-1]` depends **only** on `start` — never on how we broke `s[0..start-1]`!
- **Top-Down Memoized DFS:**
  - Define `solve(s, start)` to return **all valid sentences** for suffix `s[start..n-1]`.
  - Base case: when `start == s.size()`, return `{""}` (one empty suffix — signals a complete match so the caller knows not to add a trailing space!).
  - Cache check: if `dp.count(start)`, immediately return `dp[start]`.
  - Loop `i` from `start` to `n - 1`, growing `word += s[i]` incrementally (no repeated `substr` allocations!).
  - Whenever `dict.count(word)`, recurse on `solve(s, i + 1)` and prepend `word` (plus `" "` if `suffix` is non-empty) to every returned suffix.
  - Store `dp[start] = ans` and return it.
- **Beginner Intuition:** Instead of passing your partial sentence *down* and hitting the same ending over and over, ask each starting index to hand you back a list of every valid ending starting there — and stick those lists in a cache (`dp[start]`).
- **Code Caveats / Minor Improvement Notes:**
  1. `dict` and `dp` are **class member variables** and are never cleared inside `wordBreak()`. That works on LeetCode (a fresh `Solution` object is constructed per test case), but calling `wordBreak()` twice on the same instance would leak stale state.
  2. `for (string suffix : suffixes)` and `for (string word : wordDict)` copy strings by value; using `const string&` would avoid unnecessary copies.
  3. Notice `if (start == s.size()) return {""};` differs subtly from returning `{}` — `{""}` means "1 valid empty ending," whereas `{}` means "0 valid ways (dead end)."

---

## F. Step-by-Step Dry Run

Using **Example 1**: `s = "catsanddog"` (`n = 10`), `wordDict = {"cat", "cats", "and", "sand", "dog"}`.

| Call | `start` | Cache? | Matching `word` (`s[start..i]`) | Recursive Call | Result Built & Cached |
| --- | --- | --- | --- | --- | --- |
| 1 | `0` | miss | `"cat"` (`i=2`) | `solve(3)` | pending |
| 2 | `3` | miss | `"sand"` (`i=6`) | `solve(7)` | pending |
| 3 | `7` | miss | `"dog"` (`i=9`) | `solve(10)` | pending |
| 4 | `10` | base | — | — | returns `{""}` |
| 3 resumes | `7` | — | `"dog"` + `""` | — | `dp[7] = {"dog"}` |
| 2 resumes | `3` | — | `"sand"` + `" "` + `"dog"` | — | `dp[3] = {"sand dog"}` |
| 1 cont. | `0` | — | `"cat"` + `" "` + `"sand dog"` | — | `ans = {"cat sand dog"}` |
| 1 cont. | `0` | — | `"cats"` (`i=3`) | `solve(4)` | pending |
| 5 | `4` | miss | `"and"` (`i=6`) | `solve(7)` | pending |
| 6 | `7` | **HIT!** | — | — | returns `dp[7] = {"dog"}` |
| 5 resumes | `4` | — | `"and"` + `" "` + `"dog"` | — | `dp[4] = {"and dog"}` |
| 1 resumes | `0` | — | `"cats"` + `" "` + `"and dog"` | — | `dp[0] = {"cat sand dog", "cats and dog"}` |

**Final Output:** `["cat sand dog", "cats and dog"]` *(same set of sentences as Example 1; order does not matter).*

---

## G. Visual Explanation

```mermaid
flowchart TD
    S0["solve(0): catsanddog"] -->|"cat"| S3["solve(3): sanddog"]
    S0 -->|"cats"| S4["solve(4): anddog"]
    S3 -->|"sand"| S7["solve(7): dog"]
    S4 -->|"and (cache hit)"| S7
    S7 -->|"dog"| S10["solve(10): base -> empty string"]
    S7 -.->|"dp[7] = dog"| S3
    S7 -.->|"dp[7] = dog"| S4
```

*Walkthrough:* Both `"cat sand"` and `"cats and"` arrive at index `7` (`"dog"`). Memoization ensures `solve(7)` computes its suffix list once and serves it immediately from `dp[7]` on the second visit.

---

## H. C++ Solution

```cpp
/*
 * Problem: 140. Word Break II
 * Difficulty: Hard
 * Primary Topic: Dynamic Programming
 * Approach: Top-down DFS with memoization over starting indices
 * Time Complexity: O(n * 2^n)
 * Space Complexity: O(n * 2^n)
 * Link: https://leetcode.com/problems/word-break-ii/
 */

class Solution {
public:
    unordered_set<string> dict;
    unordered_map<int, vector<string>> dp;

    vector<string> solve(string& s, int start) {
        if (start == s.size())
            return {""};

        if (dp.count(start))
            return dp[start];

        vector<string> ans;
        string word;

        for (int i = start; i < s.size(); i++) {
            word += s[i];

            if (dict.count(word)) {
                vector<string> suffixes = solve(s, i + 1);

                for (string suffix : suffixes) {
                    if (suffix.empty())
                        ans.push_back(word);
                    else
                        ans.push_back(word + " " + suffix);
                }
            }
        }

        return dp[start] = ans;
    }

    vector<string> wordBreak(string s, vector<string>& wordDict) {
        for (string word : wordDict)
            dict.insert(word);

        return solve(s, 0);
    }
};
```

### Line-by-Line Explanation

- `unordered_set<string> dict; unordered_map<int, vector<string>> dp;` — Stores dictionary words for fast lookup and caches valid suffix sentences per starting index.
- `if (start == s.size()) return {""};` — Base case returning a single empty string so the last matched word isn't followed by a trailing space.
- `if (dp.count(start)) return dp[start];` — Reuses cached results (including empty `{}` vectors for dead-end indices!).
- `word += s[i];` — Incrementally builds the candidate prefix `s[start..i]` in `O(1)` amortized time per step instead of calling `substr`.
- `if (dict.count(word))` — Only recurses when the current prefix is a valid dictionary word.
- `if (suffix.empty()) ans.push_back(word); else ans.push_back(word + " " + suffix);` — Joins the matched word with every valid sentence returned from the remainder of `s`.
- `return dp[start] = ans;` — Saves the result list into the memo map and returns it.

---

## I. Complexity Analysis

- **Time Complexity:** `O(n * 2^n)` in the worst case — there can be up to `2^(n - 1)` valid segmentations, each up to length `O(n)` to construct and combine (plus `O(D)` to populate `dict`). Memoization guarantees each starting index `0..n` is explored once, eliminating wasted work on dead-end suffixes.
- **Space Complexity:** `O(n * 2^n)` — Caching every suffix's sentence list across `0..n` can store exponentially many sentences in the worst case (bounded by LeetCode's constraint that output length `<= 10^5`).

---

## J. Key Learnings

- **Main DSA Concept:** Top-Down DP with Memoization returning constructed solutions (DFS + Memo).
- **Key Observation:** Returning `{""}` (size 1, empty string) for success at the end vs `{}` (size 0) for failure cleanly distinguishes "matched the end" from "no valid split."
- **Common Mistakes:**
  - Returning `{}` at `start == s.size()`, which makes the inner `for (suffix : suffixes)` loop execute 0 times and always returns empty!
  - Adding a trailing space after the last word.
  - Using class-level memo maps without clearing them if the `Solution` object is reused across multiple calls.
- **When to Reuse This Pattern:** Anytime a problem upgrades a boolean DP question ("is it possible?") to "return **all** valid combinations/sentences" with small `n`.
- **Similar Problems:**
  - [Word Break](https://leetcode.com/problems/word-break/) (Medium)
  - [Concatenated Words](https://leetcode.com/problems/concatenated-words/) (Hard)
