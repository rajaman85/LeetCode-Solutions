# 472. Concatenated Words

## A. Problem Overview

| Field | Details |
| :--- | :--- |
| **Problem Number** | 472 |
| **Title** | Concatenated Words |
| **Difficulty** | Hard |
| **Topics & Patterns** | Array, String, Dynamic Programming (Word Break DP), Sorting, Hash Set (or Trie + DFS) |
| **LeetCode URL** | [https://leetcode.com/problems/concatenated-words/](https://leetcode.com/problems/concatenated-words/) |
| **C++ Solution** | [0472-concatenated-words.cpp](./0472-concatenated-words.cpp) |

## B. Understand the Problem

- **What is given?** An array `words` of unique lowercase English strings.
- **What do we need to find?** All strings in `words` that can be formed by concatenating **at least two shorter words** from the same list (words may be reused).
- **Constraints & rules:**
  - `1 <= words.length <= 10^4`
  - `1 <= words[i].length <= 30`
  - `words[i]` consists of only lowercase English letters.
  - All strings in `words` are unique.
  - `1 <= sum(words[i].length) <= 10^5`
- **Expected output:** A vector containing every concatenated word (in any order).

## C. Examples

### Example 1

```text
Input: words = ["cat","cats","catsdogcats","dog","dogcatsdog","hippopotamuses","rat","ratcatdogcat"]
Output: ["catsdogcats","dogcatsdog","ratcatdogcat"]
Explanation: "catsdogcats" can be concatenated by "cats", "dog" and "cats";
"dogcatsdog" can be concatenated by "dog", "cats" and "dog";
"ratcatdogcat" can be concatenated by "rat", "cat", "dog" and "cat".
```

### Example 2

```text
Input: words = ["cat","dog","catdog"]
Output: ["catdog"]
```

**Why `"cats"` is not in Example 1's output:** `"cat"` is in `words`, leaving `"s"`, which is not in `words`. And a word cannot match itself as a single word (`at least two shorter words`).

## D. Brute Force Approach

Put all words in a hash set. For each word `w`, try every possible split recursively (checking whether `w[0..k]` is in the set and `w[k+1..end]` is either in the set or recursively breakable), skipping the full word itself.

- **Time Complexity:** `O(N * 2^L)` — without memoization, overlapping splits explode exponentially when a word can be segmented in multiple ways (like `"aaaa...a"` with `"a"`, `"aa"`, `"aaa"`).
- **Space Complexity:** `O(N * L)` for the dictionary set plus `O(L)` recursion depth.
- **Why optimize?** Repeated prefix checks waste massive work. Memoization or bottom-up DP cuts the exponential factor down to polynomial in `L`.

## E. Optimized Approach

### Main Observation (Sort by Length + Word Break DP)

Sort `words` in **ascending order of length** and build an `unordered_set<string> dict` incrementally as you process each word:

1. Because every word already inside `dict` has length `<= word.size()` and all input words are unique, **`word` itself is not in `dict` yet** when we test it!
2. Therefore, checking if `word` can be formed from `dict` using standard **1D Word Break DP** automatically guarantees it uses **at least two strictly shorter words**!
3. After testing `word`, add it to `ans` if `dp[n]` is `true`, and then insert `word` into `dict` for longer words to reuse.

### DP Definition

For a word of length `n`, define `dp[i]` = *"can prefix `word[0..i-1]` be segmented using words currently in `dict`?"*

- Base case: `dp[0] = true`.
- Transition: For `i = 1..n`, check all split points `j = 0..i-1`:
  - If `dp[j]` is `true` **and** `word.substr(j, i - j)` is in `dict`, set `dp[i] = true` and `break`.

### Beginner Intuition

Process words from shortest to longest like building LEGO bricks. Short words can't be made from longer ones, so check whether each new word can be assembled purely out of the smaller bricks already sitting on your table. Then put the new word onto the table too!

*(Alternative: A Trie combined with DFS + memoization avoids creating temporary `substr` copies and hashing substrings on every check — often faster in practice when strings share prefixes.)*

## F. Step-by-Step Dry Run

Trace on **Example 1** after sorting by length:

`["cat", "dog", "rat", "cats", "dogcatsdog", "catsdogcats", "ratcatdogcat", "hippopotamuses"]`

| Word | Length | `dict` (before checking) | `true` indices in `dp` | `dp[n]` | Added to `ans`? |
| :--- | :--- | :--- | :--- | :--- | :--- |
| `"cat"` | `3` | `{}` | `{0}` | `false` | No |
| `"dog"` | `3` | `{"cat"}` | `{0}` | `false` | No |
| `"rat"` | `3` | `{"cat", "dog"}` | `{0}` | `false` | No |
| `"cats"` | `4` | `{"cat", "dog", "rat"}` | `{0, 3}` (`"cat"`) | `false` | No |
| `"dogcatsdog"` | `10` | `{"cat", "dog", "rat", "cats"}` | `{0, 3, 7, 10}` (`dog` + `cats` + `dog`) | **`true`** | **Yes** |
| `"catsdogcats"` | `11` | `{..., "dogcatsdog"}` | `{0, 3, 4, 7, 10, 11}` (`cats` + `dog` + `cats`) | **`true`** | **Yes** |
| `"ratcatdogcat"` | `12` | `{..., "catsdogcats"}` | `{0, 3, 6, 9, 12}` (`rat` + `cat` + `dog` + `cat`) | **`true`** | **Yes** |
| `"hippopotamuses"` | `14` | `{..., "ratcatdogcat"}` | `{0}` | `false` | No |

Returned output: `["dogcatsdog", "catsdogcats", "ratcatdogcat"]` (order does not matter on LeetCode).

## G. Visual Explanation

```mermaid
flowchart TD
    Sort["Sort words by length ascending"] --> Init["dict = {}, ans = []"]
    Init --> Loop["For each word (length n)"]
    Loop --> DP["Word Break DP: dp[0] = true"]
    DP --> Check["For i = 1..n, j = 0..i-1: if dp[j] and substr(j, i-j) in dict -> dp[i] = true"]
    Check --> IsCat{"dp[n] == true?"}
    IsCat -->|"Yes"| Push["ans.push_back(word)"]
    IsCat -->|"No"| Skip["Do not add to ans"]
    Push --> Ins["dict.insert(word)"]
    Skip --> Ins
    Ins --> Done["Return ans"]
```

Sorting guarantees that when testing any `word`, `dict` contains only previously processed shorter (or equal-length distinct) words — so a match never uses `word` itself.

## H. C++ Solution

```cpp
/*
 * Problem: 472. Concatenated Words
 * Difficulty: Hard
 * Primary Topic: Dynamic Programming
 * Approach: Sort words by length and run 1D Word Break DP against shorter words
 * Time Complexity: O(N * L^3)
 * Space Complexity: O(N * L)
 * Link: https://leetcode.com/problems/concatenated-words/
 */

class Solution {
public:
    vector<string> findAllConcatenatedWordsInADict(vector<string>& words) {
        unordered_set<string> dict;
        vector<string> ans;

        sort(words.begin(), words.end(), [](string& a, string& b) {
            return a.size() < b.size();
        });

        for (string word : words) {
            if (word.empty()) continue;

            int n = word.size();
            vector<bool> dp(n + 1, false);
            dp[0] = true;

            for (int i = 1; i <= n; i++) {
                for (int j = 0; j < i; j++) {
                    if (dp[j] && dict.count(word.substr(j, i - j))) {
                        dp[i] = true;
                        break;
                    }
                }
            }

            if (dp[n]) {
                ans.push_back(word);
            }

            dict.insert(word);
        }

        return ans;
    }
};
```

### Code Breakdown

- `sort(..., [](string& a, string& b) { return a.size() < b.size(); });` orders words shortest-first. *(Minor caveat: `for (string word : words)` copies each string by value; using `const string& word` avoids unnecessary copies.)*
- `if (word.empty()) continue;` guards against empty strings (even though constraints guarantee length `>= 1`).
- `dp[0] = true;` seeds the Word Break DP; `break;` exits the inner `j` loop as soon as prefix `0..i` is proven valid.
- `dict.insert(word);` runs **after** checking `word`, preventing a word from matching itself.
- Equal-length distinct words already in `dict` also cannot form `word`, because any single match of length `n` would have to equal `word` (impossible since words are unique).

## I. Complexity Analysis

- **Time Complexity:** `O(N log N + N * L^3)` — sorting `N` words by length takes `O(N log N)` comparisons (since the comparator checks only `size()`). For each word of length `L <= 30`, the double loop has `O(L^2)` pairs, and `word.substr(j, i - j)` + hash lookup takes `O(L)`. Since `L <= 30`, `N * L^3` is small in practice (and further bounded by `L^2 * sum(words[i].length)`).
- **Space Complexity:** `O(N * L)` — storing all words inside `unordered_set<string> dict` (plus `ans` and the temporary `O(L)` `dp` array).

## J. Key Learnings

- **Main DSA Concept:** Word Break DP applied incrementally after sorting by length.
- **Key Observation:** Inserting a word into `dict` *after* testing it enforces the "at least two shorter words" requirement automatically with zero extra bookkeeping.
- **Common Mistakes:**
  - Putting all words into `dict` beforehand and forgetting to skip `j == 0 && i == n` (every word matches itself!).
  - Skipping sorting (then a longer word might be tested before its shorter building blocks are inserted).
  - Forgetting `break;` once `dp[i]` turns `true` (wastes inner loop iterations).
- **When to Reuse This Pattern:** Any problem asking whether strings can be built by concatenating other strings from a dictionary (e.g., Word Break, Word Break II).
- **Similar Problems:**
  - [Word Break II](https://leetcode.com/problems/word-break-ii/) (Hard)
