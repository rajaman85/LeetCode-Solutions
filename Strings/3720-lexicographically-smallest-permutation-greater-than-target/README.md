# 3720. Lexicographically Smallest Permutation Greater Than Target

## A. Problem Overview

- **Problem:** 3720. Lexicographically Smallest Permutation Greater Than Target
- **Difficulty:** Medium
- **Topics / Patterns:** Hash Table, String, Greedy, Counting
- **Language:** C++
- **LeetCode Link:** [https://leetcode.com/problems/lexicographically-smallest-permutation-greater-than-target/](https://leetcode.com/problems/lexicographically-smallest-permutation-greater-than-target/)
- **Solution File:** [3720-lexicographically-smallest-permutation-greater-than-target.cpp](./3720-lexicographically-smallest-permutation-greater-than-target.cpp)

## B. Understand the Problem

Given two lowercase strings `s` and `target` of equal length `n`, return the **lexicographically smallest permutation of `s`** that is **strictly greater** than `target` (or `""` if none exists).

## C. Examples

- **Example 1:** `s = "abc", target = "bba"` → **`"bca"`**.
- **Example 2:** `s = "leet", target = "code"` → **`"eelt"`**.

## D. Brute Force Approach

Generate all permutations using `next_permutation` and return the first `> target`.

- **Time Complexity:** `O(n! * n)`.
- **Space Complexity:** `O(n)`.

## E. Optimized Approach

To be the *smallest* string strictly greater than `target`, we want the **longest possible matching prefix** with `target`, bump the next position to the **smallest available strictly larger character**, and sort all remaining characters ascending!

1. Count characters of `s` in `cnt[26]`.
2. Greedily match `target[0..i-1]` while `cnt[target[i] - 'a'] > 0`.
3. Walk `j` backward from `i` down to `0`:
   - If `j < n`, look for the smallest character `c > target[j]` with `cnt[c] > 0`.
   - When found: append `target[0..j-1]`, then `c`, then all remaining letters in sorted `'a'..'z'` order and return immediately!
   - Otherwise, backtrack by restoring `cnt[target[j - 1] - 'a']++`.

## F. Step-by-Step Dry Run

`s = "abc", target = "bba"`:
- `cnt = {a:1, b:1, c:1}`.
- Match `target[0] = 'b'` → `i = 1`, `cnt = {a:1, c:1}`. Cannot match `target[1] = 'b'`.
- At `j = 1`, smallest `c > 'b'` with `cnt[c] > 0` is `'c'`!
- Prefix `"b"` + `'c'` + sorted remainder `"a"` → **`"bca"`**.

## G. Visual Explanation

```mermaid
flowchart TD
    A["Count s chars in cnt[26]"] --> B["Match longest prefix target[0..i-1]"]
    B --> C["Walk j from i down to 0"]
    C --> D{"Any remaining char c > target[j]?"}
    D -- Yes --> E["target[0..j-1] + c + sorted remaining chars"]
    D -- No --> F["Restore cnt[target[j-1]] and continue"]
    F --> C
```

## H. C++ Solution

```cpp
class Solution {
public:
    string lexGreaterPermutation(string s, string target) {
        vector<int> cnt(26, 0);

        for (char c : s)
            cnt[c - 'a']++;

        string quinorath = s;

        int n = s.size();
        int i = 0;

        while (i < n && cnt[target[i] - 'a'] > 0) {
            cnt[target[i] - 'a']--;
            i++;
        }

        for (int j = i; j >= 0; j--) {
            if (j < n) {
                for (int c = target[j] - 'a' + 1; c < 26; c++) {
                    if (cnt[c] > 0) {
                        cnt[c]--;

                        string ans = target.substr(0, j);
                        ans += char('a' + c);

                        for (int k = 0; k < 26; k++) {
                            ans += string(cnt[k], char('a' + k));
                        }

                        return ans;
                    }
                }
            }

            if (j > 0)
                cnt[target[j - 1] - 'a']++;
        }

        return "";
    }
};
```

- When `i == n` (`s` is an anagram of `target`), starting at `j = n` skips the inner loop and immediately restores `target[n - 1]` so it strictly exceeds `target`.

## I. Complexity Analysis

- **Time Complexity:** `O(26 * n)` — linear in `n` with a constant alphabet scan.
- **Space Complexity:** `O(1)` extra space (excluding the returned string of length `n`).

## J. Key Learnings

- **Main Concept:** Classic "longest common prefix + smallest greater pivot + sorted suffix" greedy template (same core idea as `next_permutation`).
- **Common Mistake:** Forgetting to handle `i == n` when `target` itself is a permutation of `s`.
