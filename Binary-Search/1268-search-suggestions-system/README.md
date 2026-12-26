## A. Problem Overview

- **Problem:** 1268. Search Suggestions System
- **Difficulty:** Medium
- **Topics & Patterns:** Array, String, Binary Search (`lower_bound`), Sorting, Trie, Heap (Priority Queue)
- **LeetCode URL:** [Search Suggestions System](https://leetcode.com/problems/search-suggestions-system/)
- **Solution File:** [1268-search-suggestions-system.cpp](./1268-search-suggestions-system.cpp)

## B. Understand the Problem

- **What is given?** An array of unique lowercase product strings `products` and a lowercase string `searchWord`.
- **What do we need to find?** After typing each character of `searchWord` one by one (forming prefixes `searchWord[0..0]`, `searchWord[0..1]`, ..., `searchWord`), return up to **3 lexicographically smallest** product names that share that exact prefix.
- **Key conditions / constraints:**
  - `1 <= products.length <= 1000`
  - `1 <= products[i].length <= 3000`
  - `1 <= sum(products[i].length) <= 2 * 10^4`
  - All strings in `products` are unique and lowercase English letters.
  - `1 <= searchWord.length <= 1000` (lowercase English letters).
- **Expected output:** A list of `searchWord.length` lists of strings, each containing 0 to 3 matching suggestions in sorted order.

## C. Examples

Official examples from LeetCode:

Example 1:

```
Input: products = ["mobile","mouse","moneypot","monitor","mousepad"], searchWord = "mouse"
Output: [["mobile","moneypot","monitor"],["mobile","moneypot","monitor"],["mouse","mousepad"],["mouse","mousepad"],["mouse","mousepad"]]
Explanation: products sorted lexicographically = ["mobile","moneypot","monitor","mouse","mousepad"].
After typing m and mo all products match and we show user ["mobile","moneypot","monitor"].
After typing mou, mous and mouse the system suggests ["mouse","mousepad"].
```

*Why:* In the sorted list, the first 3 strings starting with `"m"` or `"mo"` are `"mobile"`, `"moneypot"`, `"monitor"`. Once `"u"` is typed (`"mou"`), the first matching string jumps to `"mouse"`, followed only by `"mousepad"` (2 matches).

Example 2:

```
Input: products = ["havana"], searchWord = "havana"
Output: [["havana"],["havana"],["havana"],["havana"],["havana"],["havana"]]
Explanation: The only word "havana" will be always suggested while typing the search word.
```

*Why:* `"havana"` matches every prefix from `"h"` through `"havana"`.

## D. Brute Force Approach

For each prefix of `searchWord`, scan all `N` products to collect every string starting with `prefix`, sort the matching list lexicographically, and take the first 3 elements.

- **Time Complexity:** `O(M * N * L + M * N log N * L)` in the worst case (re-scanning and re-sorting for every character of `searchWord`).
- **Space Complexity:** `O(N * L)` per prefix for the temporary match list.
- **Why optimize?** Sorting `products` **once** puts all prefix matches together in sorted order, eliminating repeated scans and repeated sorts.

## E. Optimized Approach

- **Main observation:** Once `products` is **sorted lexicographically**, all strings sharing any given `prefix` sit **contiguously** right at and after `lower_bound(products.begin(), products.end(), prefix)`!
  - Why? Because any string starting with `prefix` is lexicographically `>= prefix`, and any string that starts with a *larger* prefix comes *after* all strings starting with `prefix`.
  - Therefore, the **first 3 strings starting with `prefix`** — if they exist — **must** be among the 3 consecutive entries immediately starting at `it = lower_bound(...)`!
- **Checking the next 3 entries:** For `i = 0, 1, 2` (while `it + i != products.end()`), verify that `*(it + i)` actually starts with `prefix`. The moment one does not, `break` — no later string can match either because the array is sorted.
- **Small optimization & code-review notes:**
  - *Avoiding copies:* The submitted code writes `string word = *(it + i);` and `word.substr(0, prefix.size()) == prefix`, which copies strings on each check. Using `const string& word = *(it + i);` and `word.compare(0, prefix.size(), prefix) == 0` (or C++20 `word.starts_with(prefix)`) eliminates those allocations.
  - *Narrowing the binary search:* Since `prefix` only grows, the next `lower_bound` can start at `it` instead of `products.begin()`.
  - *Alternative optimal approaches:*
    - **Sort + Two Pointers:** Keep `[left, right]` shrinking inward as characters are typed -> `O(N log N * L + total_chars)` (no binary search per character).
    - **Trie:** Store up to 3 sorted suggestions per node -> `O(sum(products[i].length) + M)` query time (uses more memory for Trie nodes).

## F. Step-by-Step Dry Run

Trace on Example 1:
- Original `products`: `["mobile", "mouse", "moneypot", "monitor", "mousepad"]`
- After `sort`: `["mobile"(0), "moneypot"(1), "monitor"(2), "mouse"(3), "mousepad"(4)]`
- `searchWord = "mouse"`

| Char | `prefix` | `lower_bound` index | Next up to 3 checked (`i = 0, 1, 2`) | Prefix Match? | Added to `ans` |
| :---: | :---: | :---: | :--- | :---: | :--- |
| `'m'` | `"m"` | `0` | `"mobile"`, `"moneypot"`, `"monitor"` | Yes, Yes, Yes | `["mobile", "moneypot", "monitor"]` |
| `'o'` | `"mo"` | `0` | `"mobile"`, `"moneypot"`, `"monitor"` | Yes, Yes, Yes | `["mobile", "moneypot", "monitor"]` |
| `'u'` | `"mou"` | `3` | `"mouse"`, `"mousepad"` *(end reached)* | Yes, Yes | `["mouse", "mousepad"]` |
| `'s'` | `"mous"` | `3` | `"mouse"`, `"mousepad"` *(end reached)* | Yes, Yes | `["mouse", "mousepad"]` |
| `'e'` | `"mouse"` | `3` | `"mouse"`, `"mousepad"` *(end reached)* | Yes, Yes | `["mouse", "mousepad"]` |

*What if `searchWord` were `"mox"`?* `lower_bound("mox")` returns `end` (`it == products.end()`), so the inner loop executes 0 times and pushes an empty vector `[]`.

## G. Visual Explanation

```mermaid
flowchart TD
    A["Sort products lexicographically"] --> B["Init ans = [], prefix = ''"]
    B --> C{"Next char c in searchWord?"}
    C -- "No" --> Z["Return ans"]
    C -- "Yes" --> D["prefix += c"]
    D --> E["it = lower_bound(products, prefix)"]
    E --> F["Check i = 0..2 while it + i != end"]
    F --> G{"word starts with prefix?"}
    G -- "Yes" --> H["temp.push_back(word)"]
    G -- "No" --> I["break"]
    H --> F
    I --> J["ans.push_back(temp)"]
    J --> C
```

*Walkthrough:* Sorting groups every prefix's matches contiguously in alphabetical order. Each new character extends `prefix`, jumps straight to the first candidate `>= prefix` via `lower_bound`, and checks at most 3 adjacent entries.

## H. C++ Solution

```cpp
/*
 * Problem: 1268. Search Suggestions System
 * Difficulty: Medium
 * Primary Topic: Binary Search
 * Approach: Sort products and query prefix matches via lower_bound
 * Time Complexity: O(N log N * L + M log N * L)
 * Space Complexity: O(1) extra
 * Link: https://leetcode.com/problems/search-suggestions-system/
 */

class Solution {
public:
    vector<vector<string>> suggestedProducts(vector<string>& products, string searchWord) {
        sort(products.begin(), products.end());

        vector<vector<string>> ans;
        string prefix;

        for (char c : searchWord) {
            prefix += c;

            auto it = lower_bound(products.begin(), products.end(), prefix);

            vector<string> temp;

            for (int i = 0; i < 3 && it + i != products.end(); i++) {
                string word = *(it + i);

                if (word.substr(0, prefix.size()) == prefix)
                    temp.push_back(word);
                else
                    break;
            }

            ans.push_back(temp);
        }

        return ans;
    }
};
```

**Key blocks explained:**
- `sort(products.begin(), products.end());` mutates `products` in-place into lexicographical order.
- `lower_bound(products.begin(), products.end(), prefix)` returns an iterator to the first product lexicographically `>= prefix`.
- `for (int i = 0; i < 3 && it + i != products.end(); i++)` safely inspects at most 3 entries without advancing past `end()`.
- `else break;` stops as soon as a product fails the prefix check — since `products` is sorted, no subsequent string can share `prefix`.

## I. Complexity Analysis

- **Time Complexity:** `O(N log N * L + M log N * L)` (where `N = products.size()`, `M = searchWord.size()`, and `L` is average/max compared string length):
  - Sorting `N` strings takes `O(N log N)` comparisons, each up to `O(L)` in the worst case.
  - Each of the `M` characters runs `lower_bound` in `O(log N)` string comparisons (`O(M log N * L)` worst case) plus checking at most 3 candidates (`O(3 * prefix.size())`).
- **Space Complexity:**
  - Excluding output: `O(M)` for `prefix`, `O(log N)` recursion stack inside `std::sort`, and `O(L)` temporary space for the `word` copy and `substr` (no auxiliary Trie or hash map is built).
  - Including output `ans`: up to `O(M * 3 * L)`.

## J. Key Learnings

- **Main DSA concept:** Lexicographical sorting + `lower_bound` as a lightweight alternative to a Trie for prefix autocomplete.
- **Key observation:** In a sorted list of strings, all strings sharing a given prefix occupy one contiguous slice starting at `lower_bound(prefix)`.
- **Common mistakes:**
  - Forgetting `it + i != products.end()` before dereferencing `*(it + i)` when fewer than 3 elements remain.
  - Checking `word.find(prefix)` instead of verifying the match starts at index `0` (substring vs. prefix).
  - Copying strings unnecessarily in C++ instead of passing `const string&` and using `starts_with` / `compare`.
- **When to reuse this pattern:** Static dictionary autocomplete or prefix-range queries when you want short, cache-friendly code without implementing a full Trie.
- **Similar problems:** Related prefix/autocomplete problems include Implement Trie (Prefix Tree) (LC 208) and Design Search Autocomplete System (LC 642).
