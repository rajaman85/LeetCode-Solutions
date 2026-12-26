# 767. Reorganize String

## A. Problem Overview

- **Problem Number:** 767
- **Title:** Reorganize String
- **Difficulty:** Medium
- **Topics & Patterns:** Hash Table, String, Greedy, Sorting, Heap (Priority Queue), Counting
- **LeetCode URL:** [https://leetcode.com/problems/reorganize-string/](https://leetcode.com/problems/reorganize-string/)
- **C++ Solution:** [./0767-reorganize-string.cpp](./0767-reorganize-string.cpp)

## B. Understand the Problem

- **What is given?** A string `s` of lowercase English letters.
- **What do we need to find?** Any rearrangement of `s` such that **no two adjacent characters are the same**.
- **Important conditions:**
  - Every character in `s` must be used with the exact same frequency.
  - If no valid rearrangement exists, return an empty string `""`.
- **Expected output:** A valid rearranged `string`, or `""` if impossible.

## C. Examples

**Example 1:**

- **Input:** `s = "aab"`
- **Output:** `"aba"`
- **Explanation:** Placing the two `'a'` characters at indices 0 and 2 separated by `'b'` ensures no adjacent characters match.

**Example 2:**

- **Input:** `s = "aaab"`
- **Output:** `""`
- **Explanation:** With 3 `'a'`s and only 1 `'b'`, there is no way to separate all three `'a'`s without placing two next to each other.

**Constraints:**

- `1 <= s.length <= 500`
- `s` consists of lowercase English letters.

## D. Brute Force Approach

Generate all permutations of `s` using backtracking and check each permutation to see whether `perm[i] != perm[i - 1]` for all `i`.

- **Time Complexity:** `O(n! * n)` — completely infeasible even for `n = 15`, let alone `n = 500`.
- **Space Complexity:** `O(n)` for recursion stack.
- **Why optimize?** We don't need to search permutations; greedily separating the most frequent characters immediately solves both construction and feasibility in linear time.

## E. Optimized Approach

The submitted solution uses a **greedy max-heap interleaving the top two most frequent characters**.

- **Main observation:** The character with the highest remaining count is the most dangerous — if we delay placing it, we may run out of other characters to separate it later. So at every step, pick the **two** most frequent available characters (`e1` and `e2`), place them side-by-side (`ans += e1.second; ans += e2.second;`), decrement their counts, and reinsert whichever still have remaining occurrences.
- **Why does pairing guarantee no adjacent duplicates?**
  - Within each popped pair, `e1` and `e2` are guaranteed to be distinct characters because they were popped separately from the heap.
  - Across consecutive iterations, the previous iteration ended with `e2` (whose count was `<= e1`'s count). Unless `e1` and `e2` were the *only* two characters left with `e1` still bigger, we pick the highest counts cleanly. Even if the exact same pair `(e1, e2)` is chosen again next round, the output goes `...e1, e2, e1, e2...` — so `e2` and the next `e1` are still different!
- **Handling impossibility:** When the loop ends (`pq.size() < 2`), at most one distinct character `l` remains.
  - If `l.first == 1`, we simply append `l.second` (it can differ from the previous character because the previous pair ended with the *second* most frequent char; wait — if `l` was not the second char, it had to be smaller or tied earlier, so we placed the top two).
  - If `l.first > 1`, we cannot place the remaining copies without putting two identical characters adjacent, so return `""`.
- **Alternative approach:** Place the most frequent character at even indices `0, 2, 4, ...` first (after checking `maxFreq <= (n + 1) / 2`), then fill remaining even/odd slots in `O(n)` without a heap. The max-heap version is equally `O(n)` because the alphabet size is fixed at 26!

## F. Step-by-Step Dry Run

**Case 1 (Valid): `s = "aab"`**

1. `freq`: `'a': 2, 'b': 1`.
2. Max-heap `pq`: `[{2, 'a'}, {1, 'b'}]`.

| Iteration | `pq.size() >= 2`? | Pop `e1`, `e2` | Appended | `ans` | Decremented & Re-pushed | `pq` after |
|----------:|-------------------|----------------|----------|-------|-------------------------|------------|
| 1 | Yes (`2 >= 2`) | `{2, 'a'}`, `{1, 'b'}` | `"ab"` | `"ab"` | `{1, 'a'}` (`'b'` hits 0) | `[{1, 'a'}]` |
| End | No (`1 < 2`) | Leftover `l = {1, 'a'}` | `'a'` | `"aba"` | `l.first == 1` (valid) | `[]` |

Returns `"aba"`.

**Case 2 (Impossible): `s = "aaab"`**

1. `freq`: `'a': 3, 'b': 1`.
2. Max-heap `pq`: `[{3, 'a'}, {1, 'b'}]`.

| Iteration | `pq.size() >= 2`? | Pop `e1`, `e2` | Appended | `ans` | Decremented & Re-pushed | `pq` after |
|----------:|-------------------|----------------|----------|-------|-------------------------|------------|
| 1 | Yes (`2 >= 2`) | `{3, 'a'}`, `{1, 'b'}` | `"ab"` | `"ab"` | `{2, 'a'}` (`'b'` hits 0) | `[{2, 'a'}]` |
| End | No (`1 < 2`) | Leftover `l = {2, 'a'}` | — | — | `l.first > 1` -> return `""` | `[]` |

Returns `""`.

## G. Visual Explanation

```mermaid
flowchart TD
    A["Input: string s"] --> B["Count frequencies in freq[26]"]
    B --> C["Push (count, char) for count > 0 into max-heap pq"]
    C --> D{"pq.size() >= 2?"}
    D -- "Yes" --> E["Pop top two: e1 and e2"]
    E --> F["Append e1.char then e2.char to ans"]
    F --> G["Decrement both counts and re-push if > 0"]
    G --> D
    D -- "No" --> H{"pq not empty?"}
    H -- "Yes" --> I["Pop leftover l"]
    I --> J{"l.count > 1?"}
    J -- "Yes" --> K["Return empty string"]
    J -- "No" --> L["Append l.char to ans"]
    H -- "No" --> M["Return ans"]
    L --> M
```

Popping in pairs forces every high-frequency character to alternate with a different character immediately, and the final leftover check catches any mathematically impossible distribution.

## H. C++ Solution

```cpp
/*
 * Problem: 767. Reorganize String
 * Difficulty: Medium
 * Primary Topic: Heap and Priority Queue
 * Approach: Max-heap greedily interleaving top two frequent characters
 * Time Complexity: O(n)
 * Space Complexity: O(1)
 * Link: https://leetcode.com/problems/reorganize-string/
 */

class Solution {
public:
    string reorganizeString(string s) {
        int freq[26]={0};

        for(auto i : s){
            freq[i-'a']++;
        }

        priority_queue<pair<int,char>> pq;

        for(int i=0; i<26; i++){
            if(freq[i]!=0){
                pq.push({freq[i],(char)(i+'a')});
            }
        }
        string ans = "";
        while(pq.size()>=2){
            auto e1 = pq.top();
            pq.pop();
            auto e2 = pq.top();
            pq.pop();
            ans += e1.second;
            ans +=e2.second;

            e1.first--;
            e2.first--;

            if(e1.first >0) pq.push(e1);
            if(e2.first >0) pq.push(e2);

        }
        if (!pq.empty()){
            auto l = pq.top();
            pq.pop();

            if(l.first>1) return "";
            ans+=l.second;
        }
        return ans;

    }
};
```

**Code Walkthrough:**

- `int freq[26] = {0}` counts lowercase English letters directly using ASCII offset `i - 'a'`.
- Every non-zero entry is pushed as `{count, char}` into a max-heap `pq`.
- The `while (pq.size() >= 2)` loop greedily pulls the two most frequent remaining characters `e1` and `e2`, appends both, decrements their counts, and re-inserts whichever are still positive.
- After the loop, if one character remains in `pq`: more than 1 copy left means rearrangement is impossible (`return ""`); exactly 1 copy is safely appended at the end.

## I. Complexity Analysis

- **Time Complexity:** `O(n)`
  - Counting characters takes `O(n)`.
  - Pushing up to 26 characters takes `O(26 log 26) = O(1)`.
  - The loop runs at most `n / 2` times, and each heap operation takes `O(log |Σ|)` where `|Σ| <= 26`, which is constant `O(1)`.
  - Overall: `O(n)`.
- **Space Complexity:** `O(1)` auxiliary space (`freq[26]` and `pq` hold at most 26 entries). Excluding the output string `ans` (`O(n)`).

## J. Key Learnings

- **Main DSA Concept:** Greedy scheduling with a **max-heap** (pairing top-2 frequencies).
- **Key Observation:** A string can be reorganized without adjacent duplicates if and only if `maxFreq <= (n + 1) / 2`. Note that this code detects violations cleanly at the end (`l.first > 1`) instead of an upfront check.
- **Common Mistakes:**
  - Only popping one element and trying to store a "previous" variable incorrectly (easy to drop a character or mis-order counts).
  - Forgetting to handle the single leftover element after `while (pq.size() >= 2)`.
  - Not decrementing before checking `> 0` before pushing back into `pq`.
- **When to Reuse This Pattern:** Whenever items must be spaced apart or interleaved so duplicates don't collide (e.g., task scheduling with cooldowns).
- **Similar Problems:**
  - [Rearrange String k Distance Apart](https://leetcode.com/problems/rearrange-string-k-distance-apart/) (Hard)
  - [Task Scheduler](https://leetcode.com/problems/task-scheduler/) (Medium)
  - [Longest Happy String](https://leetcode.com/problems/longest-happy-string/) (Medium)
