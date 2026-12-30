# 3090. Maximum Length Substring With Two Occurrences

## A. Problem Overview

- **Problem:** 3090. Maximum Length Substring With Two Occurrences
- **Difficulty:** Easy
- **Topics / Patterns:** Hash Table, String, Sliding Window
- **Language:** C++
- **LeetCode Link:** [https://leetcode.com/problems/maximum-length-substring-with-two-occurrences/](https://leetcode.com/problems/maximum-length-substring-with-two-occurrences/)
- **Solution File:** [3090-maximum-length-substring-with-two-occurrences.cpp](./3090-maximum-length-substring-with-two-occurrences.cpp)

## B. Understand the Problem

Given a lowercase string `s`, return the length of the **longest contiguous substring** in which every character appears **at most twice**.

## C. Examples

- **Example 1:** `s = "bcbbbcba"` → **`4`** (`"bcba"`).
- **Example 2:** `s = "aaaa"` → **`2`** (`"aa"`).

## D. Brute Force Approach

Check every substring `(i, j)` with a frequency array of size 26.

- **Time Complexity:** `O(n^2)`.
- **Space Complexity:** `O(1)`.

## E. Optimized Approach

Standard variable-size **sliding window** with `freq[26]`:
1. Expand `right`, incrementing `freq[s[right] - 'a']`.
2. While `freq[s[right] - 'a'] > 2`, decrement `freq[s[left] - 'a']` and advance `left`.
3. Update `ans = max(ans, right - left + 1)`.

## F. Step-by-Step Dry Run

`s = "bcbbbcba"`:

| `right` | Char | Window `[left..right]` | Shrink? | `ans` |
| :---: | :---: | :---: | :---: | :---: |
| 0..2 | `b,c,b` | `"bcb"` | No | 3 |
| 3 | `b` | `"cb"` (`b` hit 3) | Yes (`left->2`) | 3 |
| 4 | `b` | `"bb"` (`b` hit 3) | Yes (`left->3`) | 3 |
| 5 | `c` | `"bbc"` | No | 3 |
| 6 | `b` | `"bcb"` (`b` hit 3) | Yes (`left->4`) | 3 |
| 7 | `a` | `"bcba"` | No | **`4`** |

## G. Visual Explanation

```mermaid
flowchart LR
    A["Expand right: freq[s[right]]++"] --> B{"freq[s[right]] > 2?"}
    B -- Yes --> C["freq[s[left]]--; left++"]
    C --> B
    B -- No --> D["ans = max(ans, right - left + 1)"]
```

## H. C++ Solution

```cpp
class Solution {
public:
    int maximumLengthSubstring(string s) {
        int freq[26] = {};
        int left = 0, ans = 0;

        for (int right = 0; right < s.size(); right++) {
            freq[s[right] - 'a']++;

            while (freq[s[right] - 'a'] > 2) {
                freq[s[left] - 'a']--;
                left++;
            }

            ans = max(ans, right - left + 1);
        }

        return ans;
    }
};
```

- Only `s[right]` can violate the `<= 2` constraint when expanding, so checking `freq[s[right] - 'a'] > 2` suffices.

## I. Complexity Analysis

- **Time Complexity:** `O(n)` — each pointer moves at most `n` steps.
- **Space Complexity:** `O(1)` — fixed `freq[26]` array.

## J. Key Learnings

- **Main Concept:** Sliding window with an invariant `max_freq <= k` (`k = 2`).
- **Common Mistake:** Using `if` instead of `while` when shrinking `left`.
