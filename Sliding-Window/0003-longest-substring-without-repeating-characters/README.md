# 3. Longest Substring Without Repeating Characters

## A. Problem Overview

- **Problem #:** 3
- **Title:** Longest Substring Without Repeating Characters
- **Difficulty:** Medium
- **Topics & Patterns:** Hash Table, String, Sliding Window
- **LeetCode URL:** https://leetcode.com/problems/longest-substring-without-repeating-characters/
- **C++ Solution:** [0003-longest-substring-without-repeating-characters.cpp](./0003-longest-substring-without-repeating-characters.cpp)
- **Interactive Visualization:** [visualization.html](./visualization.html)

## B. Understand the Problem

- **What is given?** A string `s` containing English letters, digits, symbols, and spaces.
- **What do we need to find?** The length of the longest **substring** (contiguous slice of characters) that contains **no duplicate characters**.
- **Conditions:**
  - Must be a **substring** (contiguous), NOT a subsequence.
  - String `s` may be empty (`length == 0`), in which case answer is `0`.
- **Expected output:** An integer representing the maximum length.

**Constraints:**

- `0 <= s.length <= 10^(5)`
- `s` consists of English letters, digits, symbols and spaces.

## C. Examples

### Example 1

- **Input:** `s = "abcabcbb"`
- **Output:** `3`
- **Explanation:** The answer is `"abc"`, with the length of `3`. Note that `"bca"` and `"cab"` are also correct answers.

### Example 2

- **Input:** `s = "bbbbb"`
- **Output:** `1`
- **Explanation:** The answer is `"b"`, with the length of `1`.

### Example 3

- **Input:** `s = "pwwkew"`
- **Output:** `3`
- **Explanation:** The answer is `"wke"`, with the length of `3`. Notice that the answer must be a substring, `"pwke"` is a subsequence and not a substring.

## D. Brute Force Approach

Generate every substring `s[i..j]` (`0 <= i <= j < n`) and check if all characters are unique using a hash set:

1. For each start `i`, create an empty set.
2. Expand `j` from `i` to `n - 1`: if `s[j]` is already in the set, break; otherwise insert `s[j]` and update `maxi = max(maxi, j - i + 1)`.

- **Time Complexity:** `O(n * min(n, k))` (or `O(n^2)` without early break), where `k` is the character set size.
- **Space Complexity:** `O(min(n, k))`.
- **Why optimization is needed:** Even though the charset is bounded, re-scanning from `i + 1` throws away all uniqueness information we already gathered about the window.

## E. Optimized Approach

**Main Observation (Variable-Size Sliding Window):**

Maintain a valid window `s[left .. right]` whose characters are stored in an `unordered_set<char> st` — invariant: **every character in `st` is unique and matches `s[left .. right]`**.

As `right` moves from `0` to `n - 1`:
1. If `s[right]` is **already** in `st`, the window would have a duplicate. Shrink from the left: erase `s[left]` and increment `left` repeatedly **until** `s[right]` is no longer in `st`.
2. Insert `s[right]` into `st`.
3. Now the window `[left .. right]` is valid again! Update `maxi = max(maxi, right - left + 1)`.

**Data Structures Used:** `unordered_set<char>` and two integer pointers (`left`, `right`).

**Alternative Note:** Using an `int lastIndex[128]` array storing each character's last seen index lets you **jump** `left = max(left, lastIndex[s[right]] + 1)` in a single step instead of erasing one character at a time in the `while` loop, reducing constant-factor hash overhead. Both are `O(n)` time!

**Beginner Intuition:** Think of a stretchy window over the text. Expand the right edge freely while every letter is new. The moment you hit a repeat, pull the left edge forward until that repeated letter falls out, then keep stretching!

## F. Step-by-Step Dry Run

Trace on **Example 1**: `s = "abcabcbb"`.

