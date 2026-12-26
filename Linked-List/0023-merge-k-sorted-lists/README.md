# 23. Merge k Sorted Lists

## A. Problem Overview

| Field | Details |
| --- | --- |
| **Problem #** | 23 |
| **Title** | Merge k Sorted Lists |
| **Difficulty** | Hard |
| **Topics & Patterns** | Linked List, Divide and Conquer, Heap (Priority Queue), Merge Sort, Tournament Sort |
| **LeetCode URL** | [Merge k Sorted Lists](https://leetcode.com/problems/merge-k-sorted-lists/) |
| **C++ Solution** | [0023-merge-k-sorted-lists.cpp](./0023-merge-k-sorted-lists.cpp) |

## B. Understand the Problem

- **What is given?** A vector `lists` containing `k` singly linked lists. Each individual list is already sorted in ascending order.
- **What to find?** Merge all `k` linked lists into a single ascending sorted linked list and return its head.
- **Conditions & Constraints:**
  - `k == lists.length`
  - `0 <= k <= 10^4`
  - `0 <= lists[i].length <= 500`
  - `-10^4 <= lists[i][j] <= 10^4`
  - `lists[i]` is sorted in ascending order.
  - The sum of `lists[i].length` will not exceed `10^4`.
- **Expected output:** The head pointer `ListNode*` of the merged sorted list (or `nullptr` if empty / all lists are empty).

## C. Examples

### Example 1
```text
Input: lists = [[1,4,5],[1,3,4],[2,6]]
Output: [1,1,2,3,4,4,5,6]
Explanation: The linked-lists are:
[
  1->4->5,
  1->3->4,
  2->6
]
merging them into one sorted linked list:
1->1->2->3->4->4->5->6
```

### Example 2
```text
Input: lists = []
Output: []
```
- No lists are provided, so return `nullptr`.

### Example 3
```text
Input: lists = [[]]
Output: []
```
- There is `1` list, and it is empty (`lists[0] == nullptr`), so return `nullptr`.

## D. Brute Force Approach

Two common naive approaches:
1. **Collect and sort:** Traverse all `k` lists, dump all `N` values into an array, sort the array in `O(N log N)`, and rebuild a linked list. Space is `O(N)`.
2. **Merge sequentially one by one:** Merge `lists[0]` with `lists[1]`, then merge the result with `lists[2]`, and so on. Because the accumulated list grows larger each time, early nodes get re-scanned up to `k - 1` times, costing `O(N * k)` time.

When `k` is up to `10^4` and `N` is up to `10^4`, `O(N * k)` becomes too slow (~`10^8` pointer comparisons). We need each node to be touched only `O(log k)` times.

## E. Optimized Approach

- **Main observation:** Pairwise merging cuts the number of remaining lists in **half** every round (`k -> ceil(k/2) -> ... -> 1`), just like the merge phase of Merge Sort. Every node participates in at most `ceil(log2 k)` merges!
- **Data structures:**
  - A helper function `merge(a, b)` that merges two sorted linked lists in-place using a stack-allocated `dummy` node and a `temp` tail pointer (`O(1)` extra space).
  - Reuse the existing `lists` vector itself with a write index `k` to store each round's merged lists.
- **Why it works:**
  - In each round, we pair `(lists[0], lists[1])`, `(lists[2], lists[3])`, ..., and write the merged head to `lists[k++]`.
  - If `n` is odd, the unpaired last list `lists[n - 1]` is carried forward directly to `lists[k++]`.
  - After updating `n = k`, we repeat until `n == 1`.
- **Alternative textbook approach:** A min-heap (`priority_queue`) holding the current head of each non-empty list also achieves `O(N log k)` time, though it uses `O(k)` extra space. This iterative divide-and-conquer solution matches that `O(N log k)` time while using **`O(1)` extra space**!
- **Minor caveat:** This implementation overwrites the caller's `lists` vector in-place to save space. If preserving the input vector were required, you would use a separate vector or recursive index range `(lo, hi)`.

## F. Step-by-Step Dry Run

Tracing **Example 1:** `lists = [1->4->5, 1->3->4, 2->6]`, initial `n = 3`.

| Round | Active count `n` | Index `i` | Action | Written slot | Lists after step |
| --- | --- | --- | --- | --- | --- |
| 1 | `3` | `0` | `merge(1->4->5, 1->3->4)` | `lists[0]` (`k: 0->1`) | `1->1->3->4->4->5` |
| 1 | `3` | `2` | `i + 1 < 3` is false → carry `2->6` | `lists[1]` (`k: 1->2`) | `2->6` |
| End R1 | `n = 2` | — | Round finishes | — | `[1->1->3->4->4->5, 2->6]` |
| 2 | `2` | `0` | `merge(1->1->3->4->4->5, 2->6)` | `lists[0]` (`k: 0->1`) | `1->1->2->3->4->4->5->6` |
| End R2 | `n = 1` | — | `while (n > 1)` stops | — | Return `lists[0]` |

Detail of the final merge `merge(1->1->3->4->4->5, 2->6)`:
- `1 < 2` → `1`; `1 < 2` → `1`; `3 >= 2` → `2`; `3 < 6` → `3`; `4 < 6` → `4`; `4 < 6` → `4`; `5 < 6` → `5`; `a` is `nullptr` → attach remaining `b` (`6`). Result: `1->1->2->3->4->4->5->6`.

## G. Visual Explanation

```mermaid
flowchart TD
    L0["Round 0: L0 = 1->4->5"] --> M1["Round 1: merge(L0, L1) = 1->1->3->4->4->5"]
    L1["Round 0: L1 = 1->3->4"] --> M1
    L2["Round 0: L2 = 2->6"] --> C1["Round 1: carry L2 = 2->6"]
    M1 --> M2["Round 2: merge(M1, L2) = 1->1->2->3->4->4->5->6"]
    C1 --> M2
```

Instead of folding lists one by one into a growing chain, pairwise merging forms a balanced binary merge tree of height `ceil(log2 k)`. Every round processes at most `N` nodes in total across all pairs.

## H. C++ Solution

```cpp
/*
 * Problem: 23. Merge k Sorted Lists
 * Difficulty: Hard
 * Primary Topic: Linked List
 * Approach: Iterative pairwise divide-and-conquer merging of k lists
 * Time Complexity: O(N log k)
 * Space Complexity: O(1)
 * Link: https://leetcode.com/problems/merge-k-sorted-lists/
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
        ListNode* temp = &dummy;

        while (a && b) {
            if (a->val < b->val) {
                temp->next = a;
                a = a->next;
            } else {
                temp->next = b;
                b = b->next;
            }

            temp = temp->next;
        }

        temp->next = a ? a : b;

        return dummy.next;
    }

    ListNode* mergeKLists(vector<ListNode*>& lists) {
        if (lists.empty())
            return nullptr;

        int n = lists.size();

        while (n > 1) {
            int k = 0;

            for (int i = 0; i < n; i += 2) {
                if (i + 1 < n)
                    lists[k++] = merge(lists[i], lists[i + 1]);
                else
                    lists[k++] = lists[i];
            }

            n = k;
        }

        return lists[0];
    }
};
```

### Code Walkthrough
- `merge(a, b)` reuses existing nodes (zero heap allocations) with a stack dummy head, attaching whichever remainder list is non-null via `temp->next = a ? a : b;`.
- `if (lists.empty()) return nullptr;` handles Example 2 safely before accessing `lists[0]`.
- `for (int i = 0; i < n; i += 2)` merges adjacent pairs `(i, i + 1)` and compacts the results into the front of `lists` using write index `k`.
- The `else` branch preserves the odd leftover list untouched for the next round.
- When `n` drops to `1`, `lists[0]` holds the single completely merged list (which is `nullptr` if Example 3 `[[]]` was passed).

## I. Complexity Analysis

- **Time Complexity:** `O(N log k)`, where `k` is the number of linked lists and `N` is the total number of nodes across all lists. There are `ceil(log2 k)` rounds (halving `n` each round), and within each round every node is visited at most once during merging (`O(N)` work per round).
- **Space Complexity:** `O(1)` auxiliary space. Unlike recursive divide-and-conquer (`O(log k)` stack) or a min-heap (`O(k)` heap), this iterative pairwise loop only uses a few pointers and integer indices, plus a stack dummy node inside `merge`.

## J. Key Learnings

- **Main DSA concept:** Bottom-up divide-and-conquer (tournament/pairwise merging) on linked lists.
- **Key observation:** Halving the list count each round keeps total node visits at `O(N log k)` instead of `O(N * k)`.
- **Common mistakes:**
  - Forgetting to handle an odd `n` and reading out of bounds at `lists[i + 1]`.
  - Forgetting the empty input vector case (`lists.empty()`).
  - Forgetting to update `n = k` after each round (infinite loop).
- **When to reuse this pattern:** Merging `k` sorted streams, files, or lists—especially when you want optimal `O(N log k)` time with `O(1)` extra space (no heap or recursion stack).
- **Similar problems:**
  - [Merge Two Sorted Lists](https://leetcode.com/problems/merge-two-sorted-lists/) (Easy)
  - [Ugly Number II](https://leetcode.com/problems/ugly-number-ii/) (Medium)
  - [Smallest Subarrays With Maximum Bitwise OR](https://leetcode.com/problems/smallest-subarrays-with-maximum-bitwise-or/) (Medium)
