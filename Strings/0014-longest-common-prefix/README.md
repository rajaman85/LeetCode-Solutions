# 14. Longest Common Prefix

## A. Problem Overview

- **Problem Number:** 14
- **Title:** Longest Common Prefix
- **Difficulty:** Easy
- **Topics & Patterns:** Array, String, Trie, Horizontal Scanning
- **LeetCode Link:** [Longest Common Prefix](https://leetcode.com/problems/longest-common-prefix/)
- **C++ Solution:** [0014-longest-common-prefix.cpp](./0014-longest-common-prefix.cpp)

## B. Understand the Problem

- **What is given?** An array of strings `strs` containing between `1` and `200` strings, each of length `0` to `200`, made of lowercase English letters (when non-empty).
- **What do we need to find?** The longest prefix string shared by **every** string in `strs`.
- **Important conditions:**
  - A prefix must start at index `0` of every string.
  - If any string is empty, or if no starting characters match across all strings, the answer is `""`.
  - If `strs` contains only one string, that entire string is the answer.
- **Expected output:** Return the longest common prefix string (or `""`).

## C. Examples

### Example 1

```text
Input: strs = ["flower","flow","flight"]
Output: "fl"
```

All three strings start with `'f'`, then `'l'`, but differ at index `2` (`'o'`, `'o'`, `'i'`).

### Example 2

```text
Input: strs = ["dog","racecar","car"]
Output: ""
Explanation: There is no common prefix among the input strings.
```

The very first characters (`'d'`, `'r'`, `'c'`) do not match.

### Constraints

- `1 <= strs.length <= 200`
- `0 <= strs[i].length <= 200`
- `strs[i]` consists of only lowercase English letters if it is non-empty.

## D. Brute Force Approach

Generate every prefix of `strs[0]` from longest to shortest (or shortest to longest) and check whether every other string in `strs` starts with that prefix. That repeatedly compares the same leading characters over and over, leading to `O(m * S)` or `O(n * m^2)` work where `n = strs.size()`, `m = strs[0].size()`, and `S` is the total number of characters. Maintaining a shrinking prefix directly avoids re-testing impossible prefixes.

## E. Optimized Approach

- **Main observation:** The longest common prefix of the whole array is associative:
  `LCP(s0, s1, s2, ...) = LCP(LCP(s0, s1), s2, ...)`.
  A prefix that fails to match `strs[i]` can never be restored by later strings, so the candidate prefix `ans` can only **shrink** (never grow).
- **Approach (Horizontal Scanning):**
  1. Start with `ans = strs[0]`.
  2. For each remaining string `strs[i]`, walk `j` forward while `ans[j] == strs[i][j]` and both indices stay in bounds.
  3. Truncate `ans = ans.substr(0, j)`.
  4. **Early exit:** If `ans` becomes empty, immediately return `""`.
- **Data structures used:** Only the candidate string `ans` and loop indices `i`, `j`.
- **Alternative approaches:**
  - **Vertical scanning** compares column `j` across all strings before moving to column `j + 1`, avoiding shrinking `ans` repeatedly.
  - **Sort + compare first & last** takes `O(n log n * m)` time (slower asymptotically when strings are long, though short to write).
  - **Trie** is useful if you must answer many prefix queries against a static dictionary.

## F. Step-by-Step Dry Run

Trace on **Example 1:** `strs = ["flower", "flow", "flight"]`.

Initially: `ans = strs[0] = "flower"`.

| `i` | `strs[i]` | Character Comparisons (`j`) | First Mismatch / End `j` | Updated `ans = ans.substr(0, j)` | Empty? |
| --- | --- | --- | --- | --- | --- |
| 1 | `"flow"` | `j=0:'f'=='f'`, `j=1:'l'=='l'`, `j=2:'o'=='o'`, `j=3:'w'=='w'` | `j = 4` (end of `"flow"`) | `"flow"` | No |
| 2 | `"flight"` | `j=0:'f'=='f'`, `j=1:'l'=='l'`, `j=2:'o'!='i'` | `j = 2` | `"fl"` | No |

Loop finishes and returns **`"fl"`**.

## G. Visual Explanation

```mermaid
flowchart TD
    A["Initialize ans = strs[0]"] --> B["Loop i = 1 to strs.size() - 1"]
    B --> C["j = 0"]
    C --> D{"j < ans.size() and j < strs[i].size() and ans[j] == strs[i][j]?"}
    D -- "Yes" --> E["j++"]
    E --> D
    D -- "No" --> F["ans = ans.substr(0, j)"]
    F --> G{"ans.empty()?"}
    G -- "Yes" --> H["Return empty string"]
    G -- "No" --> I{"More strings i + 1 < strs.size()?"}
    I -- "Yes" --> B
    I -- "No" --> J["Return ans"]
```

At each step, `ans` stores the common prefix of `strs[0..i]`. Once it hits length `0`, the algorithm stops early without scanning the rest of the array.

## H. C++ Solution

```cpp
/*
 * Problem: 14. Longest Common Prefix
 * Difficulty: Easy
 * Primary Topic: Strings
 * Approach: Horizontal prefix scanning across all strings
 * Time Complexity: O(S)
 * Space Complexity: O(1)
 * Link: https://leetcode.com/problems/longest-common-prefix/
 */

class Solution {
public:
    string longestCommonPrefix(vector<string>& strs) {
        string ans = strs[0];

        for (int i = 1; i < strs.size(); i++) {
            int j = 0;

            while (j < ans.size() && j < strs[i].size() &&
                   ans[j] == strs[i][j]) {
                j++;
            }

            ans = ans.substr(0, j);

            if (ans.empty()) {
                return "";
            }
        }

        return ans;
    }
};
```

### Code Walkthrough

- **`string ans = strs[0];`:** Assumes `strs` has at least one string (guaranteed by `1 <= strs.length <= 200`).
- **Inner `while` loop:** Advances `j` as long as both `ans` and `strs[i]` have matching characters at index `j`.
- **`ans = ans.substr(0, j);`:** Keeps only the matched prefix of length `j` (note: `ans.resize(j)` does the same truncation in-place without allocating a temporary copy).
- **Early exit `if (ans.empty()) return "";`:** Avoids inspecting remaining strings once no common prefix exists.

## I. Complexity Analysis

- **Time Complexity:** `O(S)` where `S` is the sum of all characters across all strings in `strs`.
  - In the worst case (when all strings are identical), every character of every string is compared once.
  - Because `ans` shrinks over time, later comparisons can only do less work.
- **Space Complexity:** `O(1)` auxiliary space beyond the output string `ans` (which holds up to `strs[0].size()` characters, copied once from `strs[0]`; note that `ans.substr(0, j)` also creates a temporary copy before assigning back to `ans`, whereas `ans.resize(j)` shrinks in place).

## J. Key Learnings

- **Main DSA concept:** Horizontal prefix scanning (iterative pairwise reduction).
- **Key observation:** The common prefix is monotonically non-increasing; once it reaches `""`, stop immediately.
- **Common mistakes:**
  - Forgetting to guard `j < ans.size()` or `j < strs[i].size()`, causing out-of-bounds reads when one string is shorter.
  - Not checking `strs.empty()` in unconstrained interview contexts.
  - Confusing common *prefix* (must start at index 0) with common *substring*.
- **When to reuse this pattern:** Intersecting ranges, prefixes, or constraints across a list where early failure can immediately terminate the scan.
- **Similar problems:**
  - [Smallest Missing Integer Greater Than Sequential Prefix Sum](https://leetcode.com/problems/smallest-missing-integer-greater-than-sequential-prefix-sum/) (Easy)
  - [Find the Length of the Longest Common Prefix](https://leetcode.com/problems/find-the-length-of-the-longest-common-prefix/) (Medium)
  - [Longest Common Suffix Queries](https://leetcode.com/problems/longest-common-suffix-queries/) (Hard)
  - [Longest Common Prefix After at Most One Removal](https://leetcode.com/problems/longest-common-prefix-after-at-most-one-removal/) (Medium)
