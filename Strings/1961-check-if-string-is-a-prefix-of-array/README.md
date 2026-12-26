# 1961. Check If String Is a Prefix of Array

## A. Problem Overview

- **Problem Number:** 1961
- **Title:** Check If String Is a Prefix of Array
- **Difficulty:** Easy
- **Topics & Patterns:** Array, Two Pointers, String
- **LeetCode Link:** [Check If String Is a Prefix of Array](https://leetcode.com/problems/check-if-string-is-a-prefix-of-array/)
- **C++ Solution:** [1961-check-if-string-is-a-prefix-of-array.cpp](./1961-check-if-string-is-a-prefix-of-array.cpp)

## B. Understand the Problem

- **What is given?**
  - A target string `s` (`1 <= s.length <= 1000`).
  - An array of non-empty strings `words` (`1 <= words.length <= 100`, `1 <= words[i].length <= 20`).
- **What do we need to find?** Whether `s` equals the concatenation of the **first `k` entire strings** of `words` for some `1 <= k <= words.length`.
- **Important conditions:**
  - You cannot start in the middle of `words` (must start at `words[0]`).
  - You cannot take *part* of a word — every included word must be used completely!
- **Expected output:** Return `true` if `s` is a prefix string of `words`, otherwise `false`.

## C. Examples

### Example 1

```text
Input: s = "iloveleetcode", words = ["i","love","leetcode","apples"]
Output: true
Explanation:
s can be made by concatenating "i", "love", and "leetcode" together.
```

### Example 2

```text
Input: s = "iloveleetcode", words = ["apples","i","love","leetcode"]
Output: false
Explanation:
It is impossible to make s using a prefix of arr.
```

### Constraints

- `1 <= words.length <= 100`
- `1 <= words[i].length <= 20`
- `1 <= s.length <= 1000`
- `words[i]` and `s` consist of only lowercase English letters.

## D. Brute Force Approach

Build every possible prefix string `words[0] + ... + words[k - 1]` up to the end of `words` without stopping early once the length exceeds `s.size()`. That still works for small constraints, but wastes time and memory concatenating strings long after a match has become impossible.

## E. Optimized Approach

- **Main observation:** Because every word in `words` is non-empty, the length of the running concatenation `temp` **strictly increases** with every word added.
  - The instant `temp == s`, we can return `true` immediately.
  - The instant `temp.size() > s.size()`, no future word can ever make `temp` shorter again, so we can return `false` immediately!
- **Why `temp == s` is fast inside the loop:** In C++, `std::string::operator==` compares `temp.size()` and `s.size()` **first** in `O(1)` time. So it only compares characters **at most once** — on the single iteration where `temp.size() == s.size()`!
- **Data structures used:** One accumulating string `temp`.
- **Further optimization note:** A two-pointer approach (matching `words[w][c]` directly against `s[pos]`) avoids allocating `temp` entirely, giving `O(1)` auxiliary space. Also, using `for (const string& word : words)` avoids copying each word string in the loop.

## F. Step-by-Step Dry Run

Trace on **Example 1:** `s = "iloveleetcode"` (length `13`), `words = ["i", "love", "leetcode", "apples"]`.

| Iteration | `word` | `temp` After `temp += word` | `temp.size()` | `temp == s`? | `temp.size() > 13`? |
| --- | --- | --- | --- | --- | --- |
| 1 | `"i"` | `"i"` | 1 | No (size mismatch) | No |
| 2 | `"love"` | `"ilove"` | 5 | No (size mismatch) | No |
| 3 | `"leetcode"` | `"iloveleetcode"` | 13 | **Yes!** | — |

Immediately returns **`true`** without ever reading `"apples"`.

Trace on **Example 2:** `s = "iloveleetcode"` (length `13`), `words = ["apples", "i", "love", "leetcode"]`:
1. `"apples"` -> `temp = "apples"` (len 6)
2. `"i"` -> `temp = "applesi"` (len 7)
3. `"love"` -> `temp = "applesilove"` (len 11)
4. `"leetcode"` -> `temp = "applesiloveleetcode"` (len 19 > 13) -> immediately returns **`false`**.

## G. Visual Explanation

```mermaid
flowchart TD
    A["temp = ''"] --> B["For each word in words"]
    B --> C["temp += word"]
    C --> D{"temp == s?"}
    D -- "Yes" --> E["Return true"]
    D -- "No" --> F{"temp.size() > s.size()?"}
    F -- "Yes" --> G["Return false"]
    F -- "No" --> H{"More words remaining?"}
    H -- "Yes" --> B
    H -- "No" --> I["Return false"]
```

The loop checks exact equality before checking overflow, stopping the very moment `temp` matches or outgrows `s`.

## H. C++ Solution

```cpp
/*
 * Problem: 1961. Check If String Is a Prefix of Array
 * Difficulty: Easy
 * Primary Topic: Strings
 * Approach: Concatenate words sequentially checking equality with s
 * Time Complexity: O(n)
 * Space Complexity: O(n)
 * Link: https://leetcode.com/problems/check-if-string-is-a-prefix-of-array/
 */

class Solution {
public:
    bool isPrefixString(string s, vector<string>& words) {
        string temp = "";

        for (string word : words) {
            temp += word;

            if (temp == s) {
                return true;
            }

            if (temp.size() > s.size()) {
                return false;
            }
        }

        return false;
    }
};
```

### Code Walkthrough

- **`temp += word;`:** Appends the entire next word (enforcing the whole-word boundary rule).
- **`if (temp == s) return true;`:** Returns `true` as soon as a complete prefix matches `s`; `operator==` short-circuits in `O(1)` whenever sizes differ.
- **`if (temp.size() > s.size()) return false;`:** Stops early once `temp` passes the target length.
- **Final `return false;`:** Handles the case where concatenating *all* words in `words` is still shorter than `s`.

## I. Complexity Analysis

- **Time Complexity:** `O(n)` where `n` is the total number of characters processed (bounded by `|s| + max(words[i].length)`).
  - Each character appended to `temp` is added once (amortized `O(1)`), and `temp == s` only performs character-by-character comparison when `temp.size() == s.size()`.
- **Space Complexity:** `O(n)`
  - `temp` stores up to `|s| + max(words[i].length)` characters before returning. (A two-pointer character-by-character version can reduce this to `O(1)`.)

## J. Key Learnings

- **Main DSA concept:** Prefix accumulation with early termination.
- **Key observation:** Whole-word prefix matching only succeeds at word boundaries where the cumulative length equals `s.size()`.
- **Common mistakes:**
  - Checking `s.find(temp) == 0` and returning `true` too early when `temp` only covers part of `s`, or allowing a partial word match (e.g., `s = "a"`, `words = ["aa"]` must return **`false`**!).
  - Forgetting `return false;` after the loop when all words combined are shorter than `s`.
- **When to reuse this pattern:** Incremental prefix matching, verifying exact token-boundary concatenations.
- **Similar problems:**
  - [Count Prefixes of a Given String](https://leetcode.com/problems/count-prefixes-of-a-given-string/) (Easy)
