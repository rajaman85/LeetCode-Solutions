# 242. Valid Anagram

## A. Problem Overview

- **Problem Number:** 242
- **Title:** Valid Anagram
- **Difficulty:** Easy
- **Topics & Patterns:** Hash Table, String, Frequency Counting, Sorting
- **LeetCode Link:** [Valid Anagram](https://leetcode.com/problems/valid-anagram/)
- **C++ Solution:** [0242-valid-anagram.cpp](./0242-valid-anagram.cpp)

## B. Understand the Problem

- **What is given?** Two lowercase English strings `s` and `t`, each of length between `1` and `5 * 10^4`.
- **What do we need to find?** Whether `t` is an **anagram** of `s` — meaning `t` uses the exact same characters as `s` with the exact same frequencies, just possibly rearranged.
- **Expected output:** Return `true` if `t` is an anagram of `s`, otherwise `false`.

## C. Examples

### Example 1

```text
Input: s = "anagram", t = "nagaram"
Output: true
```

Both strings contain three `'a'`s, one `'g'`, one `'m'`, one `'n'`, and one `'r'`.

### Example 2

```text
Input: s = "rat", t = "car"
Output: false
```

`s` has `'t'` while `t` has `'c'`, so their letter counts differ.

### Constraints

- `1 <= s.length, t.length <= 5 * 10^4`
- `s` and `t` consist of lowercase English letters.

**Follow up:** What if the inputs contain Unicode characters? How would you adapt your solution to such a case?

## D. Brute Force Approach

Sort both `s` and `t` alphabetically and check whether `s == t`.

- **Time Complexity:** `O(n log n)` where `n = max(|s|, |t|)`.
- **Space Complexity:** `O(1)` to `O(log n)` depending on sort stack (or `O(n)` if copying inputs).
- **Why optimization is needed:** Since the alphabet is fixed to just 26 lowercase letters, we can avoid sorting completely and solve it in linear `O(n)` time!

## E. Optimized Approach

- **Main observation:** Two strings are anagrams **if and only if** every character from `'a'` to `'z'` appears the exact same number of times in both strings.
- **Data structures used:** Two fixed-size integer arrays `freq1[26]` and `freq2[26]`, initialized to zero.
- **Why it works:** Mapping `'a'..'z'` to indices `0..25` via `ch - 'a'` gives instant `O(1)` counting with zero hashing overhead. Comparing all 26 buckets confirms exact frequency equality.
- **Minor optimization notes:**
  - Adding an early `if (s.size() != t.size()) return false;` skips scanning entirely when lengths differ.
  - You can also use a single `freq[26]` array (increment for `s`, decrement for `t`, verify all zeros).
- **Unicode follow-up:** A 26-slot array only covers `'a'`–`'z'`. For arbitrary Unicode code points, decode characters into code points (e.g., `char32_t`) and count frequencies with an `unordered_map<char32_t, int>` — still `O(n)` average time, with `O(k)` space where `k` is the number of distinct characters.

## F. Step-by-Step Dry Run

Trace on **Example 1:** `s = "anagram"`, `t = "nagaram"`.

Count letters in `freq1` (from `s`) and `freq2` (from `t`):

| Letter | Index `ch - 'a'` | `freq1` (`"anagram"`) | `freq2` (`"nagaram"`) | Match? |
| --- | --- | --- | --- | --- |
| `'a'` | 0 | 3 | 3 | Yes |
| `'g'` | 6 | 1 | 1 | Yes |
| `'m'` | 12 | 1 | 1 | Yes |
| `'n'` | 13 | 1 | 1 | Yes |
| `'r'` | 17 | 1 | 1 | Yes |
| All other 21 letters | — | 0 | 0 | Yes |

All 26 entries match -> returns **`true`**.

On **Example 2:** `s = "rat"`, `t = "car"`, at index `2` (`'c'`): `freq1[2] = 0 != freq2[2] = 1` -> immediately returns **`false`**.

## G. Visual Explanation

```mermaid
flowchart TD
    A["Initialize freq1[26] = 0 and freq2[26] = 0"] --> B["For each ch in s: freq1[ch - 'a']++"]
    B --> C["For each ch in t: freq2[ch - 'a']++"]
    C --> D["Loop i = 0 to 25"]
    D --> E{"freq1[i] != freq2[i]?"}
    E -- "Yes" --> F["Return false"]
    E -- "No" --> G{"i + 1 < 26?"}
    G -- "Yes" --> D
    G -- "No" --> H["Return true"]
```

Counting turns an order-independent comparison into a constant-size 26-element array comparison.

## H. C++ Solution

```cpp
/*
 * Problem: 242. Valid Anagram
 * Difficulty: Easy
 * Primary Topic: Strings
 * Approach: Compare 26-letter frequency arrays
 * Time Complexity: O(n)
 * Space Complexity: O(1)
 * Link: https://leetcode.com/problems/valid-anagram/
 */

class Solution {
public:
    bool isAnagram(string s, string t) {
        int freq1[26]={0};
        int freq2[26]={0};

        for(char ch:s){
            freq1[ch - 'a']++;
        }
        for(char ch:t){
            freq2[ch - 'a']++;
        }

        for(int i=0;i<26;i++)
        {
            if(freq1[i]!=freq2[i]) return false;
        }

        return true;

    }
};
```

### Code Walkthrough

- **`int freq1[26]={0}; int freq2[26]={0};`:** Zero-initializes both frequency arrays on the stack (without `={0}`, local arrays in C++ hold garbage values!).
- **First two loops:** Count occurrences of each lowercase letter in `s` and `t`.
- **Final loop:** Returns `false` on the very first letter whose counts differ; otherwise returns `true`.

## I. Complexity Analysis

- **Time Complexity:** `O(n)` (more precisely `O(|s| + |t| + 26)` = `O(|s| + |t|)`).
  - One pass over `s`, one pass over `t`, and a fixed 26-step comparison.
- **Space Complexity:** `O(1)`
  - Two fixed 26-integer arrays use constant memory regardless of string length.

## J. Key Learnings

- **Main DSA concept:** Fixed-alphabet frequency array counting.
- **Key observation:** When order does not matter and the character set is small and fixed, frequency counts beat sorting (`O(n)` vs `O(n log n)`).
- **Common mistakes:**
  - Forgetting `= {0}` when declaring C-style stack arrays in C++ (uninitialized garbage causes random wrong answers).
  - Checking only that every character of `s` exists in `t` without comparing exact counts (fails on `"aacc"` vs `"ccac"`).
  - Missing the Unicode follow-up (fixed size `26` fails outside lowercase ASCII `'a'..'z'`).
- **When to reuse this pattern:** Anagram detection, permutation-in-string sliding windows, palindrome permutation checks, character count equality.
- **Similar problems:**
  - [Group Anagrams](https://leetcode.com/problems/group-anagrams/) (Medium)
  - [Palindrome Permutation](https://leetcode.com/problems/palindrome-permutation/) (Easy)
  - [Find All Anagrams in a String](https://leetcode.com/problems/find-all-anagrams-in-a-string/) (Medium)
  - [Find Resultant Array After Removing Anagrams](https://leetcode.com/problems/find-resultant-array-after-removing-anagrams/) (Easy)
