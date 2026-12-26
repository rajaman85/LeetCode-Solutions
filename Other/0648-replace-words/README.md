# 648. Replace Words

## A. Problem Overview

| Field | Details |
| --- | --- |
| **Problem #** | 648 |
| **Title** | Replace Words |
| **Difficulty** | Medium |
| **Topics & Patterns** | Array, Hash Table, String, Trie |
| **LeetCode URL** | [Replace Words](https://leetcode.com/problems/replace-words/) |
| **C++ Solution** | [0648-replace-words.cpp](./0648-replace-words.cpp) |

## B. Understand the Problem

- **What is given?**
  - A `dictionary` of root words (strings).
  - A space-separated `sentence` of words (derivatives and regular words).
- **What to find?** Replace every word in `sentence` that starts with a root from `dictionary` with that root. If a word matches **multiple** roots, replace it with the **shortest** matching root!
- **Conditions & Constraints:**
  - `1 <= dictionary.length <= 1000`, `1 <= dictionary[i].length <= 100`.
  - `1 <= sentence.length <= 10^6`, number of words in `[1, 1000]`, each word length in `[1, 1000]`.
  - Lowercase English letters (and single spaces between words; no leading/trailing spaces).
- **Expected output:** The transformed sentence as a single `string`.

## C. Examples

### Example 1
```text
Input: dictionary = ["cat","bat","rat"], sentence = "the cattle was rattled by the battery"
Output: "the cat was rat by the bat"
```
- `"cattle"` → starts with `"cat"` → `"cat"`.
- `"rattled"` → starts with `"rat"` → `"rat"`.
- `"battery"` → starts with `"bat"` → `"bat"`.
- `"the"`, `"was"`, `"by"` match no root → unchanged.

### Example 2
```text
Input: dictionary = ["a","b","c"], sentence = "aadsfasf absbs bbab cadsfafs"
Output: "a a b c"
```
- Every word begins with `"a"`, `"b"`, or `"c"` respectively, so each collapses to its 1-letter root.

## D. Brute Force Approach

For each word in `sentence`, loop over every root in `dictionary` and check if the root is a prefix of the word, keeping the shortest matching root.

- Time: `O(W * D_cnt * L)` where `W` is the number of sentence words, `D_cnt` is the number of dictionary roots, and `L` is average word length. With `1000` words, `1000` roots, and lengths up to `100`, that's up to `10^8` character comparisons.

Using an `unordered_set` for prefixes still requires hashing every prefix of every word (`O(L^2)` per word due to substring slicing/hashing). A **Trie** checks prefixes character-by-character in strict `O(L)` time with no substring slicing!

## E. Optimized Approach

- **Main observation:** Insert every dictionary root into a **Trie**. When walking a sentence word down the Trie from `root`, the **very first node with `isEnd == true`** is guaranteed to be the **shortest** matching root!
- **Data structures:**
  - A standard 26-pointer Trie (`struct Node { Node* child[26]; bool isEnd; }`).
  - `stringstream ss(sentence)` to split the sentence cleanly on single spaces.
- **Why `replace(word)` returns immediately:**
  - As it appends each character `c` to `ans`, the moment `node->child[i]` is `nullptr` (no root matches this prefix), it returns the original `word`.
  - The moment `node->isEnd` is `true`, it returns `ans` immediately—stopping early so even if a longer root also exists deeper in the trie (e.g., `"c"` and `"cat"` for `"cattle"`), the shortest root (`"c"`) always wins!
  - If the loop finishes without hitting `isEnd` (meaning the word is shorter than any root along its path), it returns `word`.
- **Minor C++ notes:**
  - No destructor to free heap-allocated `Node`s (standard for LeetCode; in production C++ free them in `~Solution()` or use `std::unique_ptr`).
  - Passes `string word` by value instead of `const string&`.
  - In `Solution`, `root` is a member variable initialized inline (`Node* root = new Node();`), so a single `Solution` instance expects to be called once per test case (standard LeetCode harness).

## F. Step-by-Step Dry Run

Tracing **Example 1:** `dictionary = ["cat", "bat", "rat"]`, `sentence = "the cattle was rattled by the battery"`.

Trie built: `root -> c -> a -> t*`, `root -> b -> a -> t*`, `root -> r -> a -> t*` (`*` denotes `isEnd = true`).

| Word from `ss` | Trie walk | Stop reason | `replace(word)` | `ans` so far |
| --- | --- | --- | --- | --- |
| `"the"` | `'t'` missing at `root` | `!node->child['t']` | `"the"` | `"the"` |
| `"cattle"` | `c -> a -> t*` | `node->isEnd` at `'t'`! | `"cat"` | `"the cat"` |
| `"was"` | `'w'` missing at `root` | `!node->child['w']` | `"was"` | `"the cat was"` |
| `"rattled"` | `r -> a -> t*` | `node->isEnd` at `'t'`! | `"rat"` | `"the cat was rat"` |
| `"by"` | `b -> 'y'` missing | `!node->child['y']` | `"by"` | `"the cat was rat by"` |
| `"the"` | `'t'` missing at `root` | `!node->child['t']` | `"the"` | `"the cat was rat by the"` |
| `"battery"` | `b -> a -> t*` | `node->isEnd` at `'t'`! | `"bat"` | **`"the cat was rat by the bat"`** |

## G. Visual Explanation

```mermaid
flowchart TD
    R["root"] -- "c" --> C["c"] -- "a" --> CA["a"] -- "t" --> CAT["t (isEnd: true)"]
    R -- "b" --> B["b"] -- "a" --> BA["a"] -- "t" --> BAT["t (isEnd: true)"]
    R -- "r" --> RT["r"] -- "a" --> RA["a"] -- "t" --> RAT["t (isEnd: true)"]
```

Each sentence word starts at `root` and stops either on the **first** `isEnd: true` node (returning that shortest root) or on a missing edge (returning the original word).

## H. C++ Solution

```cpp
/*
 * Problem: 648. Replace Words
 * Difficulty: Medium
 * Primary Topic: Trie
 * Approach: Trie storing dictionary roots to replace sentence words
 * Time Complexity: O(D + S)
 * Space Complexity: O(D + S)
 * Link: https://leetcode.com/problems/replace-words/
 */

class Solution {
public:
    struct Node {
        Node* child[26];
        bool isEnd;

        Node() {
            isEnd = false;
            for (int i = 0; i < 26; i++)
                child[i] = nullptr;
        }
    };

    Node* root = new Node();

    void insert(string word) {
        Node* node = root;

        for (char c : word) {
            int i = c - 'a';

            if (!node->child[i])
                node->child[i] = new Node();

            node = node->child[i];
        }

        node->isEnd = true;
    }

    string replace(string word) {
        Node* node = root;
        string ans;

        for (char c : word) {
            int i = c - 'a';

            if (!node->child[i])
                return word;

            node = node->child[i];
            ans += c;

            if (node->isEnd)
                return ans;
        }

        return word;
    }

    string replaceWords(vector<string>& dictionary, string sentence) {
        for (string word : dictionary)
            insert(word);

        stringstream ss(sentence);
        string word, ans;

        while (ss >> word) {
            if (!ans.empty())
                ans += " ";

            ans += replace(word);
        }

        return ans;
    }
};
```

### Code Walkthrough
- `insert` adds every root from `dictionary` into the Trie.
- `replace(word)` walks down the Trie character by character:
  - Missing child → no dictionary root is a prefix of `word` → return `word`.
  - `node->isEnd == true` → immediately return `ans`, guaranteeing the **shortest** matching root.
  - Loop finishes without finding `isEnd` → `word` is only a prefix of a longer root (not a derivative) → return `word`.
- `stringstream ss(sentence)` extracts words cleanly, joining replaced words with single spaces via `if (!ans.empty()) ans += " ";`.

## I. Complexity Analysis

- **Time Complexity:** `O(D + S)`, where `D` is the total number of characters across all words in `dictionary` and `S` is the length of `sentence`. Each character in `dictionary` is inserted once, and each character in `sentence` is parsed and walked in the Trie at most once.
- **Space Complexity:** `O(D + S)` (strictly `O(26 * D + S)` pointers in the Trie plus `O(S)` for the `stringstream` copy and output string, simplifying to `O(D + S)` since `26` is constant).

## J. Key Learnings

- **Main DSA concept:** Trie-based shortest-prefix matching.
- **Key observation:** Returning immediately on the **first** `isEnd == true` node naturally picks the shortest root without needing to sort the dictionary by length!
- **Common mistakes:**
  - Continuing to walk the Trie after hitting `isEnd == true` (replaces with a longer root instead of the shortest).
  - Returning `ans` instead of `word` when the loop ends without hitting `isEnd` (truncates or returns partial matches—here it safely returns `word`).
  - Leaving a trailing space at the end of `ans`.
- **When to reuse this pattern:** Replacing or classifying words by shortest matching dictionary prefix in linear time over the total text length.
- **Similar problems:**
  - [Implement Trie (Prefix Tree)](https://leetcode.com/problems/implement-trie-prefix-tree/) (Medium)
