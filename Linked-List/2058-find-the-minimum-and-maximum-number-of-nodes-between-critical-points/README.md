# 2058. Find the Minimum and Maximum Number of Nodes Between Critical Points

## A. Problem Overview

- **Problem:** 2058. Find the Minimum and Maximum Number of Nodes Between Critical Points
- **Difficulty:** Medium
- **Topics / Patterns:** Linked List
- **Language:** C++
- **LeetCode Link:** [https://leetcode.com/problems/find-the-minimum-and-maximum-number-of-nodes-between-critical-points/](https://leetcode.com/problems/find-the-minimum-and-maximum-number-of-nodes-between-critical-points/)
- **Solution File:** [2058-find-the-minimum-and-maximum-number-of-nodes-between-critical-points.cpp](./2058-find-the-minimum-and-maximum-number-of-nodes-between-critical-points.cpp)

## B. Understand the Problem

A node in a singly linked list (strictly between a previous and next node) is a **critical point** if it is strictly greater than both neighbors (local max) or strictly smaller than both neighbors (local min).

Return `[minDistance, maxDistance]` between any two distinct critical points, or `[-1, -1]` if fewer than 2 exist.

## C. Examples

- **Example 1:** `[3,1]` → **`[-1, -1]`**.
- **Example 2:** `[5,3,1,2,5,1,2]` → **`[1, 3]`** (critical indices: `2, 4, 5` → min `5 - 4 = 1`, max `5 - 2 = 3`).
- **Example 3:** `[1,3,2,2,3,2,2,2,7]` → **`[3, 3]`** (critical indices: `1, 4`).

## D. Brute Force Approach

Store all critical point indices in a vector and compare pairs.

- **Time Complexity:** `O(n)`.
- **Space Complexity:** `O(n)`.

## E. Optimized Approach

Critical point indices arrive in **strictly increasing order**, so:
- `maxDistance` is always `last - first`.
- `minDistance` is always the minimum gap `index - prev` between **consecutive** critical points.

Walk `a = head`, `b = head->next`, and `b->next` simultaneously, tracking only `first`, `prev`, and `minDist` in `O(1)` extra space.

## F. Step-by-Step Dry Run

`[5, 3, 1, 2, 5, 1, 2]`:

| `index` | `(a, b, b->next)` | Critical? | `first` | `prev` | `minDist` | `maxDist` |
| :---: | :---: | :---: | :---: | :---: | :---: | :---: |
| 1 | `(5, 3, 1)` | No | -1 | -1 | INF | -1 |
| 2 | `(3, 1, 2)` | Min! | 2 | 2 | INF | -1 |
| 3 | `(1, 2, 5)` | No | 2 | 2 | INF | -1 |
| 4 | `(2, 5, 1)` | Max! | 2 | 4 | `2` | `2` |
| 5 | `(5, 1, 2)` | Min! | 2 | 5 | **`1`** | **`3`** |

Output: **`[1, 3]`**.

## G. Visual Explanation

```mermaid
flowchart LR
    A["Slide (a, b, b->next)"] --> B{"b is local max or local min?"}
    B -- No --> A
    B -- Yes --> C{"first == -1?"}
    C -- Yes --> D["first = prev = index"]
    C -- No --> E["minDist = min(minDist, index - prev); ans[1] = index - first; prev = index"]
    D --> A
    E --> A
```

## H. C++ Solution

```cpp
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
    vector<int> nodesBetweenCriticalPoints(ListNode* head) {
        vector<int> ans = {-1, -1};

        int first = -1, prev = -1;
        int minDist = INT_MAX;
        int index = 1;

        ListNode* a = head;
        ListNode* b = head->next;

        while (b && b->next) {
            if ((b->val > a->val && b->val > b->next->val) ||
                (b->val < a->val && b->val < b->next->val)) {

                if (first == -1) {
                    first = index;
                } else {
                    minDist = min(minDist, index - prev);
                    ans[1] = index - first;
                }

                prev = index;
            }

            a = b;
            b = b->next;
            index++;
        }

        if (ans[1] == -1)
            return ans;

        ans[0] = minDist;
        return ans;
    }
};
```

- Checking `ans[1] == -1` cleanly handles both 0 and 1 critical points.

## I. Complexity Analysis

- **Time Complexity:** `O(n)` — single pass through the list.
- **Space Complexity:** `O(1)` — only integer trackers and pointers.

## J. Key Learnings

- **Main Concept:** When indices arrive sorted, `min` gap is adjacent and `max` gap is `last - first`.
- **Common Mistake:** Using `>=` / `<=` instead of strict `>` / `<` when detecting local extrema.
