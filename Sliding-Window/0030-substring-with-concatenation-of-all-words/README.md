# 30. Substring with Concatenation of All Words

## A. Problem Overview

- **Problem #:** 30
- **Title:** Substring with Concatenation of All Words
- **Difficulty:** Hard
- **Topics & Patterns:** Hash Table, String, Sliding Window
- **LeetCode URL:** https://leetcode.com/problems/substring-with-concatenation-of-all-words/
- **C++ Solution:** [0030-substring-with-concatenation-of-all-words.cpp](./0030-substring-with-concatenation-of-all-words.cpp)

## B. Understand the Problem

- **What is given?** A string `s` and an array `words` where **every word has the exact same length** `wordLen`.
- **What do we need to find?** All starting indices in `s` where a substring equals a **concatenation of every word in `words`** (in any permutation, matching exact duplicate frequencies).
- **Conditions:**
  - Substrings may overlap.
  - Answer can be returned in any order.
  - All words in `words` have identical length `wordLen`.
- **Expected output:** A `vector<int>` of valid starting indices.

**Constraints:**

- `1 <= s.length <= 10^(4)`
- `1 <= words.length <= 5000`
- `1 <= words[i].length <= 30`
- `s` and `words[i]` consist of lowercase English letters.

## C. Examples

### Example 1

- **Input:** `s = "barfoothefoobarman", words = ["foo","bar"]`
- **Output:** `[0,9]`
- **Explanation:** The substring starting at `0` is `"barfoo"` (`["bar","foo"]`). The substring starting at `9` is `"foobar"` (`["foo","bar"]`).

### Example 2

- **Input:** `s = "wordgoodgoodgoodbestword", words = ["word","good","best","word"]`
- **Output:** `[]`
- **Explanation:** There is no concatenated substring.

### Example 3

- **Input:** `s = "barfoofoobarthefoobarman", words = ["bar","foo","the"]`
- **Output:** `[6,9,12]`
- **Explanation:**
  - Index `6`: `"foobarthe"` (`["foo","bar","the"]`)
  - Index `9`: `"barthefoo"` (`["bar","the","foo"]`)
  - Index `12`: `"thefoobar"` (`["the","foo","bar"]`)

## D. Brute Force Approach

Try every possible starting index `i` from `0` to `n - totalWords * wordLen`:

1. Split the window `s[i .. i + totalWords * wordLen - 1]` into `totalWords` chunks of length `wordLen`.
2. Count chunk frequencies in a fresh map and check if it equals `need`.

- **Time Complexity:** `O(n * totalWords * wordLen)`.
- **Space Complexity:** `O(k * wordLen)` where `k` is unique words in `words`.
- **Why optimization is needed:** For `n = 10^4`, `totalWords = 5000`, `wordLen = 30`, rebuilding the map at every single index causes redundant work and TLE.

## E. Optimized Approach

**Main Observation (Word-Length Aligned Sliding Windows):**

Because every word has length `wordLen`, any valid starting index must fall into one of **`wordLen` alignment classes** (`i = 0, 1, ..., wordLen - 1`). Within a fixed offset `i`, we can step **one full word at a time** (`right += wordLen`) and apply a standard sliding window over words!

For each offset `i` in `0 .. wordLen - 1`, maintain:
- `left = i`: start index of current window
- `have`: frequency map of valid words inside the current window
- `count = 0`: total number of words currently inside the window

At each chunk `word = s.substr(right, wordLen)`:
1. **Invalid word (`!need.count(word)`):** No valid window can include it! Reset immediately: `have.clear()`, `count = 0`, `left = right + wordLen`.
2. **Valid word:** Increment `have[word]` and `count`.
3. **Too many copies (`have[word] > need[word]`):** Shrink from `left` word-by-word (`have[removed]--`, `count--`, `left += wordLen`) until `have[word] == need[word]`.
4. **Exact match (`count == totalWords`):** Record `left` in `ans`! Then immediately slide `left` forward by one word (`have[removed]--`, `count--`, `left += wordLen`) so the window is ready for overlapping matches like `[6, 9, 12]` in Example 3.

**Data Structures Used:** Two hash maps (`need` and `have`) mapping `string -> int`.

## F. Step-by-Step Dry Run

Trace on **Example 1**: `s = "barfoothefoobarman"` (`n = 18`), `words = ["foo", "bar"]` (`wordLen = 3`, `totalWords = 2`, `need = {"foo": 1, "bar": 1}`).

**Offset `i = 0`:**

| `right` | `word` | Action | `left` | `count` | `have` | `ans` |
| :---: | :---: | :--- | :---: | :---: | :--- | :--- |
| 0 | `"bar"` | Add valid word | 0 | 1 | `{"bar":1}` | `[]` |
| 3 | `"foo"` | Add valid word; `count == 2` -> push `0`, pop `"bar"` | 3 | 1 | `{"bar":0,"foo":1}` | `[0]` |
| 6 | `"the"` | Not in `need` -> reset window | 9 | 0 | `{}` | `[0]` |
| 9 | `"foo"` | Add valid word | 9 | 1 | `{"foo":1}` | `[0]` |
| 12 | `"bar"` | Add valid word; `count == 2` -> push `9`, pop `"foo"` | 12 | 1 | `{"foo":0,"bar":1}` | `[0, 9]` |
| 15 | `"man"` | Not in `need` -> reset window | 18 | 0 | `{}` | `[0, 9]` |

