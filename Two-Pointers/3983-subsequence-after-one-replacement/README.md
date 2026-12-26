# 3983. Subsequence After One Replacement

## A. Problem Overview

- **Problem #:** 3983
- **Title:** Subsequence After One Replacement
- **Difficulty:** Medium
- **Topics & Patterns:** Two Pointers, String, Prefix/Suffix Greedy
- **LeetCode URL:** https://leetcode.com/problems/subsequence-after-one-replacement/
- **C++ Solution:** [3983-subsequence-after-one-replacement.cpp](./3983-subsequence-after-one-replacement.cpp)

## B. Understand the Problem

- **What is given?** Two lowercase English strings `s` and `t`.
- **What do we need to find?** Whether `s` can become a **subsequence** of `t` after replacing **at most one** character of `s` with any lowercase English letter.
- **Conditions:**
  - A subsequence keeps characters in order (not necessarily contiguous).
  - You can replace 0 or 1 character at any index `i` of `s`.
- **Expected output:** `true` if possible, otherwise `false`.

**Constraints:**

- `1 <= s.length, t.length <= 10^(5)`
- `s` and `t` consist only of lowercase English letters.

## C. Examples

### Example 1

- **Input:** `s = "cat", t = "chat"`
- **Output:** `true`
- **Explanation:**
  - Replace `s[1]` from `'a'` to `'h'`. The resulting string is `"cht"`.
  - `"cht"` is a subsequence of `"chat"` because we can match `'c'`, `'h'`, and `'t'` in order.

### Example 2

- **Input:** `s = "plane", t = "apple"`
- **Output:** `false`
- **Explanation:**
  - The characters `'p'`, `'l'`, and `'e'` can be matched in `t`, but the remaining characters cannot be matched while preserving the required order.
  - Even after replacing any one character in `s`, it is impossible to make `s` a subsequence of `t`.

## D. Brute Force Approach

Try every possible index `i` in `s` (`0 <= i < n`) and every replacement letter `'a'..'z'`, then run a standard `O(n + m)` subsequence check against `t`:

- **Time Complexity:** `O(26 * n * (n + m))` (or `O(n * (n + m))` if treating `s[i]` as a wildcard character).
- **Space Complexity:** `O(1)`.
- **Why optimization is needed:** With `n, m <= 10^5`, even `O(n * m) = 10^10` times out instantly.

## E. Optimized Approach

**Main Observation (Prefix + Suffix Greedy Subsequence Matching):**

If we decide to replace (treat as a **wildcard**) the character at index `i` in `s`, then `s` can be matched as a subsequence of `t` if and only if we can split `t` around some single position `p` such that:

1. The **prefix** `s[0 .. i - 1]` matches greedily as far **left** as possible inside `t[0 .. p - 1]`.
2. The wildcard `s[i]` matches `t[p]` (any character works!).
3. The **suffix** `s[i + 1 .. n - 1]` matches greedily as far **right** as possible inside `t[p + 1 .. m - 1]`.

Precompute two arrays of size `n + 1` initialized to `-1`:

- **`left[k]`**: The **earliest index in `t` strictly after** matching prefix `s[0 .. k - 1]` (i.e., the next available position in `t`). Base case: `left[0] = 0`.
- **`right[k]`**: The **latest index in `t` where `s[k]` starts** when matching suffix `s[k .. n - 1]` greedily from the right (so `s[k .. n - 1]` fits inside `t[right[k] .. m - 1]`). Base case: `right[n] = m`.

Now, for index `i` (`0 <= i < n`), there exists at least one position `p` in `t` for the replaced character `s[i]` if and only if:

```text
left[i] != -1  &&  right[i + 1] != -1  &&  left[i] < right[i + 1]
```

*(Because `left[i] <= p < right[i + 1]` has an integer solution `p` precisely when `left[i] < right[i + 1]`!)*

**What if 0 replacements are needed?** Since `n >= 1`, if `s` is already a subsequence of `t`, you can trivially replace any character `s[i]` with itself — so `left[i] < right[i + 1]` is automatically true for every `i`.

**Data Structures Used:** Two `vector<int>` arrays `left` and `right` of length `n + 1`.

## F. Step-by-Step Dry Run

### Trace 1 — Example 1: `s = "cat"` (`n = 3`), `t = "chat"` (`m = 4`)

**Forward pass (`left`):** Start `left[0] = 0, j = 0`.
- `i = 0 ('c')`: matches `t[0] = 'c'` -> `left[1] = 1, j = 1`
- `i = 1 ('a')`: skips `t[1] = 'h'`, matches `t[2] = 'a'` -> `left[2] = 3, j = 3`
- `i = 2 ('t')`: matches `t[3] = 't'` -> `left[3] = 4, j = 4`
- Result: `left = [0, 1, 3, 4]`

**Backward pass (`right`):** Start `right[3] = 4, j = 3`.
- `i = 2 ('t')`: matches `t[3] = 't'` -> `right[2] = 3, j = 2`
- `i = 1 ('a')`: matches `t[2] = 'a'` -> `right[1] = 2, j = 1`
- `i = 0 ('c')`: skips `t[1] = 'h'`, matches `t[0] = 'c'` -> `right[0] = 0, j = -1`
- Result: `right = [0, 2, 3, 4]`

**Check wildcard index `i`:**

