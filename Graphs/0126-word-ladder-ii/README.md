# 126. Word Ladder II

## A. Problem Overview

- **Problem #:** 126
- **Title:** Word Ladder II
- **Difficulty:** Hard
- **Topics & Patterns:** Hash Table, String, Backtracking, Breadth-First Search (BFS), Bidirectional Search, Shortest-Path DAG
- **LeetCode URL:** [https://leetcode.com/problems/word-ladder-ii/](https://leetcode.com/problems/word-ladder-ii/)
- **C++ Solution:** [0126-word-ladder-ii.cpp](./0126-word-ladder-ii.cpp)

## B. Understand the Problem

- **What is given?**
  - A starting word `beginWord` and a target word `endWord` (both of the same length `L`, lowercase English letters, and `beginWord != endWord`).
  - A dictionary `wordList` of unique words of length `L`. Note that `beginWord` does not need to be in `wordList`, but `endWord` must be.
- **What do we need to find?**
  - **All** shortest transformation sequences from `beginWord` to `endWord`.
- **Conditions:**
  - Every adjacent pair of words in a sequence differs by **exactly one letter**.
  - Every intermediate word `s1, s2, ..., sk` (including `sk == endWord`) must exist in `wordList`.
  - Only sequences of the **minimum possible length** are allowed.
- **Expected output:**
  - A `vector<vector<string>>` containing every shortest sequence `[beginWord, s1, s2, ..., endWord]`, or an empty list `{}` if no valid transformation exists.

## C. Examples

### Example 1

```
Input: beginWord = "hit", endWord = "cog", wordList = ["hot","dot","dog","lot","log","cog"]
Output: [["hit","hot","dot","dog","cog"],["hit","hot","lot","log","cog"]]
Explanation: There are 2 shortest transformation sequences:
"hit" -> "hot" -> "dot" -> "dog" -> "cog"
"hit" -> "hot" -> "lot" -> "log" -> "cog"
```

Both sequences have length 5 (4 single-letter edits), and no shorter sequence connects `"hit"` to `"cog"`.

### Example 2

```
Input: beginWord = "hit", endWord = "cog", wordList = ["hot","dot","dog","lot","log"]
Output: []
Explanation: The endWord "cog" is not in wordList, therefore there is no valid transformation sequence.
```

Because `endWord` is missing from `wordList`, we can immediately return `{}` without searching.

### Constraints

- `1 <= beginWord.length <= 5`
- `endWord.length == beginWord.length`
- `1 <= wordList.length <= 500`
- `wordList[i].length == beginWord.length`
- `beginWord`, `endWord`, and `wordList[i]` consist of lowercase English letters.
- `beginWord != endWord`
- All the words in `wordList` are unique.
- The sum of all shortest transformation sequences does not exceed `10^5`.

## D. Brute Force Approach

1. Run **DFS / Backtracking** starting from `beginWord`, trying all unvisited dictionary words that differ by 1 letter.
2. Track every complete path that reaches `endWord` and keep only those with the minimum length found so far.

- **Time Complexity:** Exponential — in the worst case, exploring all simple paths through `N` words takes `O(N!)` time.
- **Space Complexity:** `O(N * L)` for recursion and path tracking, plus output storage.
- **Why optimization is needed:** DFS wanders down long dead ends and revisits the same words via longer paths. Even storing **full paths inside a BFS queue** wastes huge memory and time copying partial sequences for branches that never reach `endWord`.

## E. Optimized Approach

- **Main observation:** Think of words as nodes in an unweighted graph where an edge connects two words differing by one character. **BFS** discovers nodes in exact non-decreasing order of distance from `beginWord`, so the first level that reaches `endWord` defines the shortest length.
- **The key trick (Parent DAG + Backward DFS):**
  1. Instead of pushing full paths into the queue, record a `parent` map: `parent[next].push_back(word)` for every edge along a shortest path.
  2. **Defer marking `visited` until the entire BFS level finishes** (using `levelVisited`). That way, if two different words at level `d` both transition to the same word `next` at level `d + 1`, **both** are recorded as parents of `next`, while nodes from earlier levels (`<= d`) are already in `visited` and skipped.
  3. Stop expanding levels once `found == true` (after finishing the current level so all shortest paths into `endWord` are captured).
  4. Run **DFS backward from `endWord` to `beginWord`** using `parent`. Starting from `endWord` guarantees every recursive branch belongs to a valid shortest path — zero dead ends!
- **Data structures:**
  - `unordered_set<string> dict` for `O(1)` average dictionary lookup.
  - `queue<string> q` for level-by-level BFS.
  - `unordered_set<string> visited` and per-level `levelVisited`.
  - `unordered_map<string, vector<string>> parent` storing the shortest-path DAG (with reversed edges).
- **Beginner intuition:** Phase 1 builds a "shortest-path road map" pointing backward toward `"hit"`. Phase 2 simply walks backward from `"cog"` along those arrows and reverses each collected route.
- **Alternative optimization:** **Bidirectional BFS** (expanding from both `beginWord` and `endWord`, always advancing the smaller frontier) can further reduce explored states on large dense dictionaries, though single-source BFS already passes comfortably under `N <= 500, L <= 5`.

## F. Step-by-Step Dry Run

Input: `beginWord = "hit"`, `endWord = "cog"`, `wordList = ["hot","dot","dog","lot","log","cog"]`

### Phase 1: Level-by-Level BFS

| Level | `visited` at start | Popped `word` | Valid `next` with `!visited.count(next)` | `levelVisited` after level | `parent` updates | `found` |
| :---: | :--- | :--- | :--- | :--- | :--- | :---: |
| Init | `{"hit"}` | — | — | — | — | `false` |
| 0 | `{"hit"}` | `"hit"` | `"hot"` | `{"hot"}` | `parent["hot"] = ["hit"]` | `false` |
| 1 | `{"hit","hot"}` | `"hot"` | `"dot"`, `"lot"` | `{"dot","lot"}` | `parent["dot"] = ["hot"]`, `parent["lot"] = ["hot"]` | `false` |
| 2 | `{"hit","hot","dot","lot"}` | `"dot"`, `"lot"` | `"dog"` (from `"dot"`), `"log"` (from `"lot"`) | `{"dog","log"}` | `parent["dog"] = ["dot"]`, `parent["log"] = ["lot"]` | `false` |
| 3 | `{"hit","hot","dot","lot","dog","log"}` | `"dog"`, `"log"` | `"cog"` (from `"dog"`), `"cog"` (from `"log"`) | `{"cog"}` | `parent["cog"] = ["dog","log"]` | `true` |

Notice why `"dot" -> "lot"` is safely skipped at Level 2: both `"dot"` and `"lot"` were already added to `visited` at the **end of Level 1**. At Level 3, `"cog"` is discovered twice (from `"dog"` and `"log"`), so `levelVisited` keeps `"cog"` deduplicated while `parent["cog"]` records **both** parents. Because `found == true`, the BFS loop terminates after finishing Level 3.

### Phase 2: Backward DFS from `"cog"` to `"hit"`

| Call | `word` | `path` (reversed order) | Action |
| :---: | :--- | :--- | :--- |
| 1 | `"cog"` | `["cog"]` | Recurse on parents `"dog"`, `"log"` |
| 2 | `"dog"` | `["cog","dog"]` | Recurse on parent `"dot"` |
| 3 | `"dot"` | `["cog","dog","dot"]` | Recurse on parent `"hot"` |
| 4 | `"hot"` | `["cog","dog","dot","hot"]` | Recurse on parent `"hit"` |
| 5 | `"hit"` | `["cog","dog","dot","hot","hit"]` | Base case: reverse and push `["hit","hot","dot","dog","cog"]` |
| 6 | `"log"` | `["cog","log"]` | Recurse on parent `"lot"` |
| 7 | `"lot"` | `["cog","log","lot"]` | Recurse on parent `"hot"` |
| 8 | `"hot"` | `["cog","log","lot","hot"]` | Recurse on parent `"hit"` |
| 9 | `"hit"` | `["cog","log","lot","hot","hit"]` | Base case: reverse and push `["hit","hot","lot","log","cog"]` |

**Result:** `[["hit","hot","dot","dog","cog"], ["hit","hot","lot","log","cog"]]`

## G. Visual Explanation

```mermaid
flowchart TD
    L0["Level 0: hit"] --> L1["Level 1: hot"]
    L1 --> L2A["Level 2: dot"]
    L1 --> L2B["Level 2: lot"]
    L2A --> L3A["Level 3: dog"]
    L2B --> L3B["Level 3: log"]
    L3A --> L4["Level 4: cog (endWord)"]
    L3B --> L4
    L4 -. "DFS backtrack parent edges" .-> L3A
    L4 -. "DFS backtrack parent edges" .-> L3B
```

BFS explores strictly layer by layer (solid arrows), recording backward `parent` links only to words not visited in earlier layers. Once `"cog"` is found, the entire layer completes so both `"dog"` and `"log"` become parents of `"cog"`. Then DFS traces backward along the shortest-path DAG (dashed edges) and reverses each path.

## H. C++ Solution

```cpp
/*
 * Problem: 126. Word Ladder II
 * Difficulty: Hard
 * Primary Topic: Graphs
 * Approach: BFS recording shortest-path parents followed by DFS reconstruction
 * Time Complexity: O(N * L * 26 + P)
 * Space Complexity: O(N * L)
 * Link: https://leetcode.com/problems/word-ladder-ii/
 */

class Solution {
public:
    vector<vector<string>> ans;
    unordered_map<string, vector<string>> parent;

    void dfs(string word, string beginWord, vector<string>& path) {
        if (word == beginWord) {
            vector<string> temp = path;
            reverse(temp.begin(), temp.end());
            ans.push_back(temp);
            return;
        }

        for (string p : parent[word]) {
            path.push_back(p);
            dfs(p, beginWord, path);
            path.pop_back();
        }
    }

    vector<vector<string>> findLadders(string beginWord, string endWord, vector<string>& wordList) {
        unordered_set<string> dict(wordList.begin(), wordList.end());

        if (!dict.count(endWord)) return {};

        queue<string> q;
        q.push(beginWord);

        unordered_set<string> visited;
        visited.insert(beginWord);

        bool found = false;

        while (!q.empty() && !found) {
            int sz = q.size();
            unordered_set<string> levelVisited;

            while (sz--) {
                string word = q.front();
                q.pop();

                for (int i = 0; i < word.size(); i++) {
                    string next = word;

                    for (char c = 'a'; c <= 'z'; c++) {
                        if (c == word[i]) continue;

                        next[i] = c;

                        if (!dict.count(next)) continue;

                        if (!visited.count(next)) {
                            if (next == endWord) found = true;

                            levelVisited.insert(next);
                            parent[next].push_back(word);
                        }
                    }
                }
            }

            for (string word : levelVisited) {
                visited.insert(word);
                q.push(word);
            }
        }

        if (!found) return {};

        vector<string> path = {endWord};
        dfs(endWord, beginWord, path);

        return ans;
    }
};
```

### Code Breakdown

- **`dict` & early exit:** Copies `wordList` into an `unordered_set` for constant-time membership checks and returns `{}` immediately if `endWord` is absent.
- **`levelVisited` pattern:** Defers adding discovered words to `visited` and `q` until the entire BFS level finishes. This preserves **all** shortest-path parents for nodes reached by multiple words at the same depth, while blocking same-level sideways edges (since all nodes in the current queue were already added to `visited` at the end of the previous level).
- **`found` flag:** Stops BFS *after* completing the level containing `endWord`, guaranteeing we do not stop after just the first path reaches `endWord`.
- **`dfs` reconstruction:** Walks backward from `endWord` using `parent`, reverses `path` when reaching `beginWord`, and uses push/pop backtracking.
- **Minor implementation caveats:** `ans` and `parent` are member variables that are not cleared at the start of `findLadders` (safe on LeetCode where a fresh `Solution` object is created per test case, but worth clearing if reusing the instance). Also `dfs` takes `string` parameters by value instead of `const string&`, causing minor extra string copies.

## I. Complexity Analysis

Let `N = wordList.length`, `L = beginWord.length`, and `P` be the total number of words across all output shortest sequences.

- **Time Complexity:** `O(N * L^2 * 26 + P)` (simplified in the file header as `O(N * L * 26 + P)` when treating short word length `L <= 5` hashing/copying as near-constant).
  - *Why:* Each word in `wordList` (plus `beginWord`) is popped from `q` at most once. For each word, we try `L * 25` single-character mutations, and hashing/checking `next` in `unordered_set` costs `O(L)`. Reconstructing all valid shortest paths takes time proportional to the total output size `P` (plus `O(L)` per word copied/reversed).
- **Space Complexity:** `O(N * L * 26)` in the worst case for the `parent` DAG edges (plus `O(N * L)` for `dict`, `visited`, `q`, and recursion depth at most `N`), excluding the output `ans`.
  - *Note:* In the file header this is summarized as `O(N * L)`, which covers the vertex sets and queue; strictly speaking, if many words share edges into the next BFS layer, the `parent` map can store up to `O(N * L * 26)` parent entries (strings of length `L`, or pointers/indices if optimized).

## J. Key Learnings

- **Main DSA concept:** Two-phase **BFS shortest-path DAG construction + DFS backtracking reconstruction**.
- **Key observation:** To find *all* shortest paths without losing ties or exploding memory, update `visited` **once per level** (not immediately on discovery) and store backward `parent` pointers instead of full paths in the queue.
- **Common mistakes:**
  - Marking `next` as `visited` immediately when pushed — drops alternative shortest paths that share `next`.
  - Returning immediately when `next == endWord` — misses other shortest paths arriving at `endWord` in the same level.
  - Running DFS forward from `beginWord` instead of backward from `endWord` — wastes time exploring dead ends.
- **When to reuse this pattern:** Any unweighted graph / implicit-graph problem asking for **all** shortest paths between a source and target.
- **Similar problems:**
  - [Word Ladder](https://leetcode.com/problems/word-ladder/) (Hard)
  - [Groups of Strings](https://leetcode.com/problems/groups-of-strings/) (Hard)
