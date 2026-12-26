# 148. Sort List

## A. Problem Overview

| Field | Details |
| --- | --- |
| **Problem #** | 148 |
| **Title** | Sort List |
| **Difficulty** | Medium |
| **Topics & Patterns** | Linked List, Two Pointers, Divide and Conquer, Sorting, Merge Sort |
| **LeetCode URL** | [Sort List](https://leetcode.com/problems/sort-list/) |
| **C++ Solution** | [0148-sort-list.cpp](./0148-sort-list.cpp) |

## B. Understand the Problem

- **What is given?** The `head` of a singly linked list with arbitrary integer values.
- **What to find?** Return the head of the linked list after sorting its nodes in ascending order.
- **Conditions & Constraints:**
  - The number of nodes in the list is in the range `[0, 5 * 10^4]`.
  - `-10^5 <= Node.val <= 10^5`.
  - **Follow-up:** Can you sort the linked list in `O(n log n)` time and `O(1)` memory (constant space)?
- **Expected output:** The head pointer `ListNode*` of the sorted linked list.

## C. Examples

### Example 1
```text
Input: head = [4,2,1,3]
Output: [1,2,3,4]
```

### Example 2
```text
Input: head = [-1,5,3,4,0]
Output: [-1,0,3,4,5]
```

### Example 3
```text
Input: head = []
Output: []
```

## D. Brute Force Approach

1. **Copy, sort, rebuild:** Copy all node values into a `vector<int>`, call `std::sort`, and write values back into the list. Takes `O(n log n)` time and `O(n)` extra space.
2. **Insertion Sort on linked list:** Maintain a sorted prefix and insert each remaining node into its proper spot. Takes `O(1)` extra space, but worst-case `O(n^2)` time—far too slow for `n = 5 * 10^4`.

We want true `O(n log n)` linked-list sorting without copying values into an array.

## E. Optimized Approach

- **Main observation:** **Merge Sort** is ideal for linked lists because splitting at the middle and merging two sorted lists require **no random access** and **no extra arrays**!
- **Data structures:**
  - Slow/fast pointers to find the midpoint (`slow` stops at the end of the left half).
  - Crucial detail: `fast` starts at `head->next` (not `head`!). Why? For a 2-node list `[4, 2]`, starting `fast = head->next` leaves `slow` at `4`, so cutting `slow->next = nullptr` produces `[4]` and `[2]`. If `fast` had started at `head`, `slow` would have ended at `2`, failing to split the 2-node list and causing infinite recursion!
  - `merge(a, b)` merges two sorted halves in-place using a stack-allocated `dummy` node and `<=` comparison (which also keeps the sort **stable**).
- **Space caveat / textbook alternative:** This top-down recursive merge sort runs in **`O(n log n)` time** and **`O(log n)` space** (due to the recursion call stack). Meeting the `O(1)` space follow-up requires a **bottom-up iterative merge sort** that merges sublists of length `1, 2, 4, 8, ...`.

## F. Step-by-Step Dry Run

Tracing **Example 1:** `head = [4, 2, 1, 3]`.

| Call | Input list | `slow` after loop | Split (`left`, `right`) | Merged return |
| --- | --- | --- | --- | --- |
| `sortList([4,2,1,3])` | `4->2->1->3` | `2` (`fast` hits `3`, `fast->next == null`) | `[4,2]`, `[1,3]` | awaits children |
| `sortList([4,2])` | `4->2` | `4` (`fast = 2`, `fast->next == null`) | `[4]`, `[2]` | awaits children |
| Base cases | `[4]`, `[2]` | — | — | `[4]`, `[2]` |
| `merge([4], [2])` | — | — | — | `2->4` |
| `sortList([1,3])` | `1->3` | `1` (`fast = 3`, `fast->next == null`) | `[1]`, `[3]` | awaits children |
| Base cases | `[1]`, `[3]` | — | — | `[1]`, `[3]` |
| `merge([1], [3])` | — | — | — | `1->3` |
| `merge([2,4], [1,3])` | — | — | — | **`1->2->3->4`** |

## G. Visual Explanation

```mermaid
flowchart TD
    A["sortList(4 -> 2 -> 1 -> 3)"] --> B["sortList(4 -> 2)"]
    A --> C["sortList(1 -> 3)"]
    B --> D["4"]
    B --> E["2"]
    D --> M1["merge -> 2 -> 4"]
    E --> M1
    C --> F["1"]
    C --> G["3"]
    F --> M2["merge -> 1 -> 3"]
    G --> M2
    M1 --> M3["merge -> 1 -> 2 -> 3 -> 4"]
    M2 --> M3
```

The list is recursively halved at its middle node until single-node lists (already sorted) remain, then merged bottom-up in sorted order.

## H. C++ Solution

```cpp
/*
 * Problem: 148. Sort List
 * Difficulty: Medium
 * Primary Topic: Linked List
 * Approach: Top-down merge sort splitting via slow/fast pointers
 * Time Complexity: O(n log n)
 * Space Complexity: O(log n)
 * Link: https://leetcode.com/problems/sort-list/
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
    ListNode* merge(ListNode* a, ListNode* b) {
        ListNode dummy(0);
        ListNode* tail = &dummy;

        while (a && b) {
            if (a->val <= b->val) {
                tail->next = a;
                a = a->next;
            } else {
                tail->next = b;
                b = b->next;
            }

            tail = tail->next;
        }

        tail->next = a ? a : b;

        return dummy.next;
    }

    ListNode* sortList(ListNode* head) {
        if (!head || !head->next)
            return head;

        ListNode* slow = head;
        ListNode* fast = head->next;

        while (fast && fast->next) {
            slow = slow->next;
            fast = fast->next->next;
        }

        ListNode* second = slow->next;
        slow->next = nullptr;

        ListNode* left = sortList(head);
        ListNode* right = sortList(second);

        return merge(left, right);
    }
};
```

### Code Walkthrough
- `if (!head || !head->next) return head;` handles empty lists and single-node base cases.
- Starting `fast = head->next` ensures `slow` lands on the **first** middle node for even-length lists, so `slow->next = nullptr` always cuts a 2-node list into two 1-node lists.
- `merge(left, right)` stitches the two sorted halves using `<=`, preserving stability and reusing existing nodes.

## I. Complexity Analysis

- **Time Complexity:** `O(n log n)`. Each level of the recursion tree splits the list across `n` nodes in total (`O(n)` slow/fast traversal) and merges them in `O(n)`. With `log2 n` levels, total time is `O(n log n)`.
- **Space Complexity:** `O(log n)` due to the recursion call stack depth. (Note: the problem's follow-up asks for `O(1)` extra space, which would require converting this top-down recursion into bottom-up iterative merge sort.)

## J. Key Learnings

- **Main DSA concept:** Top-down Merge Sort on singly linked lists.
- **Key observation:** Unlike arrays, merging linked lists needs no extra `O(n)` buffer—only pointer rewiring.
- **Common mistakes:**
  - Initializing `fast = head` without tracking a `prev` pointer before `slow`, causing infinite recursion on 2-node lists.
  - Forgetting `slow->next = nullptr` to sever the left half from the right half.
- **When to reuse this pattern:** Sorting linked lists when guaranteed `O(n log n)` worst-case time and stability are needed.
- **Similar problems:**
  - [Merge Two Sorted Lists](https://leetcode.com/problems/merge-two-sorted-lists/) (Easy)
  - [Sort Colors](https://leetcode.com/problems/sort-colors/) (Medium)
  - [Insertion Sort List](https://leetcode.com/problems/insertion-sort-list/) (Medium)
  - [Sort Linked List Already Sorted Using Absolute Values](https://leetcode.com/problems/sort-linked-list-already-sorted-using-absolute-values/) (Medium)
