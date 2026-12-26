## A. Problem Overview

| Field | Details |
| :--- | :--- |
| **Problem Number** | 3545 |
| **Title** | Minimum Deletions for At Most K Distinct Characters |
| **Difficulty** | Easy |
| **Topics & Patterns** | Hash Table, String, Greedy, Sorting, Counting |
| **LeetCode URL** | [Minimum Deletions for At Most K Distinct Characters](https://leetcode.com/problems/minimum-deletions-for-at-most-k-distinct-characters/) |
| **C++ Solution** | [3545-minimum-deletions-for-at-most-k-distinct-characters.cpp](./3545-minimum-deletions-for-at-most-k-distinct-characters.cpp) |

## B. Understand the Problem

- **What is given?** A lowercase English string `s` and an integer `k`.
- **What to find?** The **minimum number of character deletions** needed so that the remaining string contains **at most `k` distinct characters**.
- **Conditions:** You may delete zero or more characters. To eliminate a distinct character completely, you must delete *all* of its occurrences.
- **Expected output:** A single integer equal to the minimum number of deletions required.

## C. Examples

Official examples from LeetCode:

**Example 1:**

```
Input: s = "abc", k = 2

Output: 1

Explanation:

- s has three distinct characters: 'a', 'b' and 'c', each with a frequency of 1.

- Since we can have at most k = 2 distinct characters, remove all occurrences of any one character from the string.

- For example, removing all occurrences of 'c' results in at most k distinct characters. Thus, the answer is 1.
```

**Example 2:**

```
Input: s = "aabb", k = 2

Output: 0

Explanation:

- s has two distinct characters ('a' and 'b') with frequencies of 2 and 2, respectively.

- Since we can have at most k = 2 distinct characters, no deletions are required. Thus, the answer is 0.
```

**Example 3:**

```
Input: s = "yyyzz", k = 1

Output: 2

Explanation:

- s has two distinct characters ('y' and 'z') with frequencies of 3 and 2, respectively.

- Since we can have at most k = 1 distinct character, remove all occurrences of any one character from the string.

- Removing all 'z' results in at most k distinct characters. Thus, the answer is 2.
```

**Constraints:**

- `1 <= s.length <= 16`
- `1 <= k <= 16`
- `s` consists only of lowercase English letters.

## D. Brute Force Approach

1. Try every subset of the distinct characters in `s` of size at most `k` to keep.
2. For each subset, count how many characters outside that subset must be deleted, and take the minimum.
3. **Complexity:** With up to `d` distinct characters (`d <= min(n, 26)`), choosing subsets takes `O(C(d, k))` (or `O(2^d)`).
4. **Why optimization is needed:** We should never search subsets when a single frequency count + greedy sort immediately tells us the cheapest characters to remove.

## E. Optimized Approach

- **Main observation:** To reduce the number of distinct characters to at most `k`, we can keep the **`k` most frequent** characters and must delete **every occurrence of all other characters**.
  - Partially deleting a character saves nothing toward reducing the distinct count — it's all or nothing!
  - Therefore, deleting the least frequent characters first always minimizes total deletions.
- **How the submitted code does it (clever fixed-size trick):**
  1. Count frequencies into a fixed vector `freq(26, 0)`.
  2. Sort `freq` in ascending order (`0`s move to the front, largest counts sit at the end).
  3. Sum the first `26 - k` entries: `freq[0 .. 26 - k - 1]`.
  - **Why summing `freq[0 .. 26 - k - 1]` always works:** The `k` largest frequencies sit at the last `k` indices `freq[26 - k .. 25]`. Every earlier index is either `0` (absent letter, adds nothing) or one of the excess least-frequent letters that must be deleted! Even if the string has `<= k` distinct characters, all of `freq[0 .. 26 - k - 1]` are `0`, so the sum is `0`!
- **Note on submitted code:** The variable `distinct` is computed in the middle loop but never used afterward — the `26 - k` loop handles every case directly without needing `distinct`. (It can safely be removed for cleanliness, though it doesn't affect correctness or asymptotic complexity.)
- **Beginner intuition:** Sort the letter pile sizes from smallest to largest, keep the `k` biggest piles, and sweep all the remaining smaller piles into the trash.

## F. Step-by-Step Dry Run

**Trace 1 — Example 1: `s = "abc"`, `k = 2`**

| Step | State |
| :--- | :--- |
| Count frequencies | `a:1, b:1, c:1`, all other 23 letters: `0` |
| Sort `freq` ascending | `[0, 0, ..., 0 (23 times), 1, 1, 1]` |
| Loop bound `26 - k` | `26 - 2 = 24` (indices `0..23`) |
| Sum `freq[0..22]` | `0` |
| Add `freq[23]` | `0 + 1 = 1` |
| Remaining kept (`freq[24..25]`) | `[1, 1]` (2 distinct chars kept) |
| **Return** | **`1`** |

**Trace 2 — Example 3: `s = "yyyzz"`, `k = 1`**

| Step | State |
| :--- | :--- |
| Count frequencies | `y:3, z:2`, all other 24 letters: `0` |
| Sort `freq` ascending | `[0, 0, ..., 0 (24 times), 2, 3]` |
| Loop bound `26 - k` | `26 - 1 = 25` (indices `0..24`) |
| Sum `freq[0..23]` | `0` |
| Add `freq[24]` | `0 + 2 = 2` (delete both `'z'`s) |
| Remaining kept (`freq[25]`) | `[3]` (`'y'`, 1 distinct char kept) |
| **Return** | **`2`** |

## G. Visual Explanation

```mermaid
flowchart TD
    A["Count frequencies in freq[0..25]"] --> B["Sort freq ascending (zeros first)"]
    B --> C["Keep largest k entries at freq[26 - k .. 25]"]
    C --> D["Sum freq[0 .. 26 - k - 1] into ans"]
    D --> E["Return ans"]
```

Because `freq` always has length `26`, sorting puts the `k` letters we want to keep at the right end and everything we need to delete (plus harmless zeros) in the first `26 - k` positions.

## H. C++ Solution

```cpp
/*
 * Problem: 3545. Minimum Deletions for At Most K Distinct Characters
 * Difficulty: Easy
 * Primary Topic: Greedy
 * Approach: Count letter frequencies, sort, sum smallest 26 - k counts
 * Time Complexity: O(n)
 * Space Complexity: O(1)
 * Link: https://leetcode.com/problems/minimum-deletions-for-at-most-k-distinct-characters/
 */

class Solution {
public:
    int minDeletion(string s, int k) {
        vector<int> freq(26, 0);

        for (char c : s) {
            freq[c - 'a']++;
        }

        sort(freq.begin(), freq.end());

        int distinct = 0;

        for (int x : freq) {
            if (x > 0) distinct++;
        }

        int ans = 0;

        for (int i = 0; i < 26 - k; i++) {
            ans += freq[i];
        }

        return ans;
    }
};
```

**Line-by-line breakdown:**

- `vector<int> freq(26, 0);` and `freq[c - 'a']++;`: Counts occurrences of each lowercase letter `'a'` through `'z'`.
- `sort(freq.begin(), freq.end());`: Sorts the 26 counts ascending in constant time.
- `int distinct = 0; ...`: Counts non-zero frequencies (**caveat:** this variable is unused in the final calculation).
- `for (int i = 0; i < 26 - k; i++) ans += freq[i];`: Sums everything except the `k` largest counts. Works safely for all `k >= 1` (even if `k > 26`, the loop executes 0 times and returns `0`).

## I. Complexity Analysis

- **Time Complexity: `O(n)`**
  Counting characters takes `O(n)` where `n = s.size()`. Sorting and scanning a fixed-size array of length `26` takes `O(26 log 26) = O(1)`.
- **Space Complexity: `O(1)`**
  The frequency array always has fixed size `26`, independent of `s.size()`.

## J. Key Learnings

- **Main DSA concept:** Frequency counting + Greedy sorting on a fixed alphabet.
- **Key observation:** To minimize deletions while capping distinct items at `k`, always delete all occurrences of the least frequent items first (equivalently, keep the `k` most frequent).
- **Common mistakes:**
  - Accidentally deleting the `26 - k` *largest* counts instead of the smallest (forgetting `sort` is ascending).
  - Forgetting to handle the case where the number of distinct characters is already `<= k` (here keeping `26 - k` smallest entries handles it automatically via leading zeros).
- **Note on cleanliness:** Remove dead variables like `distinct` during code review to keep solutions crisp and self-documenting.
- **When to reuse this pattern:** Frequency-budget problems (e.g., Least Number of Unique Integers after K Removals, Remove Letter To Equalize Frequency).
- **Similar problems:** No official similar problems listed on LeetCode for this problem.
