# 155. Min Stack

## A. Problem Overview

| Field | Details |
| --- | --- |
| **Problem #** | 155 |
| **Title** | Min Stack |
| **Difficulty** | Medium |
| **Topics & Patterns** | Stack, Design |
| **LeetCode URL** | [https://leetcode.com/problems/min-stack/](https://leetcode.com/problems/min-stack/) |
| **C++ Solution** | [0155-min-stack.cpp](./0155-min-stack.cpp) |

## B. Understand the Problem

- **What is given?** A sequence of stack operations: `MinStack()`, `push(val)`, `pop()`, `top()`, and `getMin()`.
- **What do we need to design?** A stack data structure that supports all four operations (`push`, `pop`, `top`, `getMin`) in **`O(1)` time**.
- **Conditions:**
  - `-2^31 <= val <= 2^31 - 1` (values span the full 32-bit signed integer range).
  - `pop`, `top`, and `getMin` are always called on non-empty stacks.
  - Multiple copies of the same minimum value may be pushed and popped.
- **Expected output:** `top()` returns the most recently pushed value; `getMin()` returns the smallest value currently inside the stack.

### Constraints

- -2^(31) <= val <= 2^(31) - 1
- Methods pop, top and getMin operations will always be called on non-empty stacks.
- At most 3 * 10^(4) calls will be made to push, pop, top, and getMin.

## C. Examples

**Example 1:**

- **Input:**
  - `["MinStack","push","push","push","getMin","pop","top","getMin"]`
  - `[[],[-2],[0],[-3],[],[],[],[]]`
- **Output:** `[null,null,null,null,-3,null,0,-2]`
- **Explanation:**
  - `MinStack minStack = new MinStack();`
  - `minStack.push(-2);` -> stack `[-2]`, min `-2`
  - `minStack.push(0);` -> stack `[-2, 0]`, min `-2`
  - `minStack.push(-3);` -> stack `[-2, 0, -3]`, min `-3`
  - `minStack.getMin();` -> returns `-3`
  - `minStack.pop();` -> removes `-3`; stack `[-2, 0]`, min `-2`
  - `minStack.top();` -> returns `0`
  - `minStack.getMin();` -> returns `-2`

## D. Brute Force Approach

Store elements in a normal stack (or `vector<int>`). When `getMin()` is called, scan all elements currently in the stack to find the minimum.

- **Time Complexity:** `O(1)` for `push`, `pop`, `top`, but **`O(n)`** for `getMin()`.
- **Space Complexity:** `O(n)`.
- **Why optimize?** The problem explicitly requires **`O(1)` time for every operation**. If a caller alternates `push` and `getMin` `3 * 10^4` times, scanning takes `O(n^2)` total time and violates the design requirement. A single integer variable `currentMin` also fails on `pop()`, because once the minimum is popped we would lose track of the *previous* minimum.

## E. Optimized Approach

- **Main observation:** Because elements are only removed in LIFO order, the history of running minimums also behaves like a stack! When a minimum element is popped, the minimum reverts to whatever it was *before* that element arrived.
- **Data structures:** Two stacks:
  1. `st`: the regular stack holding all pushed values.
  2. `minSt`: an auxiliary stack whose top is always the current minimum of `st`.
- **Why it works:**
  - On `push(val)`: always push `val` to `st`. Push `val` to `minSt` if `minSt` is empty or `val <= minSt.top()`.
    - The **`<=`** (not `<`) is crucial! If the current minimum `-2` is pushed twice, we push `-2` twice onto `minSt`. Later, popping the first `-2` removes only one `-2` from `minSt`, so `getMin()` still accurately reports `-2`.
  - On `pop()`: if `st.top() == minSt.top()`, also pop `minSt`. Then pop `st`.
  - On `top()`: return `st.top()`.
  - On `getMin()`: return `minSt.top()`.
- **Beginner intuition:** Think of `minSt` as a stack of sticky notes recording "new record low (or tie)!" every time one arrives. When that record-holding item leaves the stack, you peel off its sticky note, revealing the previous record underneath.
- **Alternative approaches worth knowing:**
  - Storing `pair<int, int>` (`{val, runningMin}`) in a single stack uses identical `O(n)` worst-case space and slightly more memory when values mostly increase, whereas this separate `minSt` saves space on increasing inputs.
  - A clever math encoding trick (`2 * val - min`) achieves `O(1)` *extra* space, but requires `long long` to prevent 32-bit overflow and is harder to read/debug. The two-stack approach here is the clearest, safest interview standard.

## F. Step-by-Step Dry Run

Tracing Official Example 1:

| Operation | `st` (bottom -> top) | `minSt` (bottom -> top) | Return / Note |
| --- | --- | --- | --- |
| `MinStack()` | `[]` | `[]` | initialized |
| `push(-2)` | `[-2]` | `[-2]` | `minSt` empty -> push `-2` |
| `push(0)` | `[-2, 0]` | `[-2]` | `0 > -2` -> `minSt` unchanged |
| `push(-3)` | `[-2, 0, -3]` | `[-2, -3]` | `-3 <= -2` -> push `-3` |
| `getMin()` | `[-2, 0, -3]` | `[-2, -3]` | returns **`-3`** |
| `pop()` | `[-2, 0]` | `[-2]` | `st.top() == minSt.top() (-3)` -> pop both |
| `top()` | `[-2, 0]` | `[-2]` | returns **`0`** |
| `getMin()` | `[-2, 0]` | `[-2]` | returns **`-2`** |

### Duplicate Minimum Check (why `<=` matters)

Suppose we push `2`, then push `2`, then `pop()`, then `getMin()`:
- After `push(2), push(2)`: `st = [2, 2]`, `minSt = [2, 2]`.
- After `pop()`: `st.top() == minSt.top()` pops one `2` from each -> `st = [2]`, `minSt = [2]`.
- `getMin()` safely returns `2` (whereas `<` would have left `minSt` empty and crashed!).

## G. Visual Explanation

```mermaid
flowchart LR
    subgraph push_op["push(val)"]
        P1["st.push(val)"] --> P2{"minSt empty OR val <= minSt.top()?"}
        P2 -->|Yes| P3["minSt.push(val)"]
        P2 -->|No| P4["Leave minSt unchanged"]
    end

    subgraph pop_op["pop()"]
        O1{"st.top() == minSt.top()?"} -->|Yes| O2["minSt.pop()"]
        O1 -->|No| O3["st.pop()"]
        O2 --> O3
    end

    subgraph query_op["O(1) Queries"]
        Q1["top() returns st.top()"]
        Q2["getMin() returns minSt.top()"]
    end
```

Every new minimum (or tie) is mirrored onto `minSt`, so `minSt.top()` stays permanently synchronized with the minimum element of `st`.

## H. C++ Solution

```cpp
/*
 * Problem: 155. Min Stack
 * Difficulty: Medium
 * Primary Topic: Stack and Queue
 * Approach: Auxiliary min-stack tracking running minimums
 * Time Complexity: O(1) per op
 * Space Complexity: O(n)
 * Link: https://leetcode.com/problems/min-stack/
 */

class MinStack {
public:
    stack<int> st;
    stack<int> minSt;

    MinStack() {
    }

    void push(int val) {
        st.push(val);

        if (minSt.empty() || val <= minSt.top()) {
            minSt.push(val);
        }
    }

    void pop() {
        if (st.top() == minSt.top()) {
            minSt.pop();
        }

        st.pop();
    }

    int top() {
        return st.top();
    }

    int getMin() {
        return minSt.top();
    }
};
```

### Code Walkthrough

- `stack<int> st;` stores every pushed element in LIFO order.
- `stack<int> minSt;` stores only elements that are less than or equal to all elements below them.
- `if (minSt.empty() || val <= minSt.top())` pushes duplicates of the minimum so `pop()` stays balanced.
- `if (st.top() == minSt.top()) minSt.pop();` removes the minimum record only when the matching element is popped from `st`, and checks before `st.pop()` so `st.top()` is still accessible.
- Caveat: `pop()`, `top()`, and `getMin()` do not guard against empty stacks because the problem guarantees they are only called when non-empty. Also, standalone compilation requires `#include <stack>`.

## I. Complexity Analysis

- **Time Complexity:** `O(1)` per operation (`push`, `pop`, `top`, `getMin`) — each method performs at most one or two constant-time stack operations.
- **Space Complexity:** `O(n)` — where `n` is the number of elements currently in the stack. `st` holds `n` elements; `minSt` holds between `1` (strictly increasing pushes) and `n` (non-increasing pushes) elements.

## J. Key Learnings

- **Main DSA concept:** Stack design with auxiliary state tracking.
- **Key observation:** The minimum value at every stack depth can be maintained in a parallel stack because LIFO removals unwind minimums in exact reverse order.
- **Common mistakes:**
  - Using `val < minSt.top()` instead of `val <= minSt.top()`, which breaks on duplicate minimums.
  - Popping `st` before comparing `st.top() == minSt.top()`.
  - Assuming a single `minVal` variable is enough (breaks as soon as that element is popped).
- **When to reuse this pattern:** Designing stacks/queues that must report aggregate state (min, max, frequency) in `O(1)` time without re-scanning.
- **Similar problems:**
  - [Sliding Window Maximum](https://leetcode.com/problems/sliding-window-maximum/) (Hard)
  - [Max Stack](https://leetcode.com/problems/max-stack/) (Hard)