| `i` | `left[i]` | `right[i + 1]` | `left[i] < right[i + 1]`? | Meaning |
| :---: | :---: | :---: | :---: | :--- |
| 0 | 0 | 2 | **Yes** (`0 < 2`) | Match `t[0]` (or `t[1]`) for `s[0]`, `"at"` at `t[2..3]` -> return **`true`** |

*(Notice `i = 1` also works: `left[1] = 1 < right[2] = 3`, matching `'c'` at `t[0]`, wildcard `'h'` at `t[1]`, and `'t'` at `t[3]`.)*

### Trace 2 — Example 2: `s = "plane"` (`n = 5`), `t = "apple"` (`m = 5`)

- Forward pass: matches `'p'` at `t[1]` (`left[1]=2`), `'l'` at `t[3]` (`left[2]=4`), fails on `'a'` -> `left = [0, 2, 4, -1, -1, -1]`.
- Backward pass: matches `'e'` at `t[4]` (`right[4]=4`), fails on `'n'` -> `right = [-1, -1, -1, -1, 4, 5]`.
- Check loop: for every `i` in `0..4`, at least one of `left[i]` or `right[i + 1]` is `-1` -> returns **`false`**.

## G. Visual Explanation

```mermaid
flowchart TD
    A["If n > m return false"] --> B["Forward greedy pass: compute left[0..n]"]
    B --> C["Backward greedy pass: compute right[0..n]"]
    C --> D["Loop i = 0 to n - 1"]
    D --> E{"left[i] != -1 and right[i+1] != -1 and left[i] < right[i+1]?"}
    E -- "Yes" --> F["Return true (replace s[i] with t[left[i]])"]
    E -- "No" --> G["Next i"]
    G --> D
    D -- "Loop finished" --> H["Return false"]
```

Splitting `s` around a single wildcard `s[i]` means the prefix wants to finish as **early** as possible in `t` (`left[i]`), while the suffix wants to start as **late** as possible in `t` (`right[i + 1]`), leaving the widest possible gap for the replaced character.

## H. C++ Solution

```cpp
/*
 * Problem: 3983. Subsequence After One Replacement
 * Difficulty: Medium
 * Primary Topic: Two Pointers
 * Approach: Prefix and suffix greedy subsequence matching across one replacement
 * Time Complexity: O(n + m)
 * Space Complexity: O(n)
 * Link: https://leetcode.com/problems/subsequence-after-one-replacement/
 */

class Solution {
public:
    bool canMakeSubsequence(string s, string t) {
        int n = s.size(), m = t.size();

        if (n > m) return false;

        vector<int> left(n + 1, -1);
        vector<int> right(n + 1, -1);

        left[0] = 0;
        int j = 0;

        for (int i = 0; i < n; i++) {
            while (j < m && t[j] != s[i]) {
                j++;
            }

            if (j == m) break;

            left[i + 1] = ++j;
        }

        right[n] = m;
        j = m - 1;

        for (int i = n - 1; i >= 0; i--) {
            while (j >= 0 && t[j] != s[i]) {
                j--;
            }

            if (j < 0) break;

            right[i] = j--;
        }

        for (int i = 0; i < n; i++) {
            if (left[i] != -1 &&
                right[i + 1] != -1 &&
                left[i] < right[i + 1]) {
                return true;
            }
        }

        return false;
    }
};
```

**Key Lines Explained:**

- `if (n > m) return false;` — replacing characters never changes length, so `s` cannot be longer than `t`.
- `left[i + 1] = ++j;` — records the index immediately *after* the matched position in `t` (incrementing `j` first so it's ready for the next character).
- `right[i] = j--;` — records the exact matched position of `s[i]` in `t` (decrementing `j` afterward).
- `left[i] < right[i + 1]` — strictly `<` guarantees at least **one** character in `t` exists strictly between the prefix end (`left[i] - 1`) and suffix start (`right[i + 1]`) to absorb the replaced character `s[i]`.
- **Minor Edge-Case Note:** If `s` were empty (`n == 0`), the final loop wouldn't execute and it would return `false`; however, problem constraints guarantee `1 <= s.length`.

## I. Complexity Analysis

- **Time Complexity:** `O(n + m)`
  - Forward pass advances `j` from `0` to at most `m` while `i` goes from `0` to `n - 1`: `O(n + m)`.
  - Backward pass decrements `j` from `m - 1` to at most `-1` while `i` goes from `n - 1` to `0`: `O(n + m)`.
  - Final scan checks `n` split positions: `O(n)`.
- **Space Complexity:** `O(n)`
  - Two integer arrays `left` and `right` of length `n + 1`.

## J. Key Learnings

- **Main DSA Concept:** Prefix/suffix greedy decomposition with two pointers.
- **Key Observation:** Replacing a character in `s` is equivalent to treating `s[i]` as a wildcard that can match any single index in `t` strictly between the earliest prefix match and latest suffix match.
- **Common Mistakes:**
  - Using `left[i] <= right[i + 1]` instead of `<` (forgets that the replaced character still needs its own slot in `t` — it's a **replacement**, not a deletion!).
  - Mixing up inclusive vs. exclusive bounds between `left[i]` and `right[i + 1]`.
- **When to Reuse This Pattern:** Anytime a problem allows "at most one edit / skip / wildcard" in a subsequence or sequence-matching task.
- **Similar Problems:**
  - *Is Subsequence* (Easy — foundation without replacements)
  - *Subsequence With the Minimum Score* (Hard — same prefix/suffix greedy idea)
