# 24. Swap Nodes in Pairs

## A. Problem Overview

| Field | Details |
| --- | --- |
| **Problem #** | 24 |
| **Title** | Swap Nodes in Pairs |
| **Difficulty** | Medium |
| **Topics & Patterns** | Linked List, Recursion |
| **LeetCode URL** | [Swap Nodes in Pairs](https://leetcode.com/problems/swap-nodes-in-pairs/) |
| **C++ Solution** | [0024-swap-nodes-in-pairs.cpp](./0024-swap-nodes-in-pairs.cpp) |
| **Visualization** | [Open interactive visualization](./visualization.html) |

## B. Understand the Problem

- **What is given?** The `head` of a singly linked list.
- **What to find?** Swap every two adjacent nodes (1st with 2nd, 3rd with 4th, etc.) and return the new head of the list.
- **Conditions & Constraints:**
  - You must **not** modify the values inside the nodes—only rewire the `next` pointers themselves.
  - The number of nodes in the list is in the range `[0, 100]`.
  - `0 <= Node.val <= 100`.
- **Expected output:** The head pointer `ListNode*` of the rewired list. If the list has an odd number of nodes, the last node stays in place.

## C. Examples

### Example 1
```text
Input: head = [1,2,3,4]
Output: [2,1,4,3]
```
- Pair `(1, 2)` becomes `(2, 1)`; pair `(3, 4)` becomes `(4, 3)`.

### Example 2
```text
Input: head = []
Output: []
```
- Empty list has no pairs to swap.

### Example 3
```text
Input: head = [1]
Output: [1]
```
- Only one node, so no pair exists.

### Example 4
```text
Input: head = [1,2,3]
Output: [2,1,3]
```
- Pair `(1, 2)` is swapped to `(2, 1)`. Node `3` has no partner, so it stays at the end.

## D. Brute Force Approach

The problem forbids swapping node values (`swap(a->val, b->val)`). A clunky alternative would be copying all node pointers into a `vector<ListNode*>`, swapping adjacent slots in the vector, and relinking every `next` pointer from scratch.

- **Time:** `O(n)`
- **Space:** `O(n)` for the auxiliary pointer array.
- **Why optimize:** Pointer rewiring can be done completely in-place with just a few local pointers (`O(1)` extra space).

## E. Optimized Approach

- **Main observation:** To swap two adjacent nodes `first` and `second`, you also need the node right before them (`prev`) so its `next` pointer can be redirected to `second`. A stack-allocated `dummy` node before `head` gives the very first pair a valid `prev`, eliminating special cases when `head` changes!
- **Data structures:**
  - `ListNode dummy(0)` with `dummy.next = head`.
  - Three pointers per iteration: `prev`, `first = prev->next`, `second = first->next`.
- **Exact 3-step rewiring order:**
  1. `first->next = second->next;` (save connection to the rest of the list)
  2. `second->next = first;` (reverse the pair link)
  3. `prev->next = second;` (connect previous part to new front of the pair)
  4. `prev = first;` (advance `prev` to the end of the swapped pair, ready for the next pair)
- **Why recursion is inferior on space:** A recursive solution is short and clean, but uses `O(n)` call-stack space. This iterative version achieves the exact same `O(n)` time in **`O(1)` extra space**.

## F. Step-by-Step Dry Run

Tracing **Example 1:** `head = [1, 2, 3, 4]`. Initially `dummy -> 1 -> 2 -> 3 -> 4 -> null`, `prev = dummy`.

| Iteration | `prev` | `first` | `second` | Pointer rewirings | List state after step | Next `prev` |
| --- | --- | --- | --- | --- | --- | --- |
| 1 | `dummy` | `1` | `2` | `1->3`, `2->1`, `dummy->2` | `dummy -> 2 -> 1 -> 3 -> 4 -> null` | `1` |
| 2 | `1` | `3` | `4` | `3->null`, `4->3`, `1->4` | `dummy -> 2 -> 1 -> 4 -> 3 -> null` | `3` |
| Stop | `3` | `null` | — | `prev->next` is `null` → exit | Return `dummy.next` (`2 -> 1 -> 4 -> 3`) | — |

On **Example 4** (`[1, 2, 3]`): after swapping `(1, 2)`, `prev = 1`, `prev->next = 3` (non-null), `prev->next->next = null`, so the `while` condition fails cleanly and node `3` stays at the tail.

## G. Visual Explanation

```mermaid
flowchart LR
    P["prev"] --> F["first (1)"]
    F --> S["second (2)"]
    S --> N["next pair (3...)"]
    subgraph After["After rewiring"]
        P2["prev"] --> S2["second (2)"]
        S2 --> F2["first (1)"]
        F2 --> N2["next pair (3...)"]
    end
```

Notice how `first` moves *after* `second`, so setting `prev = first` positions `prev` immediately before node `3` for the next pair.

[Open interactive visualization](./visualization.html)

## H. C++ Solution

```cpp
/*
 * Problem: 24. Swap Nodes in Pairs
 * Difficulty: Medium
 * Primary Topic: Linked List
 * Approach: Iterative pointer rewiring using a dummy head node
 * Time Complexity: O(n)
 * Space Complexity: O(1)
 * Link: https://leetcode.com/problems/swap-nodes-in-pairs/
 */

/**
 * Definition for singly-linked list.
 * struct ListNode {
 *     int val;
 *     ListNode *next;
 *     ListNode() : val(0), next(nullptr) {}
 *     ListNode(int x) : val(x), next(nullptr) {}
 *     ListNode(int x, ListNode *next) : val(x), next(next) {}
 * };
 */
class Solution {
public:
    ListNode* swapPairs(ListNode* head) {
        ListNode dummy(0);
        dummy.next = head;

        ListNode* prev = &dummy;

        while (prev->next && prev->next->next) {
            ListNode* first = prev->next;
            ListNode* second = first->next;

            first->next = second->next;
            second->next = first;
            prev->next = second;

            prev = first;
        }

        return dummy.next;
    }
};
```

### Code Walkthrough
- `ListNode dummy(0); dummy.next = head;` anchors a sentinel before the list so swapping the first two nodes works identically to swapping any inner pair.
- `while (prev->next && prev->next->next)` guarantees at least two unswapped nodes remain (automatically handling `0`, `1`, and odd-length tails).
- The three assignments rewire the pair without losing the reference to `second->next`.
- `prev = first;` advances two positions in the original order because `first` is now the second node in the swapped pair.

## I. Complexity Analysis

- **Time Complexity:** `O(n)`, where `n` is the number of nodes. Each pair is visited and rewired exactly once (`floor(n / 2)` iterations, `O(1)` work per iteration).
- **Space Complexity:** `O(1)` auxiliary space. Only a stack-allocated dummy node and a constant number of pointers (`prev`, `first`, `second`) are used.

## J. Key Learnings

- **Main DSA concept:** In-place linked list pointer rewiring with a dummy head.
- **Key observation:** Changing pointer order carefully (`first->next = second->next` before `second->next = first`) avoids losing the rest of the list or creating a 2-node cycle.
- **Common mistakes:**
  - Setting `prev = second` instead of `prev = first` (causes an infinite loop or skipped nodes).
  - Forgetting to update `prev->next = second` (breaks the chain from the previous pair).
  - Not using a dummy node and returning the old `head` (which is now the 2nd node!).
- **When to reuse this pattern:** Any in-place group reversal or reordering on linked lists (such as reversing `k`-groups).
- **Similar problems:**
  - [Reverse Nodes in k-Group](https://leetcode.com/problems/reverse-nodes-in-k-group/) (Hard)
  - [Swapping Nodes in a Linked List](https://leetcode.com/problems/swapping-nodes-in-a-linked-list/) (Medium)