| `right` | `s[right]` | Duplicate in `st`? | Shrink actions (`left++`, erase) | `left` | Window `s[left..right]` | Length | `maxi` |
| :---: | :---: | :---: | :--- | :---: | :--- | :---: | :---: |
| 0 | `'a'` | No | — | 0 | `"a"` | 1 | 1 |
| 1 | `'b'` | No | — | 0 | `"ab"` | 2 | 2 |
| 2 | `'c'` | No | — | 0 | `"abc"` | **3** | **3** |
| 3 | `'a'` | Yes | Erase `'a'` (`left->1`) | 1 | `"bca"` | 3 | 3 |
| 4 | `'b'` | Yes | Erase `'b'` (`left->2`) | 2 | `"cab"` | 3 | 3 |
| 5 | `'c'` | Yes | Erase `'c'` (`left->3`) | 3 | `"abc"` | 3 | 3 |
| 6 | `'b'` | Yes | Erase `'a'` (`left->4`), erase `'b'` (`left->5`) | 5 | `"cb"` | 2 | 3 |
| 7 | `'b'` | Yes | Erase `'c'` (`left->6`), erase `'b'` (`left->7`) | 7 | `"b"` | 1 | 3 |

Final returned value: **`3`**.

## G. Visual Explanation

```mermaid
flowchart TD
    A["st = {}, left = 0, maxi = 0"] --> B["Loop right = 0 to s.size() - 1"]
    B --> C{"s[right] in st?"}
    C -- "Yes" --> D["Erase s[left] from st, left++"]
    D --> C
    C -- "No" --> E["Insert s[right] into st"]
    E --> F["maxi = max(maxi, right - left + 1)"]
    F --> B
    B -- "Done" --> G["Return maxi"]
```

Notice that even though there is a `while` loop inside the `for` loop, each character in `s` is **inserted once** by `right` and **erased at most once** by `left`, so total operations are linear.

[Open interactive visualization](./visualization.html)

## H. C++ Solution

```cpp
/*
 * Problem: 3. Longest Substring Without Repeating Characters
 * Difficulty: Medium
 * Primary Topic: Sliding Window
 * Approach: Variable-size window with unordered_set for unique characters
 * Time Complexity: O(n)
 * Space Complexity: O(min(n, k))
 * Link: https://leetcode.com/problems/longest-substring-without-repeating-characters/
 */

class Solution {
public:
    int lengthOfLongestSubstring(string s) {
        unordered_set<char> st;
        int left = 0, maxi = 0;

        for (int right = 0; right < s.size(); right++) {
            while (st.count(s[right])) {
                st.erase(s[left]);
                left++;
            }

            st.insert(s[right]);
            maxi = max(maxi, right - left + 1);
        }

        return maxi;
    }
};
```

**Key Lines Explained:**

- `while (st.count(s[right]))` — shrinks from the left until the prior occurrence of `s[right]` is evicted (note: we must also evict everything *before* that prior occurrence so the window stays contiguous).
- `st.insert(s[right]);` — adds the current character once uniqueness is restored.
- `maxi = max(maxi, right - left + 1);` — window length is inclusive on both ends: `right - left + 1`.
- Empty string `""` skips the loop and safely returns `0`.

## I. Complexity Analysis

- **Time Complexity:** `O(n)` average
  - Each index is visited once by `right` and at most once by `left`, giving at most `2n` hash-set operations (`O(1)` average each).
- **Space Complexity:** `O(min(n, k))`
  - `st` holds at most one copy of each distinct character in `s`, where `k` is the character set size (at most 128/256 for ASCII `char`).

## J. Key Learnings

- **Main DSA Concept:** Variable-size sliding window (expand right, shrink left to restore invariant).
- **Key Observation:** Removing duplicates from the left preserves contiguity and guarantees every element enters and leaves the window at most once.
- **Common Mistakes:**
  - Clearing the *entire* set on a duplicate instead of shrinking from `left` (misses valid windows like `"wke"` in `"pwwkew"` or `"vdf"` in `"dvdf"`).
  - Forgetting `+ 1` in window length `right - left + 1`.
  - Confusing substring (contiguous) with subsequence.
- **When to Reuse This Pattern:** Any "longest substring / subarray satisfying a monotonic validity condition" problem (at most `K` distinct chars, max erasure value, etc.).
- **Similar Problems:**
  - [Longest Substring with At Most Two Distinct Characters](https://leetcode.com/problems/longest-substring-with-at-most-two-distinct-characters/) (Medium)
  - [Longest Substring with At Most K Distinct Characters](https://leetcode.com/problems/longest-substring-with-at-most-k-distinct-characters/) (Medium)
  - [Subarrays with K Different Integers](https://leetcode.com/problems/subarrays-with-k-different-integers/) (Hard)
  - [Maximum Erasure Value](https://leetcode.com/problems/maximum-erasure-value/) (Medium)
