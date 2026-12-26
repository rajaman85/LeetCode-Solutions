# 438. Find All Anagrams in a String

## A. Problem Overview

- **Problem #:** 438
- **Title:** Find All Anagrams in a String
- **Difficulty:** Medium
- **Topics & Patterns:** Hash Table, String, Sliding Window
- **LeetCode URL:** https://leetcode.com/problems/find-all-anagrams-in-a-string/
- **C++ Solution:** [0438-find-all-anagrams-in-a-string.cpp](./0438-find-all-anagrams-in-a-string.cpp)

## B. Understand the Problem

- **What is given?** Two lowercase English strings `s` and `p`.
- **What do we need to find?** Every starting index in `s` where the substring of length `p.size()` is an **anagram** of `p` (same exact letter counts, any order).
- **Conditions:**
  - Anagrams may overlap (see Example 2).
  - Answer can be returned in any order.
- **Expected output:** A `vector<int>` of all valid starting indices.

**Constraints:**

- `1 <= s.length, p.length <= 3 * 10^(4)`
- `s` and `p` consist of lowercase English letters.

## C. Examples

### Example 1

- **Input:** `s = "cbaebabacd", p = "abc"`
- **Output:** `[0,6]`
- **Explanation:** The substring with start index = `0` is `"cba"`, which is an anagram of `"abc"`. The substring with start index = `6` is `"bac"`, which is an anagram of `"abc"`.

### Example 2

- **Input:** `s = "abab", p = "ab"`
- **Output:** `[0,1,2]`
- **Explanation:**
  - Start index `0`: `"ab"` (anagram of `"ab"`)
  - Start index `1`: `"ba"` (anagram of `"ab"`)
  - Start index `2`: `"ab"` (anagram of `"ab"`)

## D. Brute Force Approach

For each starting index `i` from `0` to `s.size() - p.size()`, either sort `s.substr(i, p.size())` and compare with sorted `p`, or build a fresh 26-letter frequency array and compare against `p`'s counts:

- **Time Complexity:** `O(n * m log m)` with sorting, or `O(n * m)` with fresh counting (where `n = |s|, m = |p|`).
- **Space Complexity:** `O(m)` per substring copy.
- **Why optimization is needed:** Re-counting every window from scratch wastes work because consecutive windows share `m - 1` characters!

## E. Optimized Approach

**Main Observation (Fixed-Size Sliding Window + Single Frequency Difference Array):**

Instead of maintaining *two* frequency arrays (one for `p` and one for the current window), maintain **one** difference array `vector<int> freq(26, 0)`:

- Initially, add every character of `p`: `freq[c - 'a']++`.
- As `right` expands into the window, **subtract** `s[right]`: `freq[s[right] - 'a']--`.
- If the window exceeds length `p.size()`, **restore** `s[left]` by adding it back (`freq[s[left] - 'a']++`) and advancing `left++`.
- When the window length equals `p.size()`, the window is an anagram of `p` **if and only if every entry in `freq` is `0`**.

**Data Structures Used:** One fixed-size `vector<int> freq(26, 0)` and integer pointers `left`, `right`.

**Micro-Optimization Note:** The submitted code scans all `26` buckets whenever the window hits size `p.size()` (still `O(26 * n) = O(n)`). If the alphabet were much larger, maintaining a scalar `matches` (or `nonZero`) counter updated incrementally during add/remove would avoid that 26-element loop completely.

## F. Step-by-Step Dry Run

Trace on **Example 1**: `s = "cbaebabacd"`, `p = "abc"`.
Initially: `freq` has `a:1, b:1, c:1` (all others `0`), `left = 0`.

| `right` | Add `s[right]` | Evict `s[left]` (if len > 3) | `left` | Window | Non-zero entries in `freq` | All 0? | `ans` |
| :---: | :---: | :--- | :---: | :--- | :--- | :---: | :--- |
| 0 | `'c'` | — | 0 | `"c"` | `a:1, b:1` | (len 1) | `[]` |
| 1 | `'b'` | — | 0 | `"cb"` | `a:1` | (len 2) | `[]` |
| 2 | `'a'` | — | 0 | `"cba"` | *(none!)* | **Yes** | **`[0]`** |
| 3 | `'e'` | `'c'` (`left->1`) | 1 | `"bae"` | `c:1, e:-1` | No | `[0]` |
| 4 | `'b'` | `'b'` (`left->2`) | 2 | `"aeb"` | `c:1, e:-1` | No | `[0]` |
| 5 | `'a'` | `'a'` (`left->3`) | 3 | `"eba"` | `c:1, e:-1` | No | `[0]` |
| 6 | `'b'` | `'e'` (`left->4`) | 4 | `"bab"` | `b:-1, c:1` | No | `[0]` |
| 7 | `'a'` | `'b'` (`left->5`) | 5 | `"aba"` | `a:-1, c:1` | No | `[0]` |
| 8 | `'c'` | `'a'` (`left->6`) | 6 | `"bac"` | *(none!)* | **Yes** | **`[0, 6]`** |
| 9 | `'d'` | `'b'` (`left->7`) | 7 | `"acd"` | `b:1, d:-1` | No | `[0, 6]` |

