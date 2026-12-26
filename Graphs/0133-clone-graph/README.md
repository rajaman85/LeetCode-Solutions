# 133. Clone Graph

## A. Problem Overview

- **Problem #:** 133
- **Title:** Clone Graph
- **Difficulty:** Medium
- **Topics & Patterns:** Hash Table, Depth-First Search (DFS), Breadth-First Search (BFS), Graph Theory
- **LeetCode URL:** [https://leetcode.com/problems/clone-graph/](https://leetcode.com/problems/clone-graph/)
- **C++ Solution:** [0133-clone-graph.cpp](./0133-clone-graph.cpp)

## B. Understand the Problem

- **What is given?**
  - A pointer `node` to a vertex in a connected, undirected graph (or `nullptr` if the graph is empty).
  - Each `Node` stores an integer `val` (unique, 1-indexed from `1` to `N`) and a list `neighbors` of pointers to adjacent nodes.
- **What do we need to find?**
  - A **deep copy** (completely new `Node` objects with newly wired `neighbors` lists) having the exact same structure and values as the original graph.
- **Conditions:**
  - No cloned node may point to any original node.
  - Cycles must be preserved accurately without infinite recursion.
  - Empty graph (`nullptr`) must return `nullptr`.
- **Expected output:**
  - Pointer to the cloned copy of the given starting `node`.

## C. Examples

### Example 1

```
Input: adjList = [[2,4],[1,3],[2,4],[1,3]]
Output: [[2,4],[1,3],[2,4],[1,3]]
Explanation: There are 4 nodes in the graph.
1st node (val = 1)'s neighbors are 2nd node (val = 2) and 4th node (val = 4).
2nd node (val = 2)'s neighbors are 1st node (val = 1) and 3rd node (val = 3).
3rd node (val = 3)'s neighbors are 2nd node (val = 2) and 4th node (val = 4).
4th node (val = 4)'s neighbors are 1st node (val = 1) and 3rd node (val = 3).
```

This is a 4-cycle `1 - 2 - 3 - 4 - 1`. Every node in the returned graph is a brand-new `Node` instance wired to the corresponding brand-new neighbors.

### Example 2

```
Input: adjList = [[]]
Output: [[]]
Explanation: Note that the input contains one empty list. The graph consists of only one node with val = 1 and it does not have any neighbors.
```

Returns a single newly allocated `Node(1)` with an empty `neighbors` vector.

### Example 3

```
Input: adjList = []
Output: []
Explanation: This an empty graph, it does not have any nodes.
```

The input pointer is `nullptr`, so we return `nullptr`.

### Constraints

- The number of nodes in the graph is in the range `[0, 100]`.
- `1 <= Node.val <= 100`
- `Node.val` is unique for each node.
- There are no repeated edges and no self-loops in the graph.
- The Graph is connected and all nodes can be visited starting from the given node.

## D. Brute Force Approach

There is no meaningfully distinct brute-force approach that avoids mapping original nodes to clones — trying to copy recursively without tracking already-created clones loops infinitely on the very first undirected edge (`1 -> 2 -> 1 -> ...`). A two-pass approach (Pass 1: traverse and collect/allocate all nodes in a map; Pass 2: iterate over every mapped node and wire its cloned neighbors) achieves the same `O(V + E)` asymptotic complexity as the single-pass DFS below, just with an extra pass over the map.

## E. Optimized Approach

- **Main observation:** A graph can contain cycles, so we need a **1-to-1 lookup map** from each original `Node*` to its cloned `Node*`. That map serves two purposes at once:
  1. Prevents infinite recursion (acts as the `visited` set).
  2. Returns the exact same clone pointer whenever an already-cloned node is referenced again by another neighbor.
- **Critical ordering step:** Insert `mp[node] = clone;` **before** recursing on `node->neighbors`. If you waited until after the loop, the very first neighbor calling back to `node` would miss `mp` and recurse forever!
- **Data structures:**
  - `unordered_map<Node*, Node*> mp` mapping `original -> clone`.
  - Implicit DFS call stack.
- **Beginner intuition:** Think of photocopying a web of people linked by phone numbers. When you meet a person for the first time, immediately write their new copy's address in a notebook **before** calling their friends. Whenever someone mentions a friend already in the notebook, just reuse the copied address.
- **Iterative alternative:** BFS with a `queue<Node*>` and the same `unordered_map<Node*, Node*>` achieves identical `O(V + E)` time and `O(V)` space without recursion stack depth limits.

## F. Step-by-Step Dry Run

Input: `adjList = [[2,4],[1,3],[2,4],[1,3]]` (nodes `1, 2, 3, 4` forming a square cycle), starting at `node = 1`.
Notation: `1'` denotes the cloned `Node(1)`.

| Call # | Call `cloneGraph(node)` | In `mp`? | Action | `mp` keys after step |
| :---: | :--- | :---: | :--- | :--- |
| 1 | `cloneGraph(1)` | No | Allocate `1'`, set `mp[1] = 1'`, iterate neighbors `[2, 4]` | `{1}` |
| 2 | `cloneGraph(2)` | No | Allocate `2'`, set `mp[2] = 2'`, iterate neighbors `[1, 3]` | `{1, 2}` |
| 3 | `cloneGraph(1)` | **Yes** | Return `1'` (wired to `2'->neighbors`) | `{1, 2}` |
| 4 | `cloneGraph(3)` | No | Allocate `3'`, set `mp[3] = 3'`, iterate neighbors `[2, 4]` | `{1, 2, 3}` |
| 5 | `cloneGraph(2)` | **Yes** | Return `2'` (wired to `3'->neighbors`) | `{1, 2, 3}` |
| 6 | `cloneGraph(4)` | No | Allocate `4'`, set `mp[4] = 4'`, iterate neighbors `[1, 3]` | `{1, 2, 3, 4}` |
| 7 | `cloneGraph(1)` | **Yes** | Return `1'` (wired to `4'->neighbors`) | `{1, 2, 3, 4}` |
| 8 | `cloneGraph(3)` | **Yes** | Return `3'` (wired to `4'->neighbors`) | `{1, 2, 3, 4}` |
| 9 | Back in `3` | — | `4'` added to `3'->neighbors` -> `[2', 4']`, return `3'` | `{1, 2, 3, 4}` |
| 10 | Back in `2` | — | `3'` added to `2'->neighbors` -> `[1', 3']`, return `2'` | `{1, 2, 3, 4}` |
| 11 | Back in `1` | — | `2'` added to `1'->neighbors`; call `cloneGraph(4)` -> **Yes** in `mp`, returns `4'`; `1'->neighbors = [2', 4']` | `{1, 2, 3, 4}` |

**Result:** Returns `1'`, with cloned adjacency lists `1':[2',4']`, `2':[1',3']`, `3':[2',4']`, `4':[1',3']`.

## G. Visual Explanation

```mermaid
flowchart LR
    subgraph Original["Original Graph"]
        O1["Node 1"] --- O2["Node 2"]
        O2 --- O3["Node 3"]
        O3 --- O4["Node 4"]
        O4 --- O1
    end
    subgraph Cloned["Cloned Graph"]
        C1["Clone 1'"] --- C2["Clone 2'"]
        C2 --- C3["Clone 3'"]
        C3 --- C4["Clone 4'"]
        C4 --- C1
    end
    O1 -. "mp[1] = 1'" .-> C1
    O2 -. "mp[2] = 2'" .-> C2
    O3 -. "mp[3] = 3'" .-> C3
    O4 -. "mp[4] = 4'" .-> C4
```

The dashed arrows represent entries in `mp`. Each original node is cloned exactly once; whenever DFS hits a back-edge (like `2 -> 1` or `4 -> 3`), `mp` immediately hands back the existing clone pointer instead of allocating a duplicate or looping.

## H. C++ Solution

```cpp
/*
 * Problem: 133. Clone Graph
 * Difficulty: Medium
 * Primary Topic: Graphs
 * Approach: Recursive DFS cloning nodes with pointer hash map
 * Time Complexity: O(V + E)
 * Space Complexity: O(V)
 * Link: https://leetcode.com/problems/clone-graph/
 */

/*
// Definition for a Node.
class Node {
public:
    int val;
    vector<Node*> neighbors;
    Node() {
        val = 0;
        neighbors = vector<Node*>();
    }
    Node(int _val) {
        val = _val;
        neighbors = vector<Node*>();
    }
    Node(int _val, vector<Node*> _neighbors) {
        val = _val;
        neighbors = _neighbors;
    }
};
*/

class Solution {
public:
    unordered_map<Node*, Node*> mp;

    Node* cloneGraph(Node* node) {
        if (!node)
            return nullptr;

        if (mp.count(node))
            return mp[node];

        Node* clone = new Node(node->val);
        mp[node] = clone;

        for (Node* neighbor : node->neighbors) {
            clone->neighbors.push_back(cloneGraph(neighbor));
        }

        return clone;
    }
};
```

### Code Breakdown

- **`if (!node) return nullptr;`:** Handles the empty graph case (Example 3).
- **`if (mp.count(node)) return mp[node];`:** Stops recursion when encountering an already-cloned node and returns the exact pointer to its existing clone.
- **`mp[node] = clone;` before the loop:** Guarantees cycles referencing `node` resolve immediately to `clone` rather than looping infinitely.
- **Neighbor loop:** Recursively clones/retrieves each neighbor and appends it to `clone->neighbors`.
- **Minor caveat:** `mp` is a class member variable that is not cleared between calls (fine for LeetCode's per-test-case `Solution` instantiation, but if reusing the same `Solution` object across multiple graphs, clear `mp` or pass it as a parameter).

## I. Complexity Analysis

Let `V` be the number of nodes and `E` be the number of undirected edges.

- **Time Complexity:** `O(V + E)`.
  - *Why:* Each node is created and processed once (`O(V)`), and each edge is traversed twice (once from each endpoint in the undirected graph), giving `O(V + 2E) = O(V + E)` with `O(1)` average hash map lookups.
- **Space Complexity:** `O(V)`.
  - *Why:* The hash map `mp` holds `V` entries, and the recursion stack can grow up to depth `V` on a single path graph (excluding the output cloned graph itself).

## J. Key Learnings

- **Main DSA concept:** **Deep copying cyclic graphs** using DFS + a pointer hash map.
- **Key observation:** Mapping `original -> clone` simultaneously breaks cycles and ensures graph topology stays identical.
- **Common mistakes:**
  - Inserting `mp[node] = clone` *after* cloning neighbors (causes infinite recursion / stack overflow).
  - Forgetting the `if (!node) return nullptr;` base case.
  - Using `node->val` as a key blindly on general graphs where values might not be unique (using `Node*` pointer as the key works universally!).
- **When to reuse this pattern:** Deep cloning any pointer-based structure that may share references or contain cycles (linked lists with random pointers, trees with extra links, object graphs).
- **Similar problems:**
  - [Copy List with Random Pointer](https://leetcode.com/problems/copy-list-with-random-pointer/) (Medium)
  - [Clone Binary Tree With Random Pointer](https://leetcode.com/problems/clone-binary-tree-with-random-pointer/) (Medium)
  - [Clone N-ary Tree](https://leetcode.com/problems/clone-n-ary-tree/) (Medium)
