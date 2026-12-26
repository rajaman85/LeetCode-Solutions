# 2. Add Two Numbers

## A. Problem Overview

| Field | Details |
| --- | --- |
| **Problem #** | 2 |
| **Title** | Add Two Numbers |
| **Difficulty** | Medium |
| **Topics & Patterns** | Linked List, Math, Recursion |
| **LeetCode URL** | [Add Two Numbers](https://leetcode.com/problems/add-two-numbers/) |
| **C++ Solution** | [0002-add-two-numbers.cpp](./0002-add-two-numbers.cpp) |
| **Visualization** | [Open interactive visualization](./visualization.html) |

## B. Understand the Problem

- **What is given?** Two non-empty singly linked lists `l1` and `l2`. Each node holds a single digit (`0–9`), and the digits are stored in **reverse order** (the ones place is at the head).
- **What to find?** Add the two represented non-negative integers and return their sum as a new singly linked list in the same **reverse order**.
- **Conditions & Constraints:**
  - The number of nodes in each linked list is in the range `[1, 100]`.
  - `0 <= Node.val <= 9`.
  - It is guaranteed that the list represents a number that does not have leading zeros (except the number `0` itself).
- **Expected output:** The head pointer `ListNode*` of the resulting sum linked list.

## C. Examples

### Example 1
```text
Input: l1 = [2,4,3], l2 = [5,6,4]
Output: [7,0,8]
Explanation: 342 + 465 = 807.
```
- Ones place: `2 + 5 = 7` (carry `0`) → node `7`.
- Tens place: `4 + 6 = 10` → digit `0`, carry `1` → node `0`.
- Hundreds place: `3 + 4 + 1 = 8` (carry `0`) → node `8`.

### Example 2
```text
Input: l1 = [0], l2 = [0]
Output: [0]
```
- Single digit `0 + 0 = 0`, no carry → node `0`.

### Example 3
```text
Input: l1 = [9,9,9,9,9,9,9], l2 = [9,9,9,9]
Output: [8,9,9,9,0,0,0,1]
```
- `9,999,999 + 9,999 = 10,009,998`. Notice how the two lists have different lengths and produce an extra carry node (`1`) at the end.

## D. Brute Force Approach

A naive idea is to convert `l1` and `l2` into regular integers, add them, and build a linked list from the digits of the sum.

- **Why this fails:** With up to `100` digits per list, the numbers can reach `10^100 - 1`, which massively overflows 64-bit integers (`long long` only holds ~19 digits).
- Even if you used big-integer string arithmetic first and then built a linked list, you would do extra passes and conversions taking `O(m + n)` time and extra string memory.
- Since the digits are **already aligned in reverse order (least significant first)**, we can add them directly in a single pass—just like grade-school addition.

## E. Optimized Approach

- **Main observation:** Because the lists start at the ones place, we can simulate column-by-column addition from head to tail while tracking a single integer `carry`.
- **Data structures:**
  - A stack-allocated sentinel node `ListNode dummy(0)` so we never need a special `if (!head)` branch for the first output node.
  - A tail pointer `curr` pointing to the last node added so far.
  - An integer `carry` (`0` or `1`).
- **Loop condition:** `while (l1 || l2 || carry)` handles all three edge cases cleanly in one place:
  1. `l1` is longer than `l2`.
  2. `l2` is longer than `l1`.
  3. A leftover carry remains after both lists end (e.g., `9999999 + 9999` or `5 + 5`).
- **Beginner intuition:** At each step, start `sum = carry`. If `l1` is non-null, add its value and advance `l1`. If `l2` is non-null, add its value and advance `l2`. The new digit is `sum % 10`, and the carry to the next column is `sum / 10`.
- **Note on optimality:** This is already asymptotically optimal in both time and space for linked-list output.

## F. Step-by-Step Dry Run

Tracing **Example 1:** `l1 = [2, 4, 3]` (`342`), `l2 = [5, 6, 4]` (`465`).

| Step | `l1` node | `l2` node | Incoming `carry` | `sum` | Digit (`sum % 10`) | New `carry` (`sum / 10`) | Result list so far |
| --- | --- | --- | --- | --- | --- | --- | --- |
| Init | `2` | `5` | `0` | — | — | `0` | `dummy(0)` |
| 1 | `2` → `4` | `5` → `6` | `0` | `0 + 2 + 5 = 7` | `7` | `0` | `dummy -> 7` |
| 2 | `4` → `3` | `6` → `4` | `0` | `0 + 4 + 6 = 10` | `0` | `1` | `dummy -> 7 -> 0` |
| 3 | `3` → `null` | `4` → `null` | `1` | `1 + 3 + 4 = 8` | `8` | `0` | `dummy -> 7 -> 0 -> 8` |
| Stop | `null` | `null` | `0` | Loop exits | — | — | Return `dummy.next` (`7 -> 0 -> 8`) |

Bonus check for leftover carry (**Example 3:** last step): after all 7 nodes of `l1` and 4 nodes of `l2` are consumed, `l1 = null`, `l2 = null`, `carry = 1`. The condition `|| carry` runs one final iteration: `sum = 1`, digit `1`, `carry = 0`, appending the 8th node `1` → `[8,9,9,9,0,0,0,1]`.

## G. Visual Explanation

```mermaid
flowchart LR
    S["Init: dummy(0), curr = &dummy, carry = 0"] --> C{"l1 || l2 || carry ?"}
    C -- Yes --> A["sum = carry; add l1->val / l2->val if non-null"]
    A --> B["carry = sum / 10; append Node(sum % 10)"]
    B --> D["Advance curr = curr->next"]
    D --> C
    C -- No --> E["Return dummy.next"]
```

The loop treats both input lists and the carry uniformly: as long as there is any remaining digit or carry, it computes the next column sum, appends `sum % 10` to `curr->next`, updates `carry`, and moves forward.

[Open interactive visualization](./visualization.html)

## H. C++ Solution

```cpp
/*
 * Problem: 2. Add Two Numbers
 * Difficulty: Medium
 * Primary Topic: Linked List
 * Approach: Iterative digit-by-digit addition with carry and dummy head
 * Time Complexity: O(max(m, n))
 * Space Complexity: O(max(m, n))
 * Link: https://leetcode.com/problems/add-two-numbers/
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
    ListNode* addTwoNumbers(ListNode* l1, ListNode* l2) {
        ListNode dummy(0);
        ListNode* curr = &dummy;
        int carry = 0;

        while (l1 || l2 || carry) {
            int sum = carry;

            if (l1) {
                sum += l1->val;
                l1 = l1->next;
            }

            if (l2) {
                sum += l2->val;
                l2 = l2->next;
            }

            carry = sum / 10;

            curr->next = new ListNode(sum % 10);
            curr = curr->next;
        }

        return dummy.next;
    }
};
```

### Code Walkthrough
- `ListNode dummy(0); ListNode* curr = &dummy;` creates a stack-allocated sentinel node (no heap leak for the dummy itself).
- `while (l1 || l2 || carry)` keeps iterating until both lists are exhausted **and** no carry remains.
- `if (l1)` and `if (l2)` safely read and advance each list independently, naturally treating exhausted lists as `0`.
- `carry = sum / 10;` and `new ListNode(sum % 10)` split `sum` into carry and single output digit.
- `return dummy.next;` skips the sentinel and returns the actual head of the sum list.

## I. Complexity Analysis

- **Time Complexity:** `O(max(m, n))`, where `m` and `n` are the lengths of `l1` and `l2`. Each iteration advances at least one list pointer or clears the final carry, so the loop executes at most `max(m, n) + 1` times with `O(1)` work per step.
- **Space Complexity:** `O(max(m, n))` to store the newly allocated output linked list (at most `max(m, n) + 1` nodes). Auxiliary working memory beyond the returned list is `O(1)` (`dummy`, `curr`, `carry`, `sum`).

## J. Key Learnings

- **Main DSA concept:** Dummy-head linked list construction combined with digit-by-digit carry simulation.
- **Key observation:** Reverse digit order matches the direction of grade-school addition, eliminating the need to reverse inputs or use big integers.
- **Common mistakes:**
  - Forgetting `|| carry` in the loop condition (fails on `5 + 5` or Example 3).
  - Dereferencing `l1->val` or `l2->val` when one list is shorter.
  - Using integer conversion and overflowing 64-bit `long long`.
- **When to reuse this pattern:** Anytime two arbitrarily long numbers or streams are added from least significant digit to most significant digit, or whenever constructing a linked list from scratch (use a stack dummy node).
- **Similar problems:**
  - [Multiply Strings](https://leetcode.com/problems/multiply-strings/) (Medium)
  - [Add Binary](https://leetcode.com/problems/add-binary/) (Medium)
  - [Sum of Two Integers](https://leetcode.com/problems/sum-of-two-integers/) (Medium)
  - [Add Strings](https://leetcode.com/problems/add-strings/) (Easy)
