# 76. Minimum Window Substring

## A. Problem Overview

- **Problem #:** 76
- **Title:** Minimum Window Substring
- **Difficulty:** Hard
- **Topics & Patterns:** Hash Table, String, Sliding Window
- **LeetCode URL:** https://leetcode.com/problems/minimum-window-substring/
- **C++ Solution:** [0076-minimum-window-substring.cpp](./0076-minimum-window-substring.cpp)
- **Interactive Visualization:** [visualization.html](./visualization.html)

## B. Understand the Problem

- **What is given?** Two strings `s` (length `m`) and `t` (length `n`) consisting of uppercase and lowercase English letters.
- **What do we need to find?** The **shortest contiguous substring** of `s` that contains **every character of `t`** (including duplicate frequencies).
- **Conditions:**
  - If no such substring exists, return `""`.
  - Test cases guarantee that when an answer exists, it is unique.
  - Follow-up goal: run in **`O(m + n)` time**.
- **Expected output:** The minimum window substring of `s` (or `""`).

**Constraints:**

- `m == s.length`
- `n == t.length`
- `1 <= m, n <= 10^(5)`
- `s` and `t` consist of uppercase and lowercase English letters.

## C. Examples

### Example 1

- **Input:** `s = "ADOBECODEBANC", t = "ABC"`
- **Output:** `"BANC"`
- **Explanation:** The minimum window substring `"BANC"` includes `'A'`, `'B'`, and `'C'` from string `t`.

### Example 2

- **Input:** `s = "a", t = "a"`
- **Output:** `"a"`
- **Explanation:** The entire string `s` is the minimum window.

### Example 3

- **Input:** `s = "a", t = "aa"`
- **Output:** `""`
- **Explanation:** Both `'a'`s from `t` must be included in the window. Since the largest window of `s` only has one `'a'`, return empty string.

## D. Brute Force Approach

Check every substring `s[i..j]` (`0 <= i <= j < m`) and verify whether its character frequency covers `t`'s frequency:

- **Time Complexity:** `O(m^2 * (m + n))` naively, or `O(m^2)` maintaining counts incrementally.
- **Space Complexity:** `O(k)` where `k` is the charset size.
- **Why optimization is needed:** For `m = 10^5`, `O(m^2) = 10^{10}` operations immediately triggers TLE.

## E. Optimized Approach

**Main Observation (Expand-Then-Shrink Sliding Window with Deficit Map):**

Track how many copies of each character we still **need** using a single map `mp` and a single scalar counter `count = t.size()` (total needed characters still missing from the window):

- Initially, `mp[c]` equals the count of `c` in `t`.
- `mp[c] > 0`: we still **need** `mp[c]` more of `c`.
- `mp[c] == 0`: exact requirement met.
- `mp[c] < 0`: we have **surplus** (extra/unneeded) copies of `c` inside the window.

Now sweep `right` from `0` to `s.size() - 1`:
1. **Expand right:** If `mp[s[right]] > 0`, this character helps fulfill a requirement, so `count--`. Then decrement `mp[s[right]]--`.
2. **Shrink left while valid (`count == 0`):** Every character of `t` is currently covered!
   - Update `(start, minLen)` if `right - left + 1 < minLen`.
   - Remove `s[left]` by doing `mp[s[left]]++`.
   - If `mp[s[left]] > 0`, removing it just made us *short* on a required character, so `count++` (exits the `while` loop on next check).
   - Advance `left++`.

**Data Structures Used:** `unordered_map<char, int> mp`, plus integer variables `left`, `count`, `start`, `minLen`.

**Micro-Optimization Note:** For ASCII letters, replacing `unordered_map<char, int>` with a fixed `int mp[128] = {0}` array avoids hashing overhead and default-insertions for non-`t` characters (though both run in `O(m + n)` time).

## F. Step-by-Step Dry Run

Trace on **Example 1**: `s = "ADOBECODEBANC"`, `t = "ABC"`.
Initially: `mp = {A:1, B:1, C:1}`, `count = 3`, `left = 0`, `minLen = INT_MAX`.

| `right` | `s[right]` | Action | `count` | `left` | Window Valid? / Shrink & Best |
| :---: | :---: | :--- | :---: | :---: | :--- |
| 0 | `'A'` | `mp[A]: 1->0` (`count->2`) | 2 | 0 | No |
| 1–2 | `'D','O'` | `mp[D]=-1, mp[O]=-1` | 2 | 0 | No |
| 3 | `'B'` | `mp[B]: 1->0` (`count->1`) | 1 | 0 | No |
| 4 | `'E'` | `mp[E]=-1` | 1 | 0 | No |
| 5 | `'C'` | `mp[C]: 1->0` (`count->0`) | **0** -> 1 | 0 -> 1 | Best: **`"ADOBEC"`** (`len=6, start=0`); drop `'A'` (`mp[A]->1`, `count->1`) |
| 6–9 | `'O','D','E','B'` | `mp[O]=-2, mp[D]=-2, mp[E]=-2, mp[B]=-1` | 1 | 1 | No |
| 10 | `'A'` | `mp[A]: 1->0` (`count->0`) | **0** -> 1 | 1 -> 6 | Drop `D,O,B,E` (`mp[B]->0` still valid); drop `'C'` (`mp[C]->1`, `count->1`) — shortest was `len=6` |
| 11 | `'N'` | `mp[N]=-1` | 1 | 6 | No |
| 12 | `'C'` | `mp[C]: 1->0` (`count->0`) | **0** -> 1 | 6 -> 10 | Drop `O` (`len=7`), `D` (`len=6`), `E` (**`"EBANC"`**, `len=5`), `B` (**`"BANC"`**, `len=4, start=9`), `mp[B]->1`, `count->1` |

