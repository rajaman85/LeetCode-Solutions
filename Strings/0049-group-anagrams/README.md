# 49. Group Anagrams

## A. Problem Overview

- **Problem Number:** 49
- **Title:** Group Anagrams
- **Difficulty:** Medium
- **Topics & Patterns:** Array, Hash Table, String, Sorting
- **LeetCode Link:** [Group Anagrams](https://leetcode.com/problems/group-anagrams/)
- **C++ Solution:** [0049-group-anagrams.cpp](./0049-group-anagrams.cpp)

## B. Understand the Problem

- **What is given?** An array of strings `strs` (`1 <= strs.length <= 10^4`), where each string has length `0` to `100` and contains only lowercase English letters.
- **What do we need to find?** Group all strings that are **anagrams** of one another into sublists. Two strings are anagrams if one can be rearranged into the other (identical character frequencies).
- **Important conditions:**
  - Both the order of groups and the order of strings inside each group can be arbitrary.
  - Empty strings `""` are valid and belong together in one group.
- **Expected output:** Return a `vector<vector<string>>` containing all anagram groups.

## C. Examples

### Example 1

```text
Input: strs = ["eat","tea","tan","ate","nat","bat"]
Output: [["bat"],["nat","tan"],["ate","eat","tea"]]
Explanation:
- There is no string in strs that can be rearranged to form "bat".
- The strings "nat" and "tan" are anagrams as they can be rearranged to form each other.
- The strings "ate", "eat", and "tea" are anagrams as they can be rearranged to form each other.
```

### Example 2

```text
Input: strs = [""]
Output: [[""]]
```

### Example 3

```text
Input: strs = ["a"]
Output: [["a"]]
```

### Constraints

- `1 <= strs.length <= 10^4`
- `0 <= strs[i].length <= 100`
- `strs[i]` consists of lowercase English letters.

## D. Brute Force Approach

Compare every ungrouped string against every other string using an `isAnagram()` check, placing matches into the same bucket and marking them visited.

- **Time Complexity:** `O(n^2 * k)` where `n = strs.size()` and `k` is the maximum string length.
- **Space Complexity:** `O(n * k)` for the output groups.
- **Why optimization is needed:** For `n = 10^4` and `k = 100`, `n^2 * k` can reach `10^{10}` operations — far too slow.

## E. Optimized Approach

- **Main observation:** Two strings are anagrams **if and only if** sorting their characters produces the exact same canonical string (for example, `"eat"`, `"tea"`, and `"ate"` all sort to `"aet"`).
- **Data structures used:** `unordered_map<string, vector<string>>` mapping each canonical sorted key to the list of original strings that share it.
- **Why it works:** Hashing maps every string directly to its anagram bucket in `O(1)` average time after computing its sorted key, completely eliminating pairwise comparisons.
- **Beginner intuition:** Think of giving every word a "signature label" made by alphabetizing its letters. Words with the same label go into the same folder.
- **Further optimization note:** Since strings contain only 26 lowercase English letters, you can replace sorting (`O(k log k)`) with a 26-letter frequency count signature (e.g., `"#1#0#0#..."`) to achieve `O(n * k)` time! That said, sorting is cleaner to write and very fast in practice when `k <= 100`.
- **Minor C++ note:** Using `for (const string& s : strs)` and `for (auto& x : mp)` (with `ans.push_back(move(x.second))`) avoids copying strings and buckets.

## F. Step-by-Step Dry Run

Trace on **Example 1:** `strs = ["eat", "tea", "tan", "ate", "nat", "bat"]`.

| Step | Word `s` | Sorted Key `temp` | Map Buckets `mp` After Insertion |
| --- | --- | --- | --- |
| 1 | `"eat"` | `"aet"` | `{"aet": ["eat"]}` |
| 2 | `"tea"` | `"aet"` | `{"aet": ["eat", "tea"]}` |
| 3 | `"tan"` | `"ant"` | `{"aet": ["eat", "tea"], "ant": ["tan"]}` |
| 4 | `"ate"` | `"aet"` | `{"aet": ["eat", "tea", "ate"], "ant": ["tan"]}` |
| 5 | `"nat"` | `"ant"` | `{"aet": ["eat", "tea", "ate"], "ant": ["tan", "nat"]}` |
| 6 | `"bat"` | `"abt"` | `{"aet": ["eat", "tea", "ate"], "ant": ["tan", "nat"], "abt": ["bat"]}` |

Collecting `x.second` from each map entry produces the 3 groups: `["eat", "tea", "ate"]`, `["tan", "nat"]`, and `["bat"]` (in any order — valid per problem statement).

## G. Visual Explanation

```mermaid
flowchart TD
    A["Initialize unordered_map mp"] --> B["For each string s in strs"]
    B --> C["temp = s; sort characters of temp"]
    C --> D["mp[temp].push_back(s)"]
    D --> E{"More strings in strs?"}
    E -- "Yes" --> B
    E -- "No" --> F["Create empty result vector ans"]
    F --> G["For each entry x in mp: ans.push_back(x.second)"]
    G --> H["Return ans"]
```

Every input string is mapped to a unique canonical key via sorting; strings sharing the same key naturally land inside the same `vector<string>` bucket.

## H. C++ Solution

```cpp
/*
 * Problem: 49. Group Anagrams
 * Difficulty: Medium
 * Primary Topic: Strings
 * Approach: Group strings in unordered_map keyed by sorted characters
 * Time Complexity: O(n * k log k)
 * Space Complexity: O(n * k)
 * Link: https://leetcode.com/problems/group-anagrams/
 */

class Solution {
public:
    vector<vector<string>> groupAnagrams(vector<string>& strs) {
        unordered_map<string, vector<string>> mp;

        for (string s : strs) {
            string temp = s;
            sort(temp.begin(), temp.end());
            mp[temp].push_back(s);
        }

        vector<vector<string>> ans;

        for (auto x : mp)
            ans.push_back(x.second);

        return ans;
    }
};
```

### Code Walkthrough

- **`unordered_map<string, vector<string>> mp;`:** Buckets original words by their sorted character signature.
- **`string temp = s; sort(temp.begin(), temp.end());`:** Copies `s` before sorting so the original string order is preserved when inserting into `mp[temp]`.
- **Collecting groups:** Iterates through every `(key, group)` pair in `mp` and appends each group vector to `ans`.

## I. Complexity Analysis

- **Time Complexity:** `O(n * k log k)`
  - Here `n = strs.size()` and `k` is the maximum length of a string in `strs`.
  - Sorting each string costs `O(k log k)`, done `n` times.
  - Hashing and inserting each length-`k` key into `unordered_map` takes `O(k)` average time, which is dominated by `O(k log k)`.
- **Space Complexity:** `O(n * k)`
  - All `n` strings (each up to length `k`) are stored in the map values, plus up to `n` sorted keys of length `k`.

## J. Key Learnings

- **Main DSA concept:** Canonical key hashing (grouping equivalence classes with a hash map).
- **Key observation:** To group objects that are equivalent under rearrangement, invent a deterministic signature that makes all equivalent items identical.
- **Common mistakes:**
  - Sorting `s` in place instead of copying into `temp`, losing the original words.
  - Assuming `unordered_map` iteration order matches input order (never rely on it).
  - Forgetting to pass by reference (`const string&`), causing extra string copies in larger inputs.
- **When to reuse this pattern:** Grouping shifted strings, isomorphic strings, equivalent permutations, or duplicate records under normalization.
- **Similar problems:**
  - [Valid Anagram](https://leetcode.com/problems/valid-anagram/) (Easy)
  - [Group Shifted Strings](https://leetcode.com/problems/group-shifted-strings/) (Medium)
  - [Find Resultant Array After Removing Anagrams](https://leetcode.com/problems/find-resultant-array-after-removing-anagrams/) (Easy)
  - [Count Anagrams](https://leetcode.com/problems/count-anagrams/) (Hard)
