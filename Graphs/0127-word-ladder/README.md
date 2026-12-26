# 127. Word Ladder

## A. Problem Overview

- **Problem #:** 127
- **Title:** Word Ladder
- **Difficulty:** Hard
- **Topics & Patterns:** Hash Table, String, Breadth-First Search (BFS), Bidirectional Search
- **LeetCode URL:** [https://leetcode.com/problems/word-ladder/](https://leetcode.com/problems/word-ladder/)
- **C++ Solution:** [0127-word-ladder.cpp](./0127-word-ladder.cpp)

## B. Understand the Problem

- **What is given?**
  - A `beginWord`, an `endWord`, and a dictionary `wordList` of unique words (all same length `L`, lowercase English letters, `beginWord != endWord`).
  - `beginWord` does not have to appear in `wordList`, but `endWord` must.
- **What do we need to find?**
  - The **number of words** in the shortest transformation sequence from `beginWord` to `endWord`.
- **Conditions:**
  - Every step changes **exactly one character**.
  - Every transformed word after `beginWord` must exist in `wordList`.
  - If no valid sequence exists, return `0`.
- **Expected output:**
  - An integer representing the shortest sequence length (counting both `beginWord` and `endWord`), or `0`.

## C. Examples

### Example 1

```
Input: beginWord = "hit", endWord = "cog", wordList = ["hot","dot","dog","lot","log","cog"]
Output: 5
Explanation: One shortest transformation sequence is "hit" -> "hot" -> "dot" -> "dog" -> cog", which is 5 words long.
```

Each arrow changes exactly one letter: `h->o` (`hit`->`hot`), `h->d` (`hot`->`dot`), `t->g` (`dot`->`dog`), `d->c` (`dog`->`cog`). Total words = `5`.

### Example 2

```
Input: beginWord = "hit", endWord = "cog", wordList = ["hot","dot","dog","lot","log"]
Output: 0
Explanation: The endWord "cog" is not in wordList, therefore there is no valid transformation sequence.
```

Since `"cog"` is absent from `wordList`, no transformation can ever end on it.

### Constraints

- `1 <= beginWord.length <= 10`
- `endWord.length == beginWord.length`
- `1 <= wordList.length <= 5000`
- `wordList[i].length == beginWord.length`
- `beginWord`, `endWord`, and `wordList[i]` consist of lowercase English letters.
- `beginWord != endWord`
- All the words in `wordList` are unique.

## D. Brute Force Approach

1. Build an explicit graph by comparing every pair of words `(wordList[i], wordList[j])` in `O(N^2 * L)` to check if they differ by 1 letter.
2. Or run **DFS** exploring all possible transformation chains and keeping the minimum length.

- **Time Complexity:** `O(N!)` for naive DFS; even comparing all word pairs takes `O(N^2 * L)`, which with `N = 5000, L = 10` is `~2.5 * 10^8` operations.
- **Space Complexity:** `O(N^2)` for an explicit adjacency list of dense graphs.
- **Why optimization is needed:** We only care about the **shortest** path in an unweighted graph (so BFS beats DFS), and mutating each position `'a'..'z'` generates at most `26 * L = 260` candidates per word instead of comparing against all `5000` words!

## E. Optimized Approach

- **Main observation:** Each word is a vertex in an unweighted graph, and two vertices share an edge if they differ by 1 letter. The shortest transformation sequence is simply the **shortest path** found by **BFS**.
- **Generating neighbors efficiently:** Because `L <= 10` and the alphabet has only 26 letters, replacing each position `i` with `'a'..'z'` and checking an `unordered_set` takes `O(26 * L)` checks per word — far faster than scanning all `N` words.
- **Data structures:**
  - `unordered_set<string> dict` for fast dictionary lookups.
  - `unordered_set<string> visited` so each word is queued at most once (at its shortest distance).
  - `queue<pair<string, int>> q` storing `{word, steps}`, starting at `{beginWord, 1}`.
- **Why it works:** BFS processes nodes in strictly non-decreasing order of `steps`. The very first time `word == endWord` is popped, `steps` is guaranteed to be minimal.
- **Alternative optimization:** **Bidirectional BFS** (searching simultaneously from `beginWord` and `endWord` and always expanding the smaller frontier) reduces the branching factor significantly in worst-case graphs, while preserving exact shortest-path correctness.

## F. Step-by-Step Dry Run

Input: `beginWord = "hit"`, `endWord = "cog"`, `wordList = ["hot","dot","dog","lot","log","cog"]`

| Step | Popped `{word, steps}` | Valid unvisited neighbors | `visited` added | Queue after pop & push |
| :---: | :--- | :--- | :--- | :--- |
| Init | — | — | `{"hit"}` | `[("hit",1)]` |
| 1 | `("hit", 1)` | `"hot"` | `{"hot"}` | `[("hot",2)]` |
| 2 | `("hot", 2)` | `"dot"`, `"lot"` | `{"dot","lot"}` | `[("dot",3), ("lot",3)]` |
| 3 | `("dot", 3)` | `"dog"` (`"lot"` already visited) | `{"dog"}` | `[("lot",3), ("dog",4)]` |
| 4 | `("lot", 3)` | `"log"` (`"dot"` already visited) | `{"log"}` | `[("dog",4), ("log",4)]` |
| 5 | `("dog", 4)` | `"cog"` (`"log"` already visited) | `{"cog"}` | `[("log",4), ("cog",5)]` |
| 6 | `("log", 4)` | none (`"cog"` already visited) | — | `[("cog",5)]` |
| 7 | `("cog", 5)` | Matches `endWord` -> **return `5`** | — | — |

**Output:** `5`

## G. Visual Explanation

```mermaid
flowchart LR
    HIT["hit (step 1)"] --> HOT["hot (step 2)"]
    HOT --> DOT["dot (step 3)"]
    HOT --> LOT["lot (step 3)"]
    DOT --> DOG["dog (step 4)"]
    LOT --> LOG["log (step 4)"]
    DOG --> COG["cog (step 5)"]
    LOG --> COG
```

BFS visits words ring by ring outward from `"hit"`. Even though both `"dog"` and `"log"` can reach `"cog"`, `"cog"` is inserted into `visited` when `"dog"` finds it at step 5, so `"log"` skips it and the first time `"cog"` is popped we immediately return `5`.

## H. C++ Solution

```cpp
/*
 * Problem: 127. Word Ladder
 * Difficulty: Hard
 * Primary Topic: Graphs
 * Approach: BFS exploring single-character transformations for shortest path
 * Time Complexity: O(N * L * 26)
 * Space Complexity: O(N * L)
 * Link: https://leetcode.com/problems/word-ladder/
 */

class Solution {
public:
    int ladderLength(string beginWord, string endWord, vector<string>& wordList) {
        unordered_set<string> dict(wordList.begin(), wordList.end());

        if (!dict.count(endWord)) return 0;

        queue<pair<string, int>> q;
        q.push({beginWord, 1});

        unordered_set<string> visited;
        visited.insert(beginWord);

        while (!q.empty()) {
            auto [word, steps] = q.front();
            q.pop();

            if (word == endWord)
                return steps;

            for (int i = 0; i < word.size(); i++) {
                string next = word;

                for (char c = 'a'; c <= 'z'; c++) {
                    if (c == word[i]) continue;

                    next[i] = c;

                    if (dict.count(next) && !visited.count(next)) {
                        visited.insert(next);
                        q.push({next, steps + 1});
                    }
                }
            }
        }

        return 0;
    }
};
```

### Code Breakdown

- **Early check:** `if (!dict.count(endWord)) return 0;` exits immediately when the target word is not reachable.
- **Step counting:** Starting at `{beginWord, 1}` counts **words** (not edges), matching the problem definition.
- **Character mutation loop:** Changing one index `i` across `'a'..'z'` (skipping `word[i]` itself) generates every 1-edit neighbor without comparing against all words in `dict`.
- **Mark visited on push:** Inserting `next` into `visited` as soon as it is queued prevents duplicate queue entries and redundant work.
- **No-solution fallback:** If the queue empties without popping `endWord`, the target is disconnected and we return `0`.

## I. Complexity Analysis

Let `N = wordList.length` and `L = beginWord.length`.

- **Time Complexity:** `O(N * L^2 * 26)` (summarized as `O(N * L * 26)` in the file header if hashing/comparing length-`L` strings is folded into a unit operation).
  - *Why:* Each of the at most `N + 1` words is dequeued once. For each word, we try `L * 25` character mutations and perform hash-set lookups (`O(L)` each to hash the string).
- **Space Complexity:** `O(N * L)`.
  - *Why:* `dict`, `visited`, and the BFS queue `q` each store at most `O(N)` words of length `L`.

## J. Key Learnings

- **Main DSA concept:** **Shortest path in an implicit unweighted graph** via BFS.
- **Key observation:** When alphabet size (`26`) and word length (`L`) are small, generating neighbors by mutating characters (`O(26 * L)`) beats checking all pairs (`O(N * L)`).
- **Common mistakes:**
  - Starting `steps` at `0` instead of `1` (returning edge count instead of word count).
  - Marking `visited` on **pop** instead of on **push**, which causes duplicate entries and TLE.
  - Forgetting to verify `endWord` is in `wordList`.
- **When to reuse this pattern:** Minimum number of single-character/single-state transitions (gene mutations, lock combinations, word games).
- **Similar problems:**
  - [Word Ladder II](https://leetcode.com/problems/word-ladder-ii/) (Hard)
  - [Minimum Genetic Mutation](https://leetcode.com/problems/minimum-genetic-mutation/) (Medium)
  - [Words Within Two Edits of Dictionary](https://leetcode.com/problems/words-within-two-edits-of-dictionary/) (Medium)
