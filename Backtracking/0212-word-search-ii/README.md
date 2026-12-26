# 212. Word Search II

## A. Problem Overview

- **Problem #:** 212
- **Title:** Word Search II
- **Difficulty:** Hard
- **Topics & Patterns:** Array, String, Backtracking, Trie, Matrix
- **LeetCode URL:** [https://leetcode.com/problems/word-search-ii/](https://leetcode.com/problems/word-search-ii/)
- **C++ Solution File:** [0212-word-search-ii.cpp](./0212-word-search-ii.cpp)

## B. Understand the Problem

- **What is given?** An `m x n` grid of lowercase English letters (`board`) and a list of unique lowercase strings (`words`).
- **What to find?** **All strings from `words`** that can be formed on `board`.
- **Conditions:**
  - Words are formed by walking through sequentially adjacent cells (up, down, left, right — no diagonals).
  - The same cell **cannot** be used more than once within a single word.
  - Up to `3 * 10^4` words can be queried against the same board!
- **Constraints:**
  - `m == board.length`
  - `n == board[i].length`
  - `1 <= m, n <= 12`
  - `board[i][j]` is a lowercase English letter.
  - `1 <= words.length <= 3 * 10^(4)`
  - `1 <= words[i].length <= 10`
  - `words[i]` consists of lowercase English letters.
  - All the strings of `words` are unique.
- **Expected output:** `vector<string>` containing every word found on the board (each at most once, in any order).

## C. Examples

### Example 1

```text
Input: board = [["o","a","a","n"],["e","t","a","e"],["i","h","k","r"],["i","f","l","v"]], words = ["oath","pea","eat","rain"]
Output: ["eat","oath"]
```

Explanation:
- `"oath"` follows `(0,0) 'o' -> (0,1) 'a' -> (1,1) 't' -> (2,1) 'h'`.
- `"eat"` follows `(1,3) 'e' -> (1,2) 'a' -> (1,1) 't'`.
- `"pea"` and `"rain"` cannot be formed from adjacent unused cells on the board.

### Example 2

```text
Input: board = [["a","b"],["c","d"]], words = ["abcb"]
Output: []
```

Explanation: Forming `"abcb"` would require reusing cell `(0,1) 'b'`, which is forbidden.

## D. Brute Force Approach

Run single-word DFS ([Word Search #79]) independently for **each** word in `words`, trying every starting cell `(i, j)`.

- **Time Complexity:** `O(W * m * n * 4 * 3^(L - 1))`, where `W = words.length` (up to `30,000`) and `L` is max word length (`10`).
- **Space Complexity:** `O(L)` recursion stack.
- **Why optimization is needed:** Many words share prefixes (like `"oat"`, `"oath"`, `"oaths"`). Searching them one by one repeatedly walks the exact same board paths and times out badly when `W = 30,000`.

## E. Optimized Approach

Combine a **Trie (Prefix Tree)** with **Grid Backtracking**:

1. **Insert all words into a Trie.** Each `TrieNode` stores `child[26]` and `string word` (non-empty only at nodes where a complete dictionary word ends).
2. **Start a single DFS from every cell `(i, j)` of the board** passing `root`.
3. **Instant prefix pruning:** If `board[r][c] == '#'` (already visited on current path) or `!node->child[ch - 'a']` (no dictionary word continues with this letter), return immediately!
4. **Match & deduplicate in `O(1)`:** Advance `node = node->child[ch - 'a']`. If `node->word != ""`:
   - Push `node->word` to `ans`.
   - Clear **`node->word = ""`** so the same word is never added twice even if found via another path on the board!
   - **Keep exploring** its children (because a longer word like `"oath"` might extend a match like `"oat"`!).
5. **In-place visited marker:** Temporarily overwrite `board[r][c] = '#'`, recurse in all 4 in-bounds directions, then restore `board[r][c] = ch`.

- **Beginner intuition:** Instead of searching the grid once per word, walk the grid while holding the entire dictionary open as a prefix tree. The instant the letters along your path don't start *any* word in the dictionary, turn back.
- **Note on stronger optimization & code caveats:**
  - Classic **Trie leaf pruning** deletes child pointers once a leaf node has been matched and has no remaining children, dramatically speeding up boards with thousands of matches. The submitted solution clears `node->word` (preventing duplicate answers) without deleting exhausted nodes.
  - Also, `TrieNode* root = new TrieNode();` has no destructor (minor heap leak in long-running programs) and isn't reset if `findWords` were called twice on the same `Solution` object. Finally, `insert(string word)` and `for (string word : words)` copy strings by value instead of `const string&`.

## F. Step-by-Step Dry Run

Tracing **Example 1**: `words = ["oath", "pea", "eat", "rain"]` on board:

```text
Row 0: o  a  a  n
Row 1: e  t  a  e
Row 2: i  h  k  r
Row 3: i  f  l  v
```

Trie root has children: `'o' -> "oath"`, `'p' -> "pea"`, `'e' -> "eat"`, `'r' -> "rain"`.

| Starting Cell | Path Taken | Trie Check | Action / Outcome |
| :---: | :--- | :--- | :--- |
| `(0, 0) 'o'` | `(0,0) 'o' -> (0,1) 'a' -> (1,1) 't' -> (2,1) 'h'` | Matches `"oath"` | **Save `"oath"`**, clear `node->word = ""` |
| `(0, 1) 'a'` | — | `'a'` not in `root->child` | Pruned immediately |
| `(0, 2) 'a'` | — | `'a'` not in `root->child` | Pruned immediately |
| `(0, 3) 'n'` | — | `'n'` not in `root->child` | Pruned immediately |
| `(1, 0) 'e'` | `(1,0) 'e'` -> neighbors `'o','t','i'` | `'t'` not in `'e'->child` (needs `'a'`) | Backtrack, no match |
| `(1, 3) 'e'` | `(1,3) 'e' -> (1,2) 'a' -> (1,1) 't'` | Matches `"eat"` | **Save `"eat"`**, clear `node->word = ""` |
| `(2, 3) 'r'` | `(2,3) 'r'` -> neighbors `'e','k','v'` | None equals `'a'` | Backtrack, no match |
| All other cells | — | Not in `root->child` (or no neighbor fits) | Pruned immediately |

Final output: `["oath", "eat"]` (any order allowed; matches `["eat", "oath"]`).

## G. Visual Explanation

```mermaid
flowchart TD
    R["Trie root"] --> O["o"]
    R --> P["p"]
    R --> E["e"]
    R --> RN["r"]
    O --> OA["a"] --> OAT["t"] --> OATH["h (word='oath')"]
    P --> PE["e"] --> PEA["a (word='pea')"]
    E --> EA["a"] --> EAT["t (word='eat')"]
    RN --> RA["a"] --> RAI["i"] --> RAIN["n (word='rain')"]
```

```mermaid
flowchart LR
    S["Start dfs(r, c, node)"] --> C{"ch == '#' or no Trie child?"}
    C -->|"Yes"| X["return (prune)"]
    C -->|"No"| N["node = node->child[ch]"]
    N --> M{"node->word != ''?"}
    M -->|"Yes"| A["Push word, set word = ''"]
    M -->|"No"| V["Mark board[r][c] = '#'"]
    A --> V
    V --> D["Recurse 4 neighbors (in bounds)"]
    D --> U["Restore board[r][c] = ch"]
```

The Trie merges all word prefixes into a single tree, while DFS walks the grid and prunes dead prefixes immediately.

## H. C++ Solution

```cpp
/*
 * Problem: 212. Word Search II
 * Difficulty: Hard
 * Primary Topic: Backtracking
 * Approach: Build Trie of words and backtrack across the board pruning matches
 * Time Complexity: O(m * n * 4 * 3^(L-1))
 * Space Complexity: O(T)
 * Link: https://leetcode.com/problems/word-search-ii/
 */

class Solution {
public:
    struct TrieNode {
        TrieNode* child[26] = {};
        string word = "";
    };

    TrieNode* root = new TrieNode();

    void insert(string word) {
        TrieNode* node = root;

        for (char c : word) {
            int i = c - 'a';

            if (!node->child[i])
                node->child[i] = new TrieNode();

            node = node->child[i];
        }

        node->word = word;
    }

    void dfs(vector<vector<char>>& board, int r, int c, TrieNode* node, vector<string>& ans) {
        char ch = board[r][c];

        if (ch == '#' || !node->child[ch - 'a'])
            return;

        node = node->child[ch - 'a'];

        if (node->word != "") {
            ans.push_back(node->word);
            node->word = "";
        }

        board[r][c] = '#';

        int m = board.size();
        int n = board[0].size();

        if (r > 0) dfs(board, r - 1, c, node, ans);
        if (r < m - 1) dfs(board, r + 1, c, node, ans);
        if (c > 0) dfs(board, r, c - 1, node, ans);
        if (c < n - 1) dfs(board, r, c + 1, node, ans);

        board[r][c] = ch;
    }

    vector<string> findWords(vector<vector<char>>& board, vector<string>& words) {
        for (string word : words)
            insert(word);

        vector<string> ans;

        int m = board.size();
        int n = board[0].size();

        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                dfs(board, i, j, root, ans);
            }
        }

        return ans;
    }
};
```

### Code Breakdown

- **`struct TrieNode`:** Fixed 26-pointer array for lowercase `'a'`–`'z'` plus `word` string so we don't even have to pass or rebuild the current string during DFS.
- **`insert(word)`:** Inserts each word into the Trie in `O(word.length)`.
- **`dfs(...)`:**
  - Checks `ch == '#' || !node->child[ch - 'a']` first to prune immediately.
  - Records `node->word` and clears it to `""` to prevent duplicates without stopping deeper exploration (handles prefix pairs like `"app"` and `"apple"`).
  - Uses `'#'` sentinel on `board` instead of a separate `visited` matrix, then restores `ch`.
- **Minor implementation notes:** Passing `const string&` to `insert` avoids unnecessary copies; freeing allocated `TrieNode`s (or storing nodes in a `vector<TrieNode>`) prevents memory leaks and ensures clean state across repeated `findWords` calls.

## I. Complexity Analysis

Let `m, n` be the board dimensions, `L` be the maximum word length, and `T` be the total number of characters across all words in `words`.

- **Time Complexity:** `O(T + m * n * 4 * 3^(L - 1))` (file header lists the DFS term `O(m * n * 4 * 3^(L - 1))`, omitting the `O(T)` Trie construction cost).
  - Building the Trie takes `O(T)`.
  - Starting from each of the `m * n` cells, the first step has at most `4` directions and every subsequent step has at most `3` (cannot step back onto the `'#'` cell we came from), bounded by depth `L`.
- **Space Complexity:** `O(T + L)` (file header lists `O(T)` since `L <= T` when any word has length `L`).
  - The Trie holds at most `T` nodes (each with 26 pointers), and the DFS call stack reaches depth at most `L`.

## J. Key Learnings

- **Main DSA concept:** Trie-guided grid backtracking (multi-pattern prefix pruning).
- **Key observation:** Storing the full `word` at terminal Trie nodes eliminates string concatenation during backtracking AND lets you deduplicate in `O(1)` by setting `node->word = ""`.
- **Common mistakes:**
  - Returning immediately after finding a word instead of continuing DFS (misses words that share a matched word as a prefix, like `"oath"` after `"oat"`).
  - Forgetting to restore `board[r][c] = ch` when backtracking.
  - Not clearing `node->word = ""`, leading to duplicate entries in `ans`.
  - Checking `r, c` out of bounds instead of guarding recursive calls.
- **When to reuse this pattern:** Searching a 2D board or graph simultaneously for many dictionary words (Boggle solvers, Scrabble helpers).
- **Similar problems:**
  - [Word Search](https://leetcode.com/problems/word-search/) (Medium)
  - [Unique Paths III](https://leetcode.com/problems/unique-paths-iii/) (Hard)
  - [Encrypt and Decrypt Strings](https://leetcode.com/problems/encrypt-and-decrypt-strings/) (Hard)
