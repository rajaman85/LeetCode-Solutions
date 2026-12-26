# 328. Odd Even Linked List

## A. Problem Overview

| Field | Details |
| --- | --- |
| **Problem #** | 328 |
| **Title** | Odd Even Linked List |
| **Difficulty** | Medium |
| **Topics & Patterns** | Linked List |
| **LeetCode URL** | [Odd Even Linked List](https://leetcode.com/problems/odd-even-linked-list/) |
| **C++ Solution** | [0328-odd-even-linked-list.cpp](./0328-odd-even-linked-list.cpp) |

## B. Understand the Problem

- **What is given?** The `head` of a singly linked list.
- **What to find?** Group all nodes at **odd indices** (1st, 3rd, 5th, ...) together, followed by all nodes at **even indices** (2nd, 4th, 6th, ...), and return the reordered head.
  - Note: Grouping is based on **position/index**, **not** node value!
- **Conditions & Constraints:**
  - Relative order inside both the odd group and the even group must remain unchanged.
  - Must run in `O(1)` extra space and `O(n)` time.
  - The number of nodes in the linked list is in the range `[0, 10^4]`.
  - `-10^6 <= Node.val <= 10^6`.
- **Expected output:** The head pointer `ListNode*` of the reordered list.

## C. Examples

### Example 1
```text
Input: head = [1,2,3,4,5]
Output: [1,3,5,2,4]
```
- Odd-positioned nodes: `1` (1st), `3` (3rd), `5` (5th) → `1 -> 3 -> 5`.
- Even-positioned nodes: `2` (2nd), `4` (4th) → `2 -> 4`.
- Concatenated: `1 -> 3 -> 5 -> 2 -> 4`.

### Example 2
```text
Input: head = [2,1,3,5,6,4,7]
Output: [2,3,6,7,1,5,4]
```
- Odd positions (1, 3, 5, 7): `2 -> 3 -> 6 -> 7`.
- Even positions (2, 4, 6): `1 -> 5 -> 4`.
- Concatenated: `2 -> 3 -> 6 -> 7 -> 1 -> 5 -> 4`.

## D. Brute Force Approach

Create two separate lists (or vectors) while scanning the original list with a 1-based counter `i`:
- Append odd-indexed nodes to the first list and even-indexed nodes to the second list.
- Concatenate the second list after the first.

Using vectors requires `O(n)` extra space, violating the strict `O(1)` extra space constraint.

## E. Optimized Approach

- **Main observation:** You can weave the odd chain and even chain **simultaneously in-place** using just three pointers:
  - `odd` tracks the tail of the odd chain (starts at `head`, the 1st node).
  - `even` tracks the tail of the even chain (starts at `head->next`, the 2nd node).
  - `evenHead` remembers the start of the even chain so we can attach it to `odd->next` at the very end.
- **Why `while (even && even->next)` works:**
  - `even` is always one step ahead of `odd`.
  - If the list length is **odd**, `even` becomes `nullptr` after the last odd node is linked.
  - If the list length is **even**, `even->next` becomes `nullptr` after the last even node is linked.
  - In **both** cases, `odd` ends up pointing directly to the **last odd node** (never `nullptr`!), so `odd->next = evenHead;` is always safe and connects the two chains cleanly!

## F. Step-by-Step Dry Run

Tracing **Example 1:** `head = [1, 2, 3, 4, 5]`. Initially `odd = 1`, `even = 2`, `evenHead = 2`.

| Iteration | `odd` | `even` | `odd->next = even->next; odd = odd->next;` | `even->next = odd->next; even = even->next;` | Odd chain | Even chain |
| --- | --- | --- | --- | --- | --- | --- |
| Init | `1` | `2` | — | — | `1` | `2` |
| 1 | `1` | `2` | `1->3`, `odd = 3` | `2->4`, `even = 4` | `1 -> 3` | `2 -> 4` |
| 2 | `3` | `4` | `3->5`, `odd = 5` | `4->null`, `even = null` | `1 -> 3 -> 5` | `2 -> 4 -> null` |
| Stop | `5` | `null` | `even` is `null` → loop exits | `odd->next = evenHead` (`5->2`) | **`1 -> 3 -> 5 -> 2 -> 4 -> null`** | |

Note that on an even-length list `[1, 2, 3, 4]`: after iteration 1, `odd = 3`, `even = 4`, `even->next = null` → exits loop and links `3 -> 2` → `[1, 3, 2, 4]`.

## G. Visual Explanation

```mermaid
flowchart LR
    subgraph Odd["Odd Chain"]
        O1["1"] --> O3["3"] --> O5["5"]
    end
    subgraph Even["Even Chain (evenHead = 2)"]
        E2["2"] --> E4["4"] --> N["nullptr"]
    end
    O5 -- "odd->next = evenHead" --> E2
```

During the loop, `odd` and `even` leapfrog over each other, building two separate chains in-place. One final pointer stitch (`odd->next = evenHead`) joins them into the required order.

## H. C++ Solution

```cpp
/*
 * Problem: 328. Odd Even Linked List
 * Difficulty: Medium
 * Primary Topic: Linked List
 * Approach: In-place odd and even pointer chains linked together
 * Time Complexity: O(n)
 * Space Complexity: O(1)
 * Link: https://leetcode.com/problems/odd-even-linked-list/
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
    ListNode* oddEvenList(ListNode* head) {
        if (!head || !head->next) return head;

        ListNode* odd = head;
        ListNode* even = head->next;
        ListNode* evenHead = even;

        while (even && even->next) {
            odd->next = even->next;
            odd = odd->next;

            even->next = odd->next;
            even = even->next;
        }

        odd->next = evenHead;

        return head;
    }
};
```

### Code Walkthrough
- `if (!head || !head->next) return head;` safely returns lists with `0` or `1` node before accessing `head->next`.
- `evenHead` saves node 2 because `even` will advance to the end of the even chain.
- Inside the loop, updating `odd` first lets `even->next = odd->next;` cleanly grab the node right after the new `odd` (which may be `nullptr` on odd-length lists).
- After the loop finishes, `odd->next = evenHead;` joins the two chains without introducing any cycle because the last `even->next` is already `nullptr`.

## I. Complexity Analysis

- **Time Complexity:** `O(n)`, where `n` is the number of nodes. Each node is rewired once in a single pass.
- **Space Complexity:** `O(1)` auxiliary space. Only three pointers (`odd`, `even`, `evenHead`) are used.

## J. Key Learnings

- **Main DSA concept:** In-place partitioning of a linked list into two sub-chains.
- **Key observation:** Keeping a saved head (`evenHead`) for the second chain and advancing `odd` and `even` in lockstep handles both odd and even list lengths seamlessly.
- **Common mistakes:**
  - Confusing odd/even **position** with odd/even **node value**.
  - Forgetting to save `evenHead` before advancing `even`.
  - Creating a cycle at the tail when the odd-length termination isn't handled cleanly (here `even->next = odd->next` correctly sets the last even node's `next` to `nullptr`).
- **When to reuse this pattern:** Partitioning a linked list into two (or more) relative-order-preserving groups in `O(1)` extra space.
- **Similar problems:**
  - [Split Linked List in Parts](https://leetcode.com/problems/split-linked-list-in-parts/) (Medium)
  - [Transform Array by Parity](https://leetcode.com/problems/transform-array-by-parity/) (Easy)
