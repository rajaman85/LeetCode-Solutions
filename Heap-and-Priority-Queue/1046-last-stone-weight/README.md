# 1046. Last Stone Weight

## A. Problem Overview

- **Problem Number:** 1046
- **Title:** Last Stone Weight
- **Difficulty:** Easy
- **Topics & Patterns:** Array, Heap (Priority Queue)
- **LeetCode URL:** [https://leetcode.com/problems/last-stone-weight/](https://leetcode.com/problems/last-stone-weight/)
- **C++ Solution:** [./1046-last-stone-weight.cpp](./1046-last-stone-weight.cpp)

## B. Understand the Problem

- **What is given?** An integer array `stones` representing the weights of stones.
- **What do we need to find?** The weight of the last remaining stone after repeatedly smashing the **two heaviest** stones together.
- **Smash rules** (let `x` and `y` be the two heaviest with `x <= y`):
  - If `x == y`, both stones are destroyed.
  - If `x != y`, the smaller stone is destroyed and the heavier stone becomes `y - x`.
- **Expected output:** The weight of the single remaining stone, or `0` if all stones are destroyed.

## C. Examples

**Example 1:**

- **Input:** `stones = [2,7,4,1,8,1]`
- **Output:** `1`
- **Explanation:**
  - Combine 7 and 8 to get 1 -> `[2,4,1,1,1]`
  - Combine 2 and 4 to get 2 -> `[2,1,1,1]`
  - Combine 2 and 1 to get 1 -> `[1,1,1]`
  - Combine 1 and 1 to get 0 -> `[1]`
  - The weight of the last stone is `1`.

**Example 2:**

- **Input:** `stones = [1]`
- **Output:** `1`
- **Explanation:** Only one stone exists, so no smash occurs and its weight `1` is returned.

**Constraints:**

- `1 <= stones.length <= 30`
- `1 <= stones[i] <= 1000`

## D. Brute Force Approach

Repeatedly sort the entire array inside a `while (stones.size() > 1)` loop, pop the last two elements, and insert the difference back if non-zero.

- **Time Complexity:** `O(n^2 log n)` because sorting runs up to `n - 1` times.
- **Space Complexity:** `O(1)` auxiliary (or `O(log n)` for sort stack).
- **Why optimize?** Sorting every time just to find the largest two stones wastes work. A max-heap extracts the top two and inserts the leftover stone in `O(log n)` per round.

## E. Optimized Approach

The submitted solution uses a **max-heap** (`priority_queue<int>`).

- **Main observation:** Each turn only asks for two operations: "give me the current maximum twice" and "insert a new stone weight". That is the textbook use case for a max-heap.
- **Implementation nuance in the submitted code:** When `x == y`, instead of leaving both stones out, the code pushes `0` (`else { pq.push(0); }`).
  - Why does this still produce the exact right answer? A dummy stone of weight `0` stays at the bottom of the max-heap until all heavier stones are finished. Smashing any positive stone `w` with `0` yields `w - 0 = w`, and smashing `0` with `0` yields `0`.
  - This guarantees the heap never becomes empty, so `return pq.top();` is always safe without checking `pq.empty()`.
  - The tiny trade-off is that the loop always runs `n - 1` times instead of stopping early if stones cancel out in pairs.

## F. Step-by-Step Dry Run

Trace on Example 1: `stones = [2, 7, 4, 1, 8, 1]`.

Initial max-heap `pq` (sorted descending view for clarity): `[8, 7, 4, 2, 1, 1]`.

| Turn | `pq.size() > 1`? | Pop `x`, `y` | Comparison | Pushed to `pq` | `pq` after turn |
|-----:|------------------|--------------|------------|----------------|-----------------|
| 1 | Yes (`6 > 1`) | `x = 8, y = 7` | `8 != 7` | `8 - 7 = 1` | `[4, 2, 1, 1, 1]` |
| 2 | Yes (`5 > 1`) | `x = 4, y = 2` | `4 != 2` | `4 - 2 = 2` | `[2, 1, 1, 1]` |
| 3 | Yes (`4 > 1`) | `x = 2, y = 1` | `2 != 1` | `2 - 1 = 1` | `[1, 1, 1]` |
| 4 | Yes (`3 > 1`) | `x = 1, y = 1` | `1 == 1` | `0` (dummy) | `[1, 0]` |
| 5 | Yes (`2 > 1`) | `x = 1, y = 0` | `1 != 0` | `1 - 0 = 1` | `[1]` |
| End | No (`1 > 1` false) | — | — | — | `pq.top() = 1` |

Output: `1`. Matches Example 1!

## G. Visual Explanation

```mermaid
flowchart TD
    A["Input: stones array"] --> B["Build max-heap pq from stones"]
    B --> C{"pq.size() > 1?"}
    C -- "Yes" --> D["Pop heaviest x, then second heaviest y"]
    D --> E{"x != y?"}
    E -- "Yes" --> F["Push (x - y) into pq"]
    E -- "No" --> G["Push 0 into pq"]
    F --> C
    G --> C
    C -- "No" --> H["Return pq.top()"]
```

Notice how `else { pq.push(0); }` keeps the heap invariant simple: `pq` shrinks by exactly 1 every iteration, ending with size 1.

## H. C++ Solution

```cpp
/*
 * Problem: 1046. Last Stone Weight
 * Difficulty: Easy
 * Primary Topic: Heap and Priority Queue
 * Approach: Max-heap repeatedly smashing the two heaviest stones
 * Time Complexity: O(n log n)
 * Space Complexity: O(n)
 * Link: https://leetcode.com/problems/last-stone-weight/
 */

class Solution {
public:
    int lastStoneWeight(vector<int>& stones) {
        priority_queue<int> pq(stones.begin(),stones.end());

        while(pq.size()>1){
            int x=pq.top(); pq.pop();
            int y=pq.top(); pq.pop();

            if(x != y){
                pq.push(x-y);
            }
            else{
                pq.push(0);
            }
        }
        return pq.top();
    }
};
```

**Code Walkthrough:**

- `priority_queue<int> pq(stones.begin(), stones.end());` builds the max-heap in `O(n)` time using C++'s iterator range constructor (`std::make_heap`).
- Because it's a max-heap, the first pop `x` is always `>=` the second pop `y`, so `x - y` is always positive when `x != y`.
- Pushing `0` when `x == y` ensures `pq` is never empty at `return pq.top();`. (Alternatively, one can omit `else { pq.push(0); }` and finish with `return pq.empty() ? 0 : pq.top();`.)

## I. Complexity Analysis

- **Time Complexity:** `O(n log n)`
  - Heapifying `stones` takes `O(n)`.
  - The loop runs exactly `n - 1` iterations (each reduces heap size by 1), performing 2 pops and 1 push per iteration at `O(log n)` each.
  - Total: `O(n log n)`.
- **Space Complexity:** `O(n)` to store all stone weights inside `pq`.

## J. Key Learnings

- **Main DSA Concept:** Dynamic maximum extraction and re-insertion with a **max-heap**.
- **Key Observation:** Range-constructing `priority_queue<int> pq(v.begin(), v.end())` builds the heap in `O(n)` instead of `O(n log n)`.
- **Common Mistakes:**
  - Calling `pq.top()` at the end without guarding against an empty heap (if you skip pushing `0` when stones cancel equally).
  - Forgetting that the first popped stone `x` is the heavier one, so computing `y - x` would push a negative number.
- **Code Caveat:** Pushing `0` on `x == y` is valid here only because all real stone weights are positive (or non-negative), so `0` always stays at the bottom of the max-heap; it trades slightly extra loop iterations for skipping an `empty()` check.
- **When to Reuse This Pattern:** Simulation problems where you repeatedly combine, merge, or collide the largest (or smallest) two elements.
- **Similar Problems:** No direct similar questions listed on LeetCode for this problem, though the pattern matches *Minimum Cost to Connect Sticks* / *Huffman Coding* (using a min-heap instead).
