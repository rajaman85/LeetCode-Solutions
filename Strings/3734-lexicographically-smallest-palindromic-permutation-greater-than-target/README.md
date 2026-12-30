# 3734. Lexicographically Smallest Palindromic Permutation Greater Than Target

## A. Problem Overview

- **Problem:** 3734. Lexicographically Smallest Palindromic Permutation Greater Than Target
- **Difficulty:** Hard
- **Topics / Patterns:** Two Pointers, String, Greedy, Enumeration
- **Language:** C++
- **LeetCode Link:** [https://leetcode.com/problems/lexicographically-smallest-palindromic-permutation-greater-than-target/](https://leetcode.com/problems/lexicographically-smallest-palindromic-permutation-greater-than-target/)
- **Solution File:** [3734-lexicographically-smallest-palindromic-permutation-greater-than-target.cpp](./3734-lexicographically-smallest-palindromic-permutation-greater-than-target.cpp)

## B. Understand the Problem

Given lowercase strings `s` and `target` of length `n` (`n <= 300`), return the **lexicographically smallest palindromic permutation of `s`** that is **strictly greater** than `target`, or `""` if none exists.

## C. Examples

- **Example 1:** `s = "baba", target = "abba"` → **`"baab"`**.
- **Example 2:** `s = "baba", target = "bbaa"` → **`""`**.
- **Example 3:** `s = "abc", target = "abb"` → **`""`** (no palindrome possible).
- **Example 4:** `s = "aac", target = "abb"` → **`"aca"`**.

## D. Brute Force Approach

Generate all palindromic permutations and pick the smallest strictly greater than `target`.

- **Time Complexity:** `O((n/2)! * n)`.
- **Space Complexity:** `O(n)`.

## E. Optimized Approach

A palindrome is completely determined by its **left half** `left` (of length `n / 2`) plus an optional unique **middle** character (when `oddCount == 1`):
1. Count `freq[26]`. If `oddCount > 1`, no palindrome exists — return `""`.
2. Let `halfFreq[i] = freq[i] / 2` and `targetHalf = target[0..halfLen-1]`.
3. First check if matching `targetHalf` completely produces a palindrome `candidate > target` (possible when the mirrored right half or middle beats `target`'s suffix!).
4. Otherwise, walk `pos` from `lastPosition` down to `0`:
   - Rebuild remaining counts after matching `targetHalf[0..pos-1]`.
   - Pick the smallest available char `c > targetHalf[pos]`.
   - Fill the rest of `left` in ascending `'a'..'z'` order, mirror it via `buildPalindrome`, and return the first `candidate > target`.

## F. Step-by-Step Dry Run

`s = "baba", target = "abba"` (`halfLen = 2`, `halfFreq = {a:1, b:1}`, `targetHalf = "ab"`):
- Full match `prefix = "ab"` → palindrome `"abba"`, not `> "abba"`.
- `pos = 1` (`targetHalf[1] = 'b'`): no `c > 'b'` in `rem = {b:1}`.
- `pos = 0` (`targetHalf[0] = 'a'`): pick `'b'`! Remaining `{a:1}` → `left = "ba"` → palindrome **`"baab"`** `> "abba"` → return **`"baab"`**.

## G. Visual Explanation

```mermaid
flowchart TD
    A["Check oddCount <= 1; build halfFreq[26]"] --> B["Try matching full targetHalf"]
    B --> C{"buildPalindrome(prefix) > target?"}
    C -- Yes --> D["Return candidate"]
    C -- No --> E["Walk pos from lastPosition down to 0"]
    E --> F["Bump targetHalf[pos] to smallest c > targetHalf[pos], sort rest"]
    F --> G{"buildPalindrome(left) > target?"}
    G -- Yes --> D
    G -- No --> E
```

## H. C++ Solution

```cpp
class Solution {
public:
    string buildPalindrome(string left, char middle, int n) {
        string right = left;
        reverse(right.begin(), right.end());

        if (n % 2)
            return left + string(1, middle) + right;

        return left + right;
    }

    string lexPalindromicPermutation(string s, string target) {
        int n = s.size();
        vector<int> freq(26, 0);

        for (char c : s)
            freq[c - 'a']++;

        int oddCount = 0;
        char middle = 0;

        for (int i = 0; i < 26; i++) {
            if (freq[i] % 2) {
                oddCount++;
                middle = 'a' + i;
            }
        }

        if (oddCount > 1)
            return "";

        vector<int> halfFreq(26);

        for (int i = 0; i < 26; i++)
            halfFreq[i] = freq[i] / 2;

        int halfLen = n / 2;
        string targetHalf = target.substr(0, halfLen);

        vector<int> remaining = halfFreq;
        string prefix = "";
        int matched = 0;

        for (int i = 0; i < halfLen; i++) {
            int x = targetHalf[i] - 'a';

            if (remaining[x] == 0)
                break;

            prefix += targetHalf[i];
            remaining[x]--;
            matched++;
        }

        if (matched == halfLen) {
            string candidate = buildPalindrome(prefix, middle, n);

            if (candidate > target)
                return candidate;
        }

        int lastPosition = matched == halfLen ? halfLen - 1 : matched;

        for (int pos = lastPosition; pos >= 0; pos--) {
            vector<int> rem = halfFreq;
            bool valid = true;

            for (int i = 0; i < pos; i++) {
                int x = targetHalf[i] - 'a';

                if (rem[x] == 0) {
                    valid = false;
                    break;
                }

                rem[x]--;
            }

            if (!valid)
                continue;

            int targetChar = targetHalf[pos] - 'a';

            for (int c = targetChar + 1; c < 26; c++) {
                if (rem[c] == 0)
                    continue;

                string left = targetHalf.substr(0, pos);
                left += char('a' + c);
                rem[c]--;

                for (int x = 0; x < 26; x++) {
                    while (rem[x] > 0) {
                        left += char('a' + x);
                        rem[x]--;
                    }
                }

                string candidate = buildPalindrome(left, middle, n);

                if (candidate > target)
                    return candidate;
            }
        }

        return "";
    }
};
```

- Checking `matched == halfLen` covers cases like `s = "aac", target = "abb"` where `left = "a"` matches `targetHalf = "a"` and the forced middle/right (`"ca" > "bb"`) wins!

## I. Complexity Analysis

- **Time Complexity:** `O(n^2)` — up to `n / 2` pivot positions, each building a string of length `n`.
- **Space Complexity:** `O(n)`.

## J. Key Learnings

- **Main Concept:** Reducing palindrome construction to the left half turns a hard constraint problem into `3720`'s greedy pivot-bump pattern.
- **Common Mistake:** Skipping the full-match check on `targetHalf` (breaks Example 4: `s = "aac", target = "abb"`).
