# 4154. Permutation Difference Between Two Strings II

## A. Problem Overview

- **Problem:** 4154. Permutation Difference Between Two Strings II
- **Difficulty:** Medium
- **Topics / Patterns:** Strings, Greedy, Sorting / Rearrangement Inequality
- **Language:** Python3
- **LeetCode Link:** [https://leetcode.com/problems/permutation-difference-between-two-strings-ii/](https://leetcode.com/problems/permutation-difference-between-two-strings-ii/)
- **Solution File:** [4154-permutation-difference-between-two-strings-ii.py](./4154-permutation-difference-between-two-strings-ii.py)

## B. Understand the Problem

- Two lowercase strings `s` and `t` are anagrams of each other (`n <= 5 * 10^5`).
- Pair every index `i` of `s` with a unique index `j` of `t` such that `s[i] == t[j]`.
- Cost of a pairing is `sum(|i - j|)`.
- Return the **minimum** possible total cost across all valid pairings.

## C. Examples

- **Example 1:** `s = "abc", t = "bac"` → **`2`** (`|0-1| + |1-0| + |2-2| = 2`).
- **Example 2:** `s = "aab", t = "aba"` → **`2`** (`'a'`: `(0,0),(1,2) -> 1`; `'b'`: `(2,1) -> 1`).
- **Example 3:** `s = "abba", t = "baab"` → **`4`** (`'a'`: `(0,1),(3,2) -> 2`; `'b'`: `(1,0),(2,3) -> 2`).

Constraints: `1 <= s.length == t.length <= 5 * 10^5`, lowercase English letters, `t` is an anagram of `s`.

## D. Brute Force Approach

Trying every permutation of matching indices for each repeated character takes exponential time (`O(prod(freq[c]!))`).

## E. Optimized Approach

**Key observation (no-crossing greedy / rearrangement theorem):**
For any fixed character `c`, suppose its sorted occurrence indices are `a_1 < a_2 < ... < a_k` in `s` and `b_1 < b_2 < ... < b_k` in `t`.
Pairing them **in sorted order** (`a_1 <-> b_1`, `a_2 <-> b_2`, ...) always minimizes `sum(|a_m - b_m|)` — swapping any two inverted pairs never decreases the sum of absolute distances!

Because we scan `s` and `t` from left to right (`i = 0 .. n-1`), the index lists `pss[c]` and `pst[c]` are **already sorted automatically**, so no sorting is needed!

## F. Step-by-Step Dry Run

`s = "abba", t = "baab"`:

| Char `c` | `pss[c]` | `pst[c]` | Paired `(i, j)` | Cost `|i - j|` |
| :---: | :---: | :---: | :--- | :---: |
| `'a'` | `[0, 3]` | `[1, 2]` | `(0, 1), (3, 2)` | `1 + 1 = 2` |
| `'b'` | `[1, 2]` | `[0, 3]` | `(1, 0), (2, 3)` | `1 + 1 = 2` |

**Total:** `2 + 2 = 4`.

## G. Visual Explanation

```mermaid
flowchart LR
    A["Single pass over s and t"] --> B["Append i to pss[s[i]] and pst[t[i]]"]
    B --> C["Both lists are already sorted ascending"]
    C --> D["For each letter c in 'a'..'z'"]
    D --> E["Sum |i - j| for zipped (i, j) pairs"]
```

## H. Python3 Solution

```python
class Solution:
    def findPermutationDifference(self, s: str, t: str) -> int:
        pss=[[] for _ in range(26)]
        pst=[[] for _ in range(26)]

        for i,(chs, cht) in enumerate(zip(s,t)):
            pss[ord(chs)-97].append(i)
            pst[ord(cht)-97].append(i)

        ans=0
        for c in range(26):
            for i,j in zip(pss[c],pst[c]):
                ans+=abs(i-j)
        return ans
```

*(Note: storing `26` lists uses `O(n)` space; an alternative running-balance prefix sum reduces space to `O(26) = O(1)`.)*

## I. Complexity Analysis

- **Time Complexity:** `O(n)` — one pass to collect positions and one pass summing `n` total pairs.
- **Space Complexity:** `O(n)` — stores `2n` indices across the `26` buckets.

## J. Key Learnings

- **Main Concept:** Pairing two sorted sequences element-by-element minimizes `L1` distance (`sum |a_i - b_i|`).
- **Common Mistake:** Calling `.sort()` on every bucket (unnecessary since indices arrive in ascending order).
- **Reuse:** **2037. Minimum Number of Moves to Seat Everyone**, matching tasks/workers on a 1D line.
