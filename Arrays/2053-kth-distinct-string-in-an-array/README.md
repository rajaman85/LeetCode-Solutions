# 2053. Kth Distinct String in an Array

## A. Problem Overview

- **Problem:** 2053. Kth Distinct String in an Array
- **Difficulty:** Easy
- **Topics / Patterns:** Array, Hash Table, String, Counting
- **Language:** Python3
- **LeetCode Link:** [https://leetcode.com/problems/kth-distinct-string-in-an-array/](https://leetcode.com/problems/kth-distinct-string-in-an-array/)
- **Published LeetCode Solution:** [C++ / Python3 Visual Post](https://leetcode.com/problems/kth-distinct-string-in-an-array/solutions/8667846/c-why-2-passes-order-safe-hash-map-visua-87s1/)
- **Solution File:** [2053-kth-distinct-string-in-an-array.py](./2053-kth-distinct-string-in-an-array.py)
- **Visual Walkthrough:** [visual.gif](./visual.gif)

## B. Understand the Problem

A **distinct** string appears **exactly once** in `arr`. Return the `k`-th distinct string in the order it appears in `arr`, or `""` if fewer than `k` distinct strings exist.

## C. Examples

- **Example 1:** `arr = ["d","b","c","b","c","a"], k = 2` → **`"a"`** (distinct strings in order: `"d"`, `"a"`).
- **Example 2:** `arr = ["aaa","aa","a"], k = 1` → **`"aaa"`**.
- **Example 3:** `arr = ["a","b","a"], k = 3` → **`""`**.

## D. Brute Force Approach

For each string `arr[i]`, scan the whole array to count its occurrences, decrementing `k` when count is `1`.

- **Time Complexity:** `O(n^2 * L)`.
- **Space Complexity:** `O(1)`.

## E. Optimized Approach

Use a **two-pass frequency map**:
1. Pass 1: count occurrences of every string in `freq`.
2. Pass 2: iterate over **`arr`** (guaranteeing original order even in unordered hash maps like C++ `unordered_map`), decrement `k` when `freq[s] == 1`, and return `s` immediately when `k == 0`.
3. If the loop ends, return `""`.

## F. Step-by-Step Dry Run

`arr = ["d","b","c","b","c","a"], k = 2` → `freq = {"d":1, "b":2, "c":2, "a":1}`:

| String `s` | `freq[s]` | Action | `k` |
| :---: | :---: | :--- | :---: |
| `"d"` | `1` | 1st distinct | `1` |
| `"b","c","b","c"` | `2` | Skip duplicates | `1` |
| `"a"` | `1` | **2nd distinct → return `"a"`** | **`0`** |

## G. Visual Explanation

![Warm-cream editorial rubber-stamp animation for 2053](./visual.gif)

```mermaid
flowchart LR
    A["Pass 1: Count freq[s] for each s in arr"] --> B["Pass 2: Scan arr left-to-right"]
    B --> C{"freq[s] == 1?"}
    C -- No --> B
    C -- Yes --> D["k -= 1; if k == 0 return s"]
    D --> E["Fallback: return empty string"]
```

## H. Python3 Solution

```python
class Solution:
    def kthDistinct(self, arr: List[str], k: int) -> str:
        freq = {}

        for s in arr:
            freq[s] = freq.get(s, 0) + 1

        for s in arr:
            if freq[s] == 1:
                k -= 1
                if k == 0:
                    return s

        return ""
```

- Pass 2 returns early the moment `k == 0` instead of scanning the rest of `arr`.
- Scanning `arr` works identically in languages with unordered maps (C++, Go, Java `HashMap`).

## I. Complexity Analysis

- **Time Complexity:** `O(n * L)` average — two linear passes hashing strings of length `L` (`L <= 5` here, effectively `O(n)`).
- **Space Complexity:** `O(n * L)` — stores up to `n` distinct strings in `freq`.

## J. Key Learnings

- **Main Concept:** Two-pass counting preserves input order cleanly without extra sorting.
- **Common Mistake:** Iterating over a hash map directly in languages that don't guarantee insertion order.