Final result: `s.substr(9, 4) =` **`"BANC"`**.

## G. Visual Explanation

```mermaid
flowchart TD
    A["Fill mp with frequencies of t; count = t.size()"] --> B["Loop right = 0 to s.size() - 1"]
    B --> C{"mp[s[right]] > 0?"}
    C -- "Yes" --> D["count--"]
    C -- "No" --> E["mp[s[right]]--"]
    D --> E
    E --> F{"count == 0?"}
    F -- "No" --> B
    F -- "Yes" --> G["Update start, minLen if smaller window"]
    G --> H["mp[s[left]]++"]
    H --> I{"mp[s[left]] > 0?"}
    I -- "Yes" --> J["count++"]
    I -- "No" --> K["left++"]
    J --> K
    K --> F
```

The single `count` variable summarizes whether *all* characters of `t` are satisfied, letting both expansion and shrinking run in `O(1)` time without re-scanning the frequency map.

[Open interactive visualization](./visualization.html)

## H. C++ Solution

```cpp
/*
 * Problem: 76. Minimum Window Substring
 * Difficulty: Hard
 * Primary Topic: Sliding Window
 * Approach: Expand right pointer and shrink left using character frequency map
 * Time Complexity: O(n + m)
 * Space Complexity: O(k)
 * Link: https://leetcode.com/problems/minimum-window-substring/
 */

class Solution {
public:
    string minWindow(string s, string t) {
        unordered_map<char, int> mp;

        for (char c : t)
            mp[c]++;

        int left = 0, count = t.size();
        int start = 0, minLen = INT_MAX;

        for (int right = 0; right < s.size(); right++) {
            if (mp[s[right]] > 0)
                count--;

            mp[s[right]]--;

            while (count == 0) {
                if (right - left + 1 < minLen) {
                    minLen = right - left + 1;
                    start = left;
                }

                mp[s[left]]++;

                if (mp[s[left]] > 0)
                    count++;

                left++;
            }
        }

        return minLen == INT_MAX ? "" : s.substr(start, minLen);
    }
};
```

**Key Lines Explained:**

- `if (mp[s[right]] > 0) count--;` — only decrements `count` when the incoming character actually reduces a remaining deficit (not for surplus copies or irrelevant characters).
- `mp[s[right]]--;` — decrements for every character; irrelevant characters become negative (`-1`, `-2`, ...), which never triggers `> 0` later.
- `while (count == 0)` — aggressively shrinks the window from `left` while it remains valid, recording the minimum length found.
- `mp[s[left]]++; if (mp[s[left]] > 0) count++;` — restoring a character back above `0` means we just lost a *needed* copy, breaking validity.
- `return minLen == INT_MAX ? "" : s.substr(start, minLen);` — handles impossible cases like Example 3 without invalid slicing.

## I. Complexity Analysis

- **Time Complexity:** `O(m + n)` (written `O(n + m)` in code header)
  - Building `mp` takes `O(n)`.
  - Each character in `s` is processed once by `right` and at most once by `left`, doing `O(1)` average hash-map work per step.
- **Space Complexity:** `O(k)`
  - `mp` stores at most `k` distinct characters appearing in `s` and `t` (at most `52` for uppercase/lowercase English letters).

## J. Key Learnings

- **Main DSA Concept:** Variable-size sliding window with a single `count` (deficit) tracker.
- **Key Observation:** Allowing irrelevant/excess characters to go **negative** in the frequency map eliminates the need for a second map or special `if (mp.count(...))` checks.
- **Common Mistakes:**
  - Decrementing `count` even when `mp[s[right]] <= 0` (breaks duplicate counting like Example 3).
  - Forgetting to check `minLen == INT_MAX` before calling `s.substr`.
  - Returning a substring directly inside the loop instead of just saving `(start, minLen)` (repeated copying degrades performance to `O(m^2)`!).
- **When to Reuse This Pattern:** Anytime you need the **shortest** contiguous window covering a multiset of required items.
- **Similar Problems:**
  - [Substring with Concatenation of All Words](https://leetcode.com/problems/substring-with-concatenation-of-all-words/) (Hard)
  - [Minimum Size Subarray Sum](https://leetcode.com/problems/minimum-size-subarray-sum/) (Medium)
  - [Sliding Window Maximum](https://leetcode.com/problems/sliding-window-maximum/) (Hard)
  - [Permutation in String](https://leetcode.com/problems/permutation-in-string/) (Medium)