Final returned value: **`[0, 6]`**.

## G. Visual Explanation

```mermaid
flowchart TD
    A["freq(26, 0); for c in p: freq[c - 'a']++"] --> B["left = 0; loop right = 0 to s.size() - 1"]
    B --> C["freq[s[right] - 'a']--"]
    C --> D{"right - left + 1 > p.size()?"}
    D -- "Yes" --> E["freq[s[left] - 'a']++, left++"]
    D -- "No" --> F{"right - left + 1 == p.size()?"}
    E --> F
    F -- "Yes" --> G{"All 26 entries in freq == 0?"}
    G -- "Yes" --> H["ans.push_back(left)"]
    G -- "No" --> B
    H --> B
    F -- "No" --> B
```

Every step shifts the window right by 1 character in `O(1)`, and checks the 26-letter balance array in constant time.

## H. C++ Solution

```cpp
/*
 * Problem: 438. Find All Anagrams in a String
 * Difficulty: Medium
 * Primary Topic: Sliding Window
 * Approach: Fixed-size sliding window maintaining 26-letter frequency difference
 * Time Complexity: O(n)
 * Space Complexity: O(1)
 * Link: https://leetcode.com/problems/find-all-anagrams-in-a-string/
 */

class Solution {
public:
    vector<int> findAnagrams(string s, string p) {
        vector<int> ans;
        vector<int> freq(26, 0);

        for (char c : p)
            freq[c - 'a']++;

        int left = 0;

        for (int right = 0; right < s.size(); right++) {
            freq[s[right] - 'a']--;

            if (right - left + 1 > p.size()) {
                freq[s[left] - 'a']++;
                left++;
            }

            if (right - left + 1 == p.size()) {
                bool valid = true;

                for (int i = 0; i < 26; i++) {
                    if (freq[i] != 0) {
                        valid = false;
                        break;
                    }
                }

                if (valid)
                    ans.push_back(left);
            }
        }

        return ans;
    }
};
```

**Key Lines Explained:**

- `for (char c : p) freq[c - 'a']++;` — seeds the deficit count for every required letter in `p`.
- `freq[s[right] - 'a']--;` — incoming character pays down its deficit (or goes negative if surplus/unneeded).
- `if (right - left + 1 > p.size())` — keeps window length capped at `p.size()` by refunding `s[left]`.
- `if (right - left + 1 == p.size())` — checks all 26 entries are zero; if `s.size() < p.size()`, this condition is never true and `{}` is returned cleanly.

## I. Complexity Analysis

- **Time Complexity:** `O(n + m)` (written `O(n)` in header, where `n = |s|, m = |p|`)
  - Seeding `freq` takes `O(m)`.
  - Loop runs `n` iterations, doing `O(1)` updates and at most `26` comparisons per step (`O(26 * n) = O(n)`).
- **Space Complexity:** `O(1)` auxiliary (ignoring the output vector `ans`).
  - `freq` always has a fixed length of `26` regardless of string lengths.

## J. Key Learnings

- **Main DSA Concept:** Fixed-size sliding window with frequency balance array.
- **Key Observation:** Combining `p`'s counts and the window's counts into a *single* signed difference array turns anagram checking into "is every bucket zero?"
- **Common Mistakes:**
  - Checking `freq == 0` when the window hasn't reached length `p.size()` yet (harmless here since sum of `freq` can only be `0` when length equals `p.size()`, but checking explicitly makes intent crystal clear).
  - Using `s.size() - p.size()` with unsigned arithmetic (underflows when `|s| < |p|`).
- **When to Reuse This Pattern:** Anytime you search for all **permutations or anagrams** of a pattern string inside a larger text (`Permutation in String`, `Find All Anagrams`).
- **Similar Problems:**
  - [Valid Anagram](https://leetcode.com/problems/valid-anagram/) (Easy)
  - [Permutation in String](https://leetcode.com/problems/permutation-in-string/) (Medium)
