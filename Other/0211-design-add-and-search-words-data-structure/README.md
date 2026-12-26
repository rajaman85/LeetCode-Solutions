# 211. Design Add and Search Words Data Structure

## A. Problem Overview

| Field | Details |
| --- | --- |
| **Problem #** | 211 |
| **Title** | Design Add and Search Words Data Structure |
| **Difficulty** | Medium |
| **Topics & Patterns** | String, Depth-First Search, Design, Trie |
| **LeetCode URL** | [Design Add and Search Words Data Structure](https://leetcode.com/problems/design-add-and-search-words-data-structure/) |
| **C++ Solution** | [0211-design-add-and-search-words-data-structure.cpp](./0211-design-add-and-search-words-data-structure.cpp) |

## B. Understand the Problem

- **What is given?** A design problem where you must store words and support exact **plus wildcard** lookups.
- **What to implement?** The `WordDictionary` class:
  - `WordDictionary()` — initializes the object.
  - `void addWord(string word)` — adds a lowercase word to the data structure.
  - `bool search(string word)` — returns `true` if any previously added word matches `word`, where `'.'` can match **any single lowercase letter**.
- **Conditions & Constraints:**
  - `1 <= word.length <= 25`.
  - `word` in `addWord` consists of lowercase English letters.
  - `word` in `search` consists of `'.'` or lowercase English letters.
  - There will be **at most `2` dots** in `word` for `search` queries.
  - At most `10^4` calls will be made to `addWord` and `search`.
- **Expected output:** Boolean answers for every `search` query.

## C. Examples

### Example 1
```text
Input
["WordDictionary","addWord","addWord","addWord","search","search","search","search"]
[[],["bad"],["dad"],["mad"],["pad"],["bad"],[".ad"],["b.."]]
Output
[null,null,null,null,false,true,true,true]

Explanation
WordDictionary wordDictionary = new WordDictionary();
wordDictionary.addWord("bad");
wordDictionary.addWord("dad");
wordDictionary.addWord("mad");
wordDictionary.search("pad"); // return False
wordDictionary.search("bad"); // return True
wordDictionary.search(".ad"); // return True
wordDictionary.search("b.."); // return True
```
- `"pad"` fails right at `'p'` (not present under root).
- `"bad"` follows `b -> a -> d` (`isEnd == true`).
- `".ad"` branches at root across existing children `b`, `d`, `m`; the first branch `b -> a -> d` succeeds immediately.
- `"b.."` follows `b`, then tries existing children for the two wildcards, finding `b -> a -> d`.

## D. Brute Force Approach

Store all added words in a list (or bucketed by length). For each `search(word)`, compare character-by-character against every stored word of the same length (treating `'.'` as a wildcard match).

- `addWord`: `O(1)`.
- `search`: `O(W * L)` in the worst case when thousands of words share the same length—slow when `addWord` and `search` total `10^4` calls.

## E. Optimized Approach

- **Main observation:** Build a standard **Trie** (just like [208. Implement Trie](../0208-implement-trie-prefix-tree/README.md)) and upgrade `search` to a **recursive DFS** so it can branch across all non-null children whenever it encounters a `'.'` wildcard!
- **Why it works:**
  - When `word[index]` is a normal letter `'a'..'z'`, there is **only one** child to follow (`node->child[c - 'a']`).
  - When `word[index]` is `'.'`, we iterate `i` from `0` to `25`, recurse **only** into non-null `node->child[i]`, and short-circuit `return true` the moment any branch matches!
  - At the base case `index == word.size()`, we return `node->isEnd` so partial prefixes never falsely match.
- **Note on constraints & C++ style:**
  - Under the problem guarantee of **at most 2 dots**, each search branches at most twice across 26 children (`O(26^2 * L)` worst case rather than general `O(26^L)`).
  - `searchHelper` passes `string& word` by reference (good—avoids copying on every recursive frame!).
  - Minor caveats: `addWord`/`search` take `string` by value (minor copy), and there is no destructor freeing `new TrieNode()` allocations (standard for LeetCode, worth fixing with `unique_ptr` or `~WordDictionary()` in production C++).

## F. Step-by-Step Dry Run

After adding `"bad"`, `"dad"`, `"mad"`, the trie root has 3 children: `b`, `d`, `m`, each leading to `-> a -> d (isEnd = true)`.

Tracing `search(".ad")`:

| Call depth | `index` | `word[index]` | Current `node` | Action | Result |
| --- | --- | --- | --- | --- | --- |
| 0 | `0` | `'.'` | `root` | Scan `i = 0..25`; first non-null is `i = 1` (`'b'`) | Recurse on `b` |
| 1 | `1` | `'a'` | `b` | `b->child['a']` exists | Recurse on `a` |
| 2 | `2` | `'d'` | `a` | `a->child['d']` exists | Recurse on `d` |
| 3 | `3` | (end) | `d` | `index == word.size()` → check `d->isEnd` | **`true`** (bubbles all the way up!) |

Because `b -> a -> d` matches right away, the DFS short-circuits and never even explores `'d'` or `'m'`.

Tracing `search("pad")`: at depth 0, `root->child['p' - 'a']` is `nullptr` → immediately returns **`false`**.

## G. Visual Explanation

```mermaid
flowchart TD
    R["root"] -- "b" --> B["b"]
    R -- "d" --> D["d"]
    R -- "m" --> M["m"]
    B -- "a" --> BA["a"] -- "d" --> BAD["d (isEnd: true)"]
    D -- "a" --> DA["a"] -- "d" --> DAD["d (isEnd: true)"]
    M -- "a" --> MA["a"] -- "d" --> MAD["d (isEnd: true)"]
```

For `search(".ad")`, the `'.'` at index `0` fans out only into existing children (`b`, `d`, `m`). The very first branch (`b -> a -> d`) reaches `isEnd == true` and returns `true` immediately.

## H. C++ Solution

```cpp
/*
 * Problem: 211. Design Add and Search Words Data Structure
 * Difficulty: Medium
 * Primary Topic: Trie / Design
 * Approach: Trie with recursive DFS supporting wildcard '.' matching
 * Time Complexity: O(L) insert, O(26^L) worst search
 * Space Complexity: O(T)
 * Link: https://leetcode.com/problems/design-add-and-search-words-data-structure/
 */

class WordDictionary {
public:
    struct TrieNode {
        TrieNode* child[26];
        bool isEnd;

        TrieNode() {
            isEnd = false;
            for (int i = 0; i < 26; i++)
                child[i] = nullptr;
        }
    };

    TrieNode* root;

    WordDictionary() {
        root = new TrieNode();
    }

    void addWord(string word) {
        TrieNode* node = root;

        for (char c : word) {
            int i = c - 'a';

            if (!node->child[i])
                node->child[i] = new TrieNode();

            node = node->child[i];
        }

        node->isEnd = true;
    }

    bool searchHelper(string& word, int index, TrieNode* node) {
        if (index == word.size())
            return node->isEnd;

        char c = word[index];

        if (c == '.') {
            for (int i = 0; i < 26; i++) {
                if (node->child[i] && searchHelper(word, index + 1, node->child[i]))
                    return true;
            }
            return false;
        }

        int i = c - 'a';

        if (!node->child[i])
            return false;

        return searchHelper(word, index + 1, node->child[i]);
    }

    bool search(string word) {
        return searchHelper(word, 0, root);
    }
};

/**
 * Your WordDictionary object will be instantiated and called as such:
 * WordDictionary* obj = new WordDictionary();
 * obj->addWord(word);
 * bool param_2 = obj->search(word);
 */
```

### Code Walkthrough
- `addWord` is identical to standard Trie insertion, setting `node->isEnd = true` at the final node.
- `searchHelper(word, index, node)` uses `index` to track our current character position in `word`:
  - Base case: `index == word.size()` returns `node->isEnd`.
  - Wildcard case (`c == '.'`): loops through all 26 slots, recursing only into non-null children and returning `true` on the first match.
  - Normal character case: checks `node->child[c - 'a']` directly and recurses one level deeper.

## I. Complexity Analysis

- **Time Complexity:**
  - `addWord(word)`: `O(L)`, where `L = word.length`.
  - `search(word)`: `O(L)` when there are no dots. In general (with arbitrary dots), worst-case is `O(26^L)` (or `O(min(26^d, T) * L)` for `d` dots). Because the problem constraints guarantee **at most `2` dots** per query, worst-case search under the constraints is bounded by `O(26^2 * L) = O(L)` (bounded by `676 * 25` operations per query).
- **Space Complexity:** `O(T)` for the trie nodes (`T` total nodes, each holding 26 pointers), plus `O(L)` recursion call stack depth during `searchHelper`.

## J. Key Learnings

- **Main DSA concept:** Trie augmented with recursive DFS / backtracking for wildcard matching.
- **Key observation:** Wildcards (`'.'`) simply turn a single deterministic Trie edge step into a loop over all non-null children at that node.
- **Common mistakes:**
  - Passing `word` by value in recursive `searchHelper` (wastes copies per call).
  - Returning `true` directly on `index == word.size()` without checking `node->isEnd`.
  - Not checking `if (node->child[i])` before recursing on a wildcard branch (null dereference).
- **When to reuse this pattern:** Dictionary lookups with single-character wildcards, fuzzy spelling matching (edit distance 1), or regex prefix pruning.
- **Similar problems:**
  - [Implement Trie (Prefix Tree)](https://leetcode.com/problems/implement-trie-prefix-tree/) (Medium)
  - [Prefix and Suffix Search](https://leetcode.com/problems/prefix-and-suffix-search/) (Hard)
  - [Match Substring After Replacement](https://leetcode.com/problems/match-substring-after-replacement/) (Hard)
  - [Sum of Prefix Scores of Strings](https://leetcode.com/problems/sum-of-prefix-scores-of-strings/) (Hard)
