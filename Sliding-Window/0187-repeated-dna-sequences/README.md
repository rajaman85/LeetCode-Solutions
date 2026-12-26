# 187. Repeated DNA Sequences

## A. Problem Overview

- **Problem #:** 187
- **Title:** Repeated DNA Sequences
- **Difficulty:** Medium
- **Topics & Patterns:** Hash Table, String, Bit Manipulation, Sliding Window, Rolling Hash
- **LeetCode URL:** https://leetcode.com/problems/repeated-dna-sequences/
- **C++ Solution:** [0187-repeated-dna-sequences.cpp](./0187-repeated-dna-sequences.cpp)

## B. Understand the Problem

- **What is given?** A DNA string `s` containing only the characters `'A'`, `'C'`, `'G'`, and `'T'`.
- **What do we need to find?** Every **10-letter-long substring** that appears **more than once** in `s`.
- **Conditions:**
  - Each repeated 10-letter sequence should appear **only once** in the output (even if it occurs 3+ times, like Example 2).
  - Output can be returned in any order.
  - Overlapping occurrences count as distinct positions (e.g., `"AAAAAAAAAAAAA"` contains `"AAAAAAAAAA"` at indices `0, 1, 2, 3`).
- **Expected output:** A `vector<string>` of unique repeated 10-letter substrings.

**Constraints:**

- `1 <= s.length <= 10^(5)`
- `s[i]` is either `'A'`, `'C'`, `'G'`, or `'T'`.

## C. Examples

### Example 1

- **Input:** `s = "AAAAACCCCCAAAAACCCCCCAAAAAGGGTTT"`
- **Output:** `["AAAAACCCCC","CCCCCAAAAA"]`
- **Explanation:** `"AAAAACCCCC"` appears at indices `0` and `10`. `"CCCCCAAAAA"` appears at indices `5` and `16`.

### Example 2

- **Input:** `s = "AAAAAAAAAAAAA"`
- **Output:** `["AAAAAAAAAA"]`
- **Explanation:** `"AAAAAAAAAA"` appears four times (indices `0, 1, 2, 3`), so it is included once in the output.

## D. Brute Force Approach

For every starting index `i` from `0` to `n - 10`, compare `s.substr(i, 10)` against every later starting index `j > i`:

- **Time Complexity:** `O(n^2)` (with constant factor `10` per string compare).
- **Space Complexity:** `O(1)` auxiliary (or a set to deduplicate answers).
- **Why optimization is needed:** For `n = 10^5`, `O(n^2) ≈ 5 * 10^9` substring comparisons triggers TLE.

## E. Optimized Approach

**Main Observation (Fixed-Length 10 Sliding Window + Two Hash Sets):**

Slide a fixed window of length `10` across `s` (starting index `i` from `0` while `i + 10 <= s.size()`). Track two `unordered_set<string>` sets:

- `seen`: every 10-letter substring encountered **at least once**.
- `added`: every 10-letter substring **already pushed** to `ans` (prevents duplicates when a sequence appears 3 or more times).

For each window `temp = s.substr(i, 10)`:
- If `temp` is already in `seen`:
  - If `temp` is **not** yet in `added`, push it to `ans` and insert into `added`.
- Otherwise, insert `temp` into `seen`.

**Data Structures Used:** Two `unordered_set<string>` (`seen`, `added`) and `vector<string> ans`.

**Rolling-Hash Alternative Note:** Because DNA has only **4 letters** (`A, C, G, T`), each letter fits in **2 bits**, so an entire 10-letter window fits inside a single **20-bit integer** (`0 .. 2^20 - 1`). Using a 20-bit rolling bitmask avoids all `O(n)` string allocations and shrinks memory and runtime dramatically, while keeping the same asymptotic `O(n)` time complexity.

## F. Step-by-Step Dry Run

Trace key steps on **Example 1**: `s = "AAAAACCCCCAAAAACCCCCCAAAAAGGGTTT"` (`length = 32`).