**Offset `i = 1`:** Chunks `"arf"`, `"oot"`, `"hef"`, `"oob"`, `"arm"` — none are in `need`.  
**Offset `i = 2`:** Chunks `"rfo"`, `"oth"`, `"efo"`, `"oba"`, `"rma"` — none are in `need`.

Final returned value: **`[0, 9]`**.

## G. Visual Explanation

```mermaid
flowchart TD
    A["Build need frequency map from words"] --> B["Loop offset i = 0 to wordLen - 1"]
    B --> C["left = i, count = 0, have = {}"]
    C --> D["Step right += wordLen while right + wordLen <= n"]
    D --> E["word = s.substr(right, wordLen)"]
    E --> F{"word in need?"}
    F -- "No" --> G["have.clear(), count = 0, left = right + wordLen"]
    F -- "Yes" --> H["have[word]++, count++"]
    H --> I{"have[word] > need[word]?"}
    I -- "Yes" --> J["Remove s.substr(left, wordLen), left += wordLen"]
    J --> I
    I -- "No" --> K{"count == totalWords?"}
    K -- "Yes" --> L["Push left to ans; pop leftmost word, left += wordLen"]
    K -- "No" --> D
    G --> D
    L --> D
```

Partitioning into `wordLen` independent sliding windows ensures we never re-scan words unnecessarily while checking every possible character alignment in `s`.

## H. C++ Solution

```cpp
/*
 * Problem: 30. Substring with Concatenation of All Words
 * Difficulty: Hard
 * Primary Topic: Sliding Window
 * Approach: Word-length aligned sliding window with frequency hash maps
 * Time Complexity: O(n * w)
 * Space Complexity: O(k * w)
 * Link: https://leetcode.com/problems/substring-with-concatenation-of-all-words/
 */

class Solution {
public:
    vector<int> findSubstring(string s, vector<string>& words) {
        vector<int> ans;

        if (words.empty()) return ans;

        unordered_map<string, int> need;
        for (string &word : words)
            need[word]++;

        int n = s.size();
        int wordLen = words[0].size();
        int totalWords = words.size();

        for (int i = 0; i < wordLen; i++) {
            int left = i, count = 0;
            unordered_map<string, int> have;

            for (int right = i; right + wordLen <= n; right += wordLen) {
                string word = s.substr(right, wordLen);

                if (!need.count(word)) {
                    have.clear();
                    count = 0;
                    left = right + wordLen;
                    continue;
                }

                have[word]++;
                count++;

                while (have[word] > need[word]) {
                    string removed = s.substr(left, wordLen);
                    have[removed]--;
                    count--;
                    left += wordLen;
                }

                if (count == totalWords) {
                    ans.push_back(left);

                    string removed = s.substr(left, wordLen);
                    have[removed]--;
                    count--;
                    left += wordLen;
                }
            }
        }

        return ans;
    }
};
```

**Key Lines Explained:**

- `if (words.empty()) return ans;` — defensive guard before indexing `words[0]`.
- `for (int i = 0; i < wordLen; i++)` — runs one independent word-aligned sliding window per starting residue modulo `wordLen`.
- `right + wordLen <= n` — safely stops before reading a truncated chunk at the end of `s`.
- `if (!need.count(word))` — immediately discards the entire window because no valid concatenation can contain an unknown word.
- `while (have[word] > need[word])` — shrinks excess occurrences from `left` while preserving valid overlapping words inside the window.
- After pushing `left`, popping the leftmost word keeps the loop invariant `count < totalWords` intact for the next chunk.

## I. Complexity Analysis

- **Time Complexity:** `O(n * w)` where `n = s.size()` and `w = wordLen` (plus `O(totalWords * w)` to build `need`).
  - There are `w` offset passes. Each pass processes `O(n / w)` chunks, and each chunk is added once and removed at most once. Taking `substr` and hashing each chunk takes `O(w)`. Total: `w * (n / w) * w = O(n * w)`.
- **Space Complexity:** `O(k * w)` where `k` is the number of distinct words in `words` (for `need` and `have`, each storing up to `k` strings of length `w`).

## J. Key Learnings

- **Main DSA Concept:** Strided / aligned sliding window over fixed-length tokens.
- **Key Observation:** Running `wordLen` separate sliding windows starting at `0, 1, ..., wordLen - 1` avoids redundant substring work while covering every index.
- **Common Mistakes:**
  - Clearing `have` on an over-counted *valid* word instead of shrinking from `left` (misses valid windows like `[6, 9, 12]` or overlapping matches).
  - Forgetting to try all `wordLen` starting offsets (only starting at `0` misses matches starting at indices `1, 2, ...`).
  - Failing to remove the leftmost word after recording a match.
- **When to Reuse This Pattern:** Anytime a sliding window operates on **multi-character tokens of uniform length** instead of single characters.
- **Similar Problems:**
  - [Minimum Window Substring](https://leetcode.com/problems/minimum-window-substring/) (Hard)
  - *Find All Anagrams in a String* (Medium)
