# 451. Sort Characters By Frequency

## A. Problem Overview

- **Problem Number:** 451
- **Title:** Sort Characters By Frequency
- **Difficulty:** Medium
- **Topics & Patterns:** Hash Table, String, Sorting, Heap (Priority Queue), Bucket Sort, Counting
- **LeetCode URL:** [https://leetcode.com/problems/sort-characters-by-frequency/](https://leetcode.com/problems/sort-characters-by-frequency/)
- **C++ Solution:** [./0451-sort-characters-by-frequency.cpp](./0451-sort-characters-by-frequency.cpp)

## B. Understand the Problem

- **What is given?** A string `s` consisting of uppercase/lowercase English letters and digits.
- **What do we need to find?** A new string containing the same characters as `s`, sorted in **decreasing order of frequency**.
- **Important conditions:**
  - Case-sensitive: `'A'` and `'a'` are distinct characters.
  - Identical characters must appear grouped together (e.g., `"cacaca"` is invalid when `'c'` and `'a'` each appear 3 times; `"cccaaa"` or `"aaaccc"` is valid).
  - If multiple valid orderings exist, return any of them.
- **Expected output:** The rearranged `string`.

## C. Examples

**Example 1:**

- **Input:** `s = "tree"`
- **Output:** `"eert"`
- **Explanation:** `'e'` appears twice while `'r'` and `'t'` both appear once. So `'e'` must appear before both `'r'` and `'t'`. Therefore `"eetr"` is also a valid answer.

**Example 2:**

- **Input:** `s = "cccaaa"`
- **Output:** `"aaaccc"`
- **Explanation:** Both `'c'` and `'a'` appear three times, so both `"cccaaa"` and `"aaaccc"` are valid answers. Note that `"cacaca"` is incorrect, as the same characters must be together.

**Example 3:**

- **Input:** `s = "Aabb"`
- **Output:** `"bbAa"`
- **Explanation:** `"bbaA"` is also a valid answer, but `"Aabb"` is incorrect. Note that `'A'` and `'a'` are treated as two different characters.

**Constraints:**

- `1 <= s.length <= 5 * 10^(5)`
- `s` consists of uppercase and lowercase English letters and digits.

## D. Brute Force Approach

1. Count the frequency of each character in a map.
2. Sort the original string `s` with a custom comparator that compares `freq[a] > freq[b]`, breaking ties by character value `a > b` (so equal characters stay grouped together).

- **Time Complexity:** `O(n log n)` because sorting operates on all `n` characters.
- **Space Complexity:** `O(k)` for the frequency map (plus sorting stack), where `k` is the number of distinct characters.
- **Why optimize?** Sorting every character individually does redundant comparisons on duplicates. Grouping by character first reduces the sorting work from `n` items down to only `k` distinct characters (at most 62 here!).

## E. Optimized Approach

The submitted solution uses a **character frequency map + max-heap**.

- **Main observation:** First compress the string into `(frequency, char)` pairs — one per unique character. Popping from a max-heap naturally yields characters from highest frequency to lowest. For each popped pair, append `frequency` copies of `char` at once so identical characters automatically stay grouped together.
- **Data structures:**
  - `unordered_map<char, int> freq` to count occurrences of each character in `O(1)` average time.
  - `priority_queue<pair<int, char>> pq` (default max-heap in C++) storing `{count, char}`.
- **Alternative optimization:** Because the maximum possible frequency is `n`, **Bucket Sort** (`vector<string> buckets(n + 1)`) avoids the `log k` heap factor completely and achieves strict `O(n)` time even for arbitrary alphabets. For this problem's alphabet (62 alphanumeric chars), `k log k` is tiny and practically constant, so the max-heap is very fast and clean.

## F. Step-by-Step Dry Run

Trace on Example 1: `s = "tree"`.

**Phase 1: Build frequency map `freq`**

| Index | `c = s[i]` | `freq` after update |
|------:|------------|---------------------|
| 0 | `'t'` | `{'t': 1}` |
| 1 | `'r'` | `{'t': 1, 'r': 1}` |
| 2 | `'e'` | `{'t': 1, 'r': 1, 'e': 1}` |
| 3 | `'e'` | `{'t': 1, 'r': 1, 'e': 2}` |

**Phase 2: Push `{count, char}` into max-heap `pq`**

Heap contents (highest pair first): `[{2, 'e'}, {1, 't'}, {1, 'r'}]` (note C++ breaks ties on equal counts by larger ASCII char, so `'t'` (116) comes before `'r'` (114)).

**Phase 3: Pop and rebuild `ans`**

| Step | Popped `{count, ch}` | Appended `string(count, ch)` | `ans` | Remaining `pq` |
|-----:|----------------------|------------------------------|-------|----------------|
| 1 | `{2, 'e'}` | `"ee"` | `"ee"` | `[{1, 't'}, {1, 'r'}]` |
| 2 | `{1, 't'}` | `"t"` | `"eet"` | `[{1, 'r'}]` |
| 3 | `{1, 'r'}` | `"r"` | `"eetr"` | `[]` |

Returned string: `"eetr"` (valid output, explicitly noted in Example 1 alongside `"eert"`).

## G. Visual Explanation

```mermaid
flowchart TD
    A["Input: string s"] --> B["Count each char in unordered_map freq"]
    B --> C["Push (count, char) into max-heap pq"]
    C --> D{"pq not empty?"}
    D -- "Yes" --> E["Pop highest-frequency pair p = (count, char)"]
    E --> F["Append string(p.first, p.second) to ans"]
    F --> D
    D -- "No" --> G["Return ans"]
```

By aggregating frequencies first, the heap only ever stores unique characters (`k`), and rebuilding in blocks guarantees identical characters stay adjacent.

## H. C++ Solution

```cpp
/*
 * Problem: 451. Sort Characters By Frequency
 * Difficulty: Medium
 * Primary Topic: Heap and Priority Queue
 * Approach: Character frequency map with max-heap ordering
 * Time Complexity: O(n + k log k)
 * Space Complexity: O(n)
 * Link: https://leetcode.com/problems/sort-characters-by-frequency/
 */

class Solution {
public:
    string frequencySort(string s) {
        unordered_map<char, int> freq;

        for (char c : s) {
            freq[c]++;
        }

        priority_queue<pair<int, char>> pq;

        for (auto it : freq) {
            pq.push({it.second, it.first});
        }

        string ans;

        while (!pq.empty()) {
            auto p = pq.top();
            pq.pop();

            ans += string(p.first, p.second);
        }

        return ans;
    }
};
```

**Code Walkthrough:**

- The first loop tallies character counts inside `freq` (handling uppercase, lowercase, and digits distinctly).
- `priority_queue<pair<int, char>>` is a **max-heap** ordered by the first element of each pair (`it.second`, the frequency).
- The `while` loop pops the most frequent remaining character and constructs `string(p.first, p.second)` to append all occurrences together. (Using `ans.append(p.first, p.second)` avoids creating a temporary string object, though performance is nearly identical in practice.)

## I. Complexity Analysis

- **Time Complexity:** `O(n + k log k)`
  - Counting characters in `s` takes `O(n)`.
  - Pushing and popping `k` distinct characters takes `O(k log k)`.
  - Appending all characters into `ans` totals `n` characters, taking `O(n)`.
  - Since `s` only contains alphanumeric characters (`k <= 62`), `k log k` is bounded by a small constant, making the runtime effectively `O(n)`.
- **Space Complexity:** `O(n)`
  - `freq` and `pq` take `O(k)` space (`O(1)` for fixed 62-char alphabet).
  - The output string `ans` requires `O(n)` space.

## J. Key Learnings

- **Main DSA Concept:** Frequency counting combined with a **max-heap** for descending-frequency ordering.
- **Key Observation:** Compressing duplicate characters into `(frequency, char)` pairs eliminates redundant comparisons and ensures equal characters are grouped automatically during reconstruction.
- **Common Mistakes:**
  - Sorting characters only by `freq[a] > freq[b]` without a tie-breaker, which can scatter equal-frequency characters like `"cacaca"`.
  - Using a fixed size-26 array when the input includes uppercase letters and digits.
- **When to Reuse This Pattern:** Whenever output must be ordered by group frequency and elements with the same key must stay contiguous.
- **Similar Problems:**
  - [Top K Frequent Elements](https://leetcode.com/problems/top-k-frequent-elements/) (Medium)
  - [First Unique Character in a String](https://leetcode.com/problems/first-unique-character-in-a-string/) (Easy)
  - [Sort Array by Increasing Frequency](https://leetcode.com/problems/sort-array-by-increasing-frequency/) (Easy)
  - [Percentage of Letter in String](https://leetcode.com/problems/percentage-of-letter-in-string/) (Easy)