| `i` | `temp = s.substr(i, 10)` | In `seen`? | In `added`? | Action |
| :---: | :--- | :---: | :---: | :--- |
| 0 | `"AAAAACCCCC"` | No | — | Insert into `seen` |
| 1–4 | `"AAAACCCCCA"`, ..., `"ACCCCCAAAA"` | No | — | Insert into `seen` |
| 5 | `"CCCCCAAAAA"` | No | — | Insert into `seen` |
| 6–9 | `"CCCCAAAAAC"`, ..., `"CAAAAACCCC"` | No | — | Insert into `seen` |
| **10** | **`"AAAAACCCCC"`** | **Yes** | No | Push to `ans`, insert into `added` |
| 11–15 | `"AAAACCCCCC"`, ..., `"CCCCCCAAAA"` | No | — | Insert into `seen` |
| **16** | **`"CCCCCAAAAA"`** | **Yes** | No | Push to `ans`, insert into `added` |
| 17–22 | `"CCCCAAAAAG"`, ..., `"AAAAGGGTTT"` | No | — | Insert into `seen` |

Final returned value: **`["AAAAACCCCC", "CCCCCAAAAA"]`**.

*(Note on Example 2 `"AAAAAAAAAAAAA"`: at `i=0`, inserted into `seen`; at `i=1`, pushed to `ans` and inserted into `added`; at `i=2, 3`, skipped because already in `added`.)*

## G. Visual Explanation

```mermaid
flowchart TD
    A["seen = {}, added = {}, ans = []"] --> B["Loop i = 0 while i + 10 <= s.size()"]
    B --> C["temp = s.substr(i, 10)"]
    C --> D{"temp in seen?"}
    D -- "No" --> E["seen.insert(temp)"]
    D -- "Yes" --> F{"temp in added?"}
    F -- "No" --> G["ans.push_back(temp), added.insert(temp)"]
    F -- "Yes" --> H["Skip (already recorded)"]
    E --> B
    G --> B
    H --> B
    B -- "Done" --> I["Return ans"]
```

A single linear scan checks every 10-character window exactly once and uses `added` to guarantee uniqueness even for overlapping repeats.

## H. C++ Solution

```cpp
/*
 * Problem: 187. Repeated DNA Sequences
 * Difficulty: Medium
 * Primary Topic: Sliding Window
 * Approach: Fixed-length 10 substring scan with seen/added hash sets
 * Time Complexity: O(n)
 * Space Complexity: O(n)
 * Link: https://leetcode.com/problems/repeated-dna-sequences/
 */

class Solution {
public:
    vector<string> findRepeatedDnaSequences(string s) {
        unordered_set<string> seen, added;
        vector<string> ans;

        for (int i = 0; i + 10 <= s.size(); i++) {
            string temp = s.substr(i, 10);

            if (seen.count(temp)) {
                if (!added.count(temp)) {
                    ans.push_back(temp);
                    added.insert(temp);
                }
            } else {
                seen.insert(temp);
            }
        }

        return ans;
    }
};
```

**Key Lines Explained:**

- `for (int i = 0; i + 10 <= s.size(); i++)` — avoids unsigned integer underflow! If you wrote `i <= s.size() - 10` when `s.size() < 10`, `size_t` subtraction would wrap around to a gigantic number and crash. Writing `i + 10 <= s.size()` safely skips the loop whenever `s.size() < 10`.
- `string temp = s.substr(i, 10);` — extracts the fixed 10-character window.
- `seen` + `added` — cleanly tracks the three states: seen 0 times, seen 1 time, seen 2+ times (already emitted).

## I. Complexity Analysis

- **Time Complexity:** `O(n)` average
  - There are at most `n - 9` windows. Because the window length `10` is a **constant**, extracting and hashing each 10-letter substring takes `O(1)` time (constant factor ~10).
- **Space Complexity:** `O(n)`
  - `seen` stores up to `n - 9` substrings of constant length `10` (and `added` holds a subset of them).

## J. Key Learnings

- **Main DSA Concept:** Fixed-size sliding window combined with hash-set deduplication.
- **Key Observation:** Writing loop conditions as `i + k <= s.size()` avoids dangerous `size_t` underflow when `s.size() < k`.
- **Common Mistakes:**
  - Writing `i <= s.size() - 10` (unsigned underflow on short strings with length `< 10`!).
  - Pushing to `ans` every time `seen.count(temp)` is true without an `added` guard (fails Example 2 by emitting duplicates).
  - Skipping ahead by `10` (`i += 10`) instead of `1` (`i++`) — misses overlapping repeated sequences!
- **When to Reuse This Pattern:** Detecting duplicate fixed-length substrings/chunks; upgrade to a rolling hash / bitmask when the alphabet is tiny or `k` is large.
- **Similar Problems:**
  - *Longest Duplicate Substring* (Hard — variable length + binary search + rolling hash)
  - *Check If a String Contains All Binary Codes of Size K* (Medium)
