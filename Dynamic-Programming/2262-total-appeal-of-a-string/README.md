# 2262. Total Appeal of A String

## A. Problem Overview

| Field | Details |
| :--- | :--- |
| **Problem #** | 2262 |
| **Title** | Total Appeal of A String |
| **Difficulty** | Hard |
| **Topics & Patterns** | Hash Table, String, Dynamic Programming, Contribution Technique |
| **LeetCode URL** | [Total Appeal of A String](https://leetcode.com/problems/total-appeal-of-a-string/) |
| **C++ Solution** | [2262-total-appeal-of-a-string.cpp](./2262-total-appeal-of-a-string.cpp) |

---

## B. Understand the Problem

- **What is given?** A string `s` of lowercase English letters (`1 <= s.length <= 10^5`).
- **What to find?** The **sum of the appeal** of every contiguous substring of `s`.
  - The **appeal** of a string is the number of **distinct characters** it contains.
- **Conditions:**
  - Substrings must be contiguous.
  - Duplicate substrings occurring at different positions are each counted separately.
- **Expected output:** A 64-bit integer (`long long`) representing the total appeal sum.

---

## C. Examples

### Example 1
```text
Input: s = "abbca"
Output: 28
Explanation: The following are the substrings of "abbca":
- Substrings of length 1: "a", "b", "b", "c", "a" have an appeal of 1, 1, 1, 1, and 1 respectively. The sum is 5.
- Substrings of length 2: "ab", "bb", "bc", "ca" have an appeal of 2, 1, 2, and 2 respectively. The sum is 7.
- Substrings of length 3: "abb", "bbc", "bca" have an appeal of 2, 2, and 3 respectively. The sum is 7.
- Substrings of length 4: "abbc", "bbca" have an appeal of 3 and 3 respectively. The sum is 6.
- Substrings of length 5: "abbca" has an appeal of 3. The sum is 3.
The total sum is 5 + 7 + 7 + 6 + 3 = 28.
```

### Example 2
```text
Input: s = "code"
Output: 20
Explanation: The following are the substrings of "code":
- Substrings of length 1: "c", "o", "d", "e" have an appeal of 1, 1, 1, and 1 respectively. The sum is 4.
- Substrings of length 2: "co", "od", "de" have an appeal of 2, 2, and 2 respectively. The sum is 6.
- Substrings of length 3: "cod", "ode" have an appeal of 3 and 3 respectively. The sum is 6.
- Substrings of length 4: "code" has an appeal of 4. The sum is 4.
The total sum is 4 + 6 + 6 + 4 = 20.
```

### Constraints
- `1 <= s.length <= 10^5`
- `s` consists of lowercase English letters.

---

## D. Brute Force Approach

1. Enumerate every substring `s[l..r]` ($0 \le l \le r < n$).
2. Maintain a 26-bit mask or boolean array while expanding `r` to count distinct characters in `s[l..r]`.
3. Add that distinct count to `ans`.

- **Time Complexity:** $O(n^2)$
- **Space Complexity:** $O(1)$
- **Why optimization is needed:** For `n = 10^5`, $n^2 = 10^{10}$ iterations will time out immediately. We need an $O(n)$ incremental formula!

---

## E. Optimized Approach

- **Main Observation (Incremental Contribution DP):**
  Define `curr` as the **sum of appeals of all substrings ending at index `i`**.
  When we move from index `i - 1` to `i` and append character `c = s[i]`:
  - Every substring ending at `i - 1` gets extended to end at `i`, plus the new length-1 substring `s[i..i]`.
  - Which of those substrings gain **+1** to their distinct character count?
    **Exactly the substrings that do NOT already contain `c`!**
  - If `last[c]` is the most recent index where `c` appeared before `i` (or `-1` if `c` has never appeared), the valid starting indices `l` are:
    `last[c] + 1, last[c] + 2, ..., i`
  - How many starting indices is that? Exactly **`i - last[c]`**!
  - Therefore:
    `curr = curr + (i - last[c])`
    `ans += curr`
    `last[c] = i`
- **Data Structures:** A fixed-size vector `last(26, -1)` and two `long long` scalars (`curr` and `ans`).
- **Beginner Intuition:** Instead of checking every substring, ask: *"When I add `s[i]` to the end, how many substrings ending here see `s[i]` for the very first time?"* Every substring starting strictly after the previous occurrence of `s[i]` gets a brand-new distinct letter!
- **Why `long long` matters:** For `n = 10^5`, the answer can reach well over $10^{10}$, overflowing a 32-bit signed `int` (`~2.14 * 10^9`).

---

## F. Step-by-Step Dry Run

Trace on **Example 1**: `s = "abbca"`.
Initialize `last = [-1, ..., -1]`, `curr = 0`, `ans = 0`.

| `i` | `s[i]` | `last[s[i]]` (before) | New gain `i - last[c]` | `curr` (sum ending at `i`) | Substrings ending at `i` (appeals) | `ans` | Updated `last[s[i]]` |
| :---: | :---: | :---: | :---: | :---: | :--- | :---: | :---: |
| 0 | `'a'` | `-1` | `0 - (-1) = 1` | `1` | `"a"`(1) | `1` | `last['a'] = 0` |
| 1 | `'b'` | `-1` | `1 - (-1) = 2` | `3` | `"ab"`(2), `"b"`(1) | `4` | `last['b'] = 1` |
| 2 | `'b'` | `1` | `2 - 1 = 1` | `4` | `"abb"`(2), `"bb"`(1), `"b"`(1) | `8` | `last['b'] = 2` |
| 3 | `'c'` | `-1` | `3 - (-1) = 4` | `8` | `"abbc"`(3), `"bbc"`(2), `"bc"`(2), `"c"`(1) | `16` | `last['c'] = 3` |
| 4 | `'a'` | `0` | `4 - 0 = 4` | `12` | `"abbca"`(3), `"bbca"`(3), `"bca"`(3), `"ca"`(2), `"a"`(1) | **`28`** | `last['a'] = 4` |

Notice how `curr` at every row matches the exact sum of appeals of substrings ending at `i`: `1 + 3 + 4 + 8 + 12 = 28`!

---

## G. Visual Explanation

```mermaid
flowchart TD
    A["Init last[0..25] = -1, curr = 0, ans = 0"] --> B["Loop i from 0 to s.size() - 1"]
    B --> C["c = s[i] - 'a'"]
    C --> D["curr += i - last[c]"]
    D --> E["ans += curr"]
    E --> F["last[c] = i"]
    F --> B
    B -->|"done"| G["Return ans"]
```

**Walkthrough:** At each index `i`, only substrings starting in `(last[c], i]` gain a new distinct letter from `s[i]`. Adding that count to `curr` keeps the exact total appeal of all substrings ending at `i` in $O(1)$ time.

---

## H. C++ Solution

```cpp
/*
 * Problem: 2262. Total Appeal of A String
 * Difficulty: Hard
 * Primary Topic: Dynamic Programming
 * Approach: Incremental contribution DP tracking last index of each letter
 * Time Complexity: O(n)
 * Space Complexity: O(1)
 * Link: https://leetcode.com/problems/total-appeal-of-a-string/
 */

class Solution {
public:
    long long appealSum(string s) {
        vector<int> last(26, -1);

        long long curr = 0;
        long long ans = 0;

        for (int i = 0; i < s.size(); i++) {
            int c = s[i] - 'a';

            curr += i - last[c];
            ans += curr;

            last[c] = i;
        }

        return ans;
    }
};
```

### Code Breakdown
- **`vector<int> last(26, -1);`** — Stores the most recent index of each lowercase letter `'a'`–`'z'`. Starting at `-1` automatically gives `i - (-1) = i + 1` for a character's first appearance.
- **`curr += i - last[c];`** — Updates the total appeal of all substrings ending at index `i`.
- **`ans += curr;`** — Accumulates the running sum into the final answer.
- **`last[c] = i;`** — Records the current occurrence after computing the gain.

---

## I. Complexity Analysis

- **Time Complexity: $O(n)$**
  A single linear pass over the string performs constant work per character.
- **Space Complexity: $O(1)$**
  Uses a fixed array of 26 integers and two scalar counters, independent of input length `n`.

---

## J. Key Learnings

- **Main DSA Concept:** Incremental Substring DP / Contribution Technique.
- **Key Observation:** Updating `curr += i - last[c]` neatly turns an $O(n^2)$ substring aggregation into a 5-line $O(n)$ loop.
- **Common Mistakes:**
  - Using `int` instead of `long long` for `curr` or `ans` (overflows for large `n`).
  - Initializing `last` to `0` instead of `-1` (misses substrings starting at index `0`).
  - Forgetting to update `last[c] = i` *after* computing `i - last[c]`.
- **When to Reuse This Pattern:** Anytime a problem sums a distinctness or "first occurrence" metric across all subarrays/substrings (compare with LeetCode 828, which counts *unique* rather than *distinct* characters using both `last` and `prevLast`!).
- **Similar Problems:**
  - [Count Unique Characters of All Substrings of a Given String](https://leetcode.com/problems/count-unique-characters-of-all-substrings-of-a-given-string/) (Hard)
  - [Count Vowel Substrings of a String](https://leetcode.com/problems/count-vowel-substrings-of-a-string/) (Easy)
  - [Vowels of All Substrings](https://leetcode.com/problems/vowels-of-all-substrings/) (Medium)
  - [Find the Median of the Uniqueness Array](https://leetcode.com/problems/find-the-median-of-the-uniqueness-array/) (Hard)
