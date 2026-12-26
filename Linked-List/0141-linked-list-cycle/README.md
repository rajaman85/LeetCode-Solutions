# 141. Linked List Cycle

## A. Problem Overview

| Field | Details |
| --- | --- |
| **Problem #** | 141 |
| **Title** | Linked List Cycle |
| **Difficulty** | Easy |
| **Topics & Patterns** | Hash Table, Linked List, Two Pointers, Floyd's Cycle Finding Algorithm |
| **LeetCode URL** | [Linked List Cycle](https://leetcode.com/problems/linked-list-cycle/) |
| **C++ Solution** | [0141-linked-list-cycle.cpp](./0141-linked-list-cycle.cpp) |
| **Visualization** | [Open interactive visualization](./visualization.html) |

## B. Understand the Problem

- **What is given?** The `head` of a singly linked list. (The parameter `pos` in the examples is only an internal indicator of where the tail connects back—it is **not** passed to your function.)
- **What to find?** Return `true` if some node can be visited again by repeatedly following `next` pointers; otherwise return `false`.
- **Conditions & Constraints:**
  - The number of nodes in the list is in the range `[0, 10^4]`.
  - `-10^5 <= Node.val <= 10^5`.
  - `pos` is `-1` or a valid index in the linked list.
  - **Follow-up:** Can you solve it using `O(1)` (constant) memory?
- **Expected output:** A boolean (`true` if a cycle exists, `false` otherwise).

## C. Examples

### Example 1
```text
Input: head = [3,2,0,-4], pos = 1
Output: true
Explanation: There is a cycle in the linked list, where the tail connects to the 1st node (0-indexed).
```
- Tail node `-4` points back to node `2` (index `1`), forming loop `2 -> 0 -> -4 -> 2`.

### Example 2
```text
Input: head = [1,2], pos = 0
Output: true
Explanation: There is a cycle in the linked list, where the tail connects to the 0th node.
```
- Node `2` points back to node `1`.

### Example 3
```text
Input: head = [1], pos = -1
Output: false
Explanation: There is no cycle in the linked list.
```
- Single node points to `nullptr`.

## D. Brute Force Approach

Use an `unordered_set<ListNode*>` to store every node address visited as we walk from `head` through `next`.

1. Start `curr = head`.
2. If `curr` is already in the set, a cycle exists → return `true`.
3. Otherwise insert `curr` into the set and advance `curr = curr->next`.
4. If `curr` reaches `nullptr`, return `false`.

- **Time Complexity:** `O(n)` average.
- **Space Complexity:** `O(n)` to store up to `n` node pointers in the hash set.
- **Why optimization is needed:** It fails the `O(1)` constant memory follow-up.

## E. Optimized Approach

- **Main observation (Floyd's Tortoise and Hare):** Imagine two runners on a track—`slow` takes `1` step at a time, and `fast` takes `2` steps at a time.
  - If the list has **no cycle**, `fast` reaches the end (`nullptr`) first.
  - If the list **has a cycle**, both runners eventually enter the loop. Inside the loop, `fast` reduces the gap to `slow` by exactly `1` node per step (since `2 - 1 = 1`), so `fast` can never skip over `slow`—they are mathematically guaranteed to collide!
- **Data structures:** Just two pointers, `slow` and `fast`, both initialized to `head`.
- **Order of check:** We move `slow` and `fast` *first*, and only then check `if (fast == slow)`. That avoids falsely returning `true` at the start when both begin at `head`.
- **Note on optimality:** `O(n)` time and `O(1)` space is optimal.

## F. Step-by-Step Dry Run

Tracing **Example 1:** `head = [3, 2, 0, -4]` with `pos = 1` (`-4 -> 2`).

| Step | `slow` (node / index) | `fast` (node / index) | `fast == slow`? |
| --- | --- | --- | --- |
| Init | `3` (idx 0) | `3` (idx 0) | Not checked yet |
| 1 | `2` (idx 1) | `0` (idx 2) | `false` |
| 2 | `0` (idx 2) | `2` (idx 1, wrapped from `-4`) | `false` |
| 3 | `-4` (idx 3) | `-4` (idx 3, `2 -> 0 -> -4`) | **`true` → return `true`!** |

Check **Example 3** (`[1]`, `pos = -1`): `fast = 1`, `fast->next = nullptr`. Loop condition `fast != nullptr && fast->next != NULL` is immediately `false` → returns `false`.

## G. Visual Explanation

```mermaid
flowchart LR
    N0["3 (idx 0)"] --> N1["2 (idx 1)"]
    N1 --> N2["0 (idx 2)"]
    N2 --> N3["-4 (idx 3)"]
    N3 --> N1
```

In Example 1, `slow` steps `3 -> 2 -> 0 -> -4` while `fast` steps `3 -> 0 -> 2 -> -4`. On step 3 both land on `-4`, proving the cycle exists without storing any visited nodes.

[Open interactive visualization](./visualization.html)

## H. C++ Solution

```cpp
/*
 * Problem: 141. Linked List Cycle
 * Difficulty: Easy
 * Primary Topic: Linked List
 * Approach: Floyd's tortoise and hare cycle detection
 * Time Complexity: O(n)
 * Space Complexity: O(1)
 * Link: https://leetcode.com/problems/linked-list-cycle/
 */

/**
 * Definition for singly-linked list.
 * struct ListNode {
 *     int val;
 *     ListNode *next;
 *     ListNode(int x) : val(x), next(NULL) {}
 * };
 */
class Solution {
public:
    bool hasCycle(ListNode *head) {
        ListNode* fast=head;
        ListNode* slow=head;

        while(fast !=nullptr && fast->next!=NULL){
            slow=slow->next;
            fast=fast->next->next;

            if(fast==slow){
                return true;
            }
        }
        return false;

    }
};
```

### Code Walkthrough
- Both pointers start at `head`.
- `while(fast !=nullptr && fast->next!=NULL)` prevents null dereference before executing `fast->next->next`. (Minor C++ style note: mixing `nullptr` and `NULL` works identically, though consistently using `nullptr` is preferred in modern C++.)
- `slow` advances 1 step and `fast` advances 2 steps inside the loop.
- Pointer equality `fast == slow` compares **memory addresses**, not node values—crucial when duplicate values exist.
- If the loop exits, `fast` hit the end of the list, so there is no cycle.

## I. Complexity Analysis

- **Time Complexity:** `O(n)`, where `n` is the number of nodes.
  - Without a cycle, `fast` reaches the end in about `n / 2` steps.
  - With a cycle of length `C <= n`, `slow` enters the cycle in at most `n - C` steps, and once both are inside, `fast` closes the distance by `1` per step, colliding within at most `C` more steps. Total work is `O(n)`.
- **Space Complexity:** `O(1)` auxiliary space—only two pointers (`slow` and `fast`).

## J. Key Learnings

- **Main DSA concept:** Floyd's Cycle Finding Algorithm (fast and slow pointers).
- **Key observation:** Relative speed of `1` inside a cycle guarantees `fast` and `slow` meet instead of jumping past each other.
- **Common mistakes:**
  - Checking `fast == slow` before moving the pointers (always returns `true` for non-empty lists).
  - Comparing `fast->val == slow->val` instead of pointer equality `fast == slow`.
  - Omitting `fast != nullptr` or `fast->next != nullptr` before doing `fast->next->next`.
- **When to reuse this pattern:** Cycle detection in linked lists, finding the start of a cycle, finding the middle node, or detecting cycles in implicit sequences like `Happy Number`.
- **Similar problems:**
  - [Linked List Cycle II](https://leetcode.com/problems/linked-list-cycle-ii/) (Medium)
  - [Happy Number](https://leetcode.com/problems/happy-number/) (Easy)
