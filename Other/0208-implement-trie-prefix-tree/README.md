# 208. Implement Trie (Prefix Tree)

## A. Problem Overview

| Field | Details |
| --- | --- |
| **Problem #** | 208 |
| **Title** | Implement Trie (Prefix Tree) |
| **Difficulty** | Medium |
| **Topics & Patterns** | Hash Table, String, Design, Trie |
| **LeetCode URL** | [Implement Trie (Prefix Tree)](https://leetcode.com/problems/implement-trie-prefix-tree/) |
| **C++ Solution** | [0208-implement-trie-prefix-tree.cpp](./0208-implement-trie-prefix-tree.cpp) |
| **Visualization** | [Open interactive visualization](./visualization.html) |

## B. Understand the Problem

- **What is given?** A stream of design-class operations to build and query a **Trie (prefix tree)** storing lowercase English strings.
- **What to implement?** The `Trie` class with four methods:
  - `Trie()` — initializes an empty trie object.
  - `void insert(string word)` — inserts `word` into the trie.
  - `bool search(string word)` — returns `true` iff the exact string `word` was previously inserted.
  - `bool startsWith(string prefix)` — returns `true` iff there is at least one previously inserted word beginning with `prefix`.
- **Conditions & Constraints:**
  - `1 <= word.length, prefix.length <= 2000`.
  - `word` and `prefix` consist only of lowercase English letters (`'a'`–`'z'`).
  - At most `3 * 10^4` calls in total will be made to `insert`, `search`, and `startsWith`.
- **Expected output:** Return values matching the sequence of method calls.

## C. Examples

### Example 1
```text
Input
["Trie", "insert", "search", "search", "startsWith", "insert", "search"]
[[], ["apple"], ["apple"], ["app"], ["app"], ["app"], ["app"]]
Output
[null, null, true, false, true, null, true]

Explanation
Trie trie = new Trie();
trie.insert("apple");
trie.search("apple");   // return True
trie.search("app");     // return False
trie.startsWith("app"); // return True
trie.insert("app");
trie.search("app");     // return True
```
- After inserting `"apple"`, `"app"` is a valid **prefix** (`startsWith("app") == true`) but **not** yet a complete word (`search("app") == false`). Once `"app"` is explicitly inserted, `isEnd` at the `'p'` node becomes `true`, so `search("app")` returns `true`.

## D. Brute Force Approach

Store all inserted words in a `vector<string>`:
- `insert(word)`: `O(1)` amortized.
- `search(word)`: scan every stored word → `O(W * L)` where `W` is the number of words.
- `startsWith(prefix)`: scan every stored word comparing prefixes → `O(W * L)`.

Using an `unordered_set<string>` makes `search` `O(L)` average, **but `startsWith` still requires scanning all words (`O(W * L)`)** unless you also store every prefix separately (wasting huge memory). A Trie natively shares common prefixes and answers **both** queries in strict `O(L)` time.

## E. Optimized Approach

- **Main observation:** Strings that share a common prefix can share the same path from a single `root` node—one edge per character!
- **Data structures:**
  - Each `Node` stores:
    - `Node* child[26]` — direct array index for `'a'`..`'z'` (`i = c - 'a'`), initialized to `nullptr`.
    - `bool isEnd` — `true` if a complete inserted word ends at this node (distinguishes `"app"` the prefix from `"app"` the word).
- **Why it works:**
  - `insert(word)`: walk character by character from `root`; create a missing child node if needed; set `node->isEnd = true` at the final node.
  - `search(word)`: walk character by character; if any link is `nullptr`, return `false`; at the end return `node->isEnd`.
  - `startsWith(prefix)`: identical walk to `search`, except return `true` as soon as the prefix path completes (ignoring `isEnd`).
- **Memory note (C++ caveat):** This solution allocates nodes with `new Node()` and does not define a destructor (`~Trie()`). That is standard for LeetCode online judge submissions, though production C++ should recursively delete nodes or use `std::unique_ptr<Node>`.

## F. Step-by-Step Dry Run

Tracing **Example 1** operations:

| Op # | Call | Path traversed | Action / node created | `isEnd` checked/set | Return |
| --- | --- | --- | --- | --- | --- |
| 1 | `Trie()` | — | Create empty `root` | `root.isEnd = false` | `null` |
| 2 | `insert("apple")` | `root -> a -> p -> p -> l -> e` | Create 5 nodes `a, p, p, l, e` | `e.isEnd = true` | `null` |
| 3 | `search("apple")` | `root -> a -> p -> p -> l -> e` | All edges exist | `e.isEnd == true` | **`true`** |
| 4 | `search("app")` | `root -> a -> p -> p` | All edges exist | 2nd `p.isEnd == false` | **`false`** |
| 5 | `startsWith("app")` | `root -> a -> p -> p` | All edges exist | Not checked | **`true`** |
| 6 | `insert("app")` | `root -> a -> p -> p` | Reuse existing 3 nodes! | 2nd `p.isEnd = true` | `null` |
| 7 | `search("app")` | `root -> a -> p -> p` | All edges exist | 2nd `p.isEnd == true` | **`true`** |

## G. Visual Explanation

```mermaid
flowchart TD
    R["root"] -- "a" --> A["a"]
    A -- "p" --> P1["p"]
    P1 -- "p" --> P2["p (isEnd: true after insert app)"]
    P2 -- "l" --> L["l"]
    L -- "e" --> E["e (isEnd: true)"]
```

Notice how `"app"` and `"apple"` share the exact same prefix chain `root -> a -> p -> p`. The `isEnd` boolean is what separates a mere prefix from a full stored word.

[Open interactive visualization](./visualization.html)

## H. C++ Solution

```cpp
/*
 * Problem: 208. Implement Trie (Prefix Tree)
 * Difficulty: Medium
 * Primary Topic: Trie / Design
 * Approach: Prefix tree with 26-pointer child arrays per node
 * Time Complexity: O(L) per op
 * Space Complexity: O(T)
 * Link: https://leetcode.com/problems/implement-trie-prefix-tree/
 */

class Trie {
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

    Node* root;

    Trie() {
        root = new Node();
    }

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

    bool search(string word) {
        Node* node = root;

        for (char c : word) {
            int i = c - 'a';

            if (!node->child[i])
                return false;

            node = node->child[i];
        }

        return node->isEnd;
    }

    bool startsWith(string prefix) {
        Node* node = root;

        for (char c : prefix) {
            int i = c - 'a';

            if (!node->child[i])
                return false;

            node = node->child[i];
        }

        return true;
    }
};
```

### Code Walkthrough
- `struct Node` stores a fixed array of `26` child pointers (guaranteeing `O(1)` character lookup with no hashing overhead) and an `isEnd` flag.
- `int i = c - 'a';` maps `'a'..'z'` to array indices `0..25`.
- `insert` allocates new nodes lazily only when a branch doesn't exist yet, then marks `node->isEnd = true`.
- `search` and `startsWith` share identical traversal logic; the only difference is the final line (`return node->isEnd;` vs `return true;`).

## I. Complexity Analysis

- **Time Complexity:** `O(L)` per `insert`, `search`, or `startsWith` call, where `L` is the length of `word` or `prefix`. Each character does `O(1)` array indexing.
- **Space Complexity:** `O(T)` (specifically `O(26 * T)` pointers, which simplifies to `O(T)` since `26` is constant), where `T` is the total number of nodes created (at most the sum of lengths of all inserted words, and often much less when words share prefixes).

## J. Key Learnings

- **Main DSA concept:** Trie (Prefix Tree) with fixed-size alphabet arrays.
- **Key observation:** Storing words character-by-character along tree paths makes both exact lookup and prefix lookup `O(L)` independent of dictionary size.
- **Common mistakes:**
  - Forgetting to initialize `child[i] = nullptr` and `isEnd = false` in `Node`'s constructor (causes garbage pointers and segfaults).
  - Returning `true` instead of `node->isEnd` inside `search(word)`.
  - Forgetting that `insert("app")` after `insert("apple")` does not create new nodes—it only flips `isEnd = true` on an existing node.
- **When to reuse this pattern:** Autocomplete, spellcheckers, word-root replacement, wildcard search, and longest-common-prefix problems.
- **Similar problems:**
  - [Design Add and Search Words Data Structure](https://leetcode.com/problems/design-add-and-search-words-data-structure/) (Medium)
  - [Design Search Autocomplete System](https://leetcode.com/problems/design-search-autocomplete-system/) (Hard)
  - [Replace Words](https://leetcode.com/problems/replace-words/) (Medium)
  - [Implement Magic Dictionary](https://leetcode.com/problems/implement-magic-dictionary/) (Medium)
