# 2904. Shortest and Lexicographically Smallest Beautiful String

## A. Problem Overview

- **Problem:** 2904. Shortest and Lexicographically Smallest Beautiful String
- **Difficulty:** Medium
- **Topics / Patterns:** String, Sliding Window
- **Language:** C++
- **LeetCode Link:** [https://leetcode.com/problems/shortest-and-lexicographically-smallest-beautiful-string/](https://leetcode.com/problems/shortest-and-lexicographically-smallest-beautiful-string/)
- **Solution File:** [2904-shortest-and-lexicographically-smallest-beautiful-string.cpp](./2904-shortest-and-lexicographically-smallest-beautiful-string.cpp)

## B. Understand the Problem

A binary substring is **beautiful** if it contains **exactly `k` `'1'` characters**. Return the **shortest** beautiful substring — and if there is a tie in length, the **lexicographically smallest** one (or `""` if none exists).

## C. Examples

- **Example 1:** `s = "100011001", k = 3` → **`"11001"`** (shortest length is `5`).
- **Example 2:** `s = "1011", k = 2` → **`"11"`**.

## D. Brute Force Approach

Check every substring `(i, j)`, count `'1'`s, and track shortest / lexicographically smallest.

- **Time Complexity:** `O(n^3)`.
- **Space Complexity:** `O(n)`.

## E. Optimized Approach

Maintain a **variable sliding window** `[left, right]` with `ones` counting `'1'`s:
1. Expand `right`: add `s[right] == '1'`.
2. While `ones > k`: shrink `left` until `ones == k`.
3. While `ones == k && s[left] == '0'`: trim leading `'0'`s — a shortest beautiful substring must start with `'1'`.
4. If `ones == k`, compare `(len, s[left..right])` against `(bestLen, s[bestStart..])` using `s.compare(...)` without allocating temporary substrings!

## F. Step-by-Step Dry Run

`s = "1011", k = 2`:

| `right` | `s[right]` | Window after trim | `ones` | `best` |
| :---: | :---: | :---: | :---: | :---: |
| 0 | `'1'` | `"1"` | 1 | `""` |
| 1 | `'0'` | `"10"` | 1 | `""` |
| 2 | `'1'` | `"101"` | 2 | `"101"` (`len=3`) |
| 3 | `'1'` | `"11"` (dropped `'1','0'`) | 2 | **`"11"` (`len=2`)** |

## G. Visual Explanation

```mermaid
flowchart LR
    A["Expand right; ones += s[right] == '1'"] --> B["While ones > k: shrink left"]
    B --> C["While ones == k and s[left] == '0': left++"]
    C --> D{"ones == k and better (len, lex)?"}
    D -- Yes --> E["Update bestLen, bestStart"]
    D -- No --> A
    E --> A
```

## H. C++ Solution

```cpp
class Solution {
public:
    string shortestBeautifulSubstring(string s, int k) {
        int n = s.size(), left = 0, ones = 0;
        int bestLen = n + 1, bestStart = -1;

        for (int right = 0; right < n; right++) {
            ones += s[right] == '1';

            while (ones > k) {
                ones -= s[left++] == '1';
            }

            while (ones == k && s[left] == '0') {
                left++;
            }

            if (ones == k) {
                int len = right - left + 1;

                if (len < bestLen ||
                    (len == bestLen && s.compare(left, len, s, bestStart, bestLen) < 0)) {
                    bestLen = len;
                    bestStart = left;
                }
            }
        }

        return bestStart == -1 ? "" : s.substr(bestStart, bestLen);
    }
};
```

- `s.compare(left, len, s, bestStart, bestLen) < 0` breaks length ties with zero extra substring allocations.

## I. Complexity Analysis

- **Time Complexity:** `O(n^2)` worst case (if many length ties invoke `s.compare`), `O(n)` typical.
- **Space Complexity:** `O(1)` extra space (excluding returned substring).

## J. Key Learnings

- **Main Concept:** Trimming leading `'0'`s guarantees every candidate window ending at `right` is minimal.
- **Common Mistake:** Forgetting to trim leading `'0'`s after shrinking from `ones > k` to `ones == k`.
