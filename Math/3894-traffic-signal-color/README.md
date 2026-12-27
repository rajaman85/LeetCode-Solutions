# 3894. Traffic Signal Color

## A. Problem Overview

- **Problem:** 3894. Traffic Signal Color
- **Difficulty:** Easy
- **Topics / Patterns:** Math, String, Simulation
- **Language:** C++
- **LeetCode Link:** [https://leetcode.com/problems/traffic-signal-color/](https://leetcode.com/problems/traffic-signal-color/)
- **Solution File:** [3894-traffic-signal-color.cpp](./3894-traffic-signal-color.cpp)

## B. Understand the Problem

Given an integer `timer` (`0 <= timer <= 1000`), return the traffic signal state:
- `timer == 0` → `"Green"`
- `timer == 30` → `"Orange"`
- `30 < timer <= 90` → `"Red"`
- Anything else → `"Invalid"`

## C. Examples

- **Example 1:** `timer = 60` → `"Red"` (`30 < 60 <= 90`).
- **Example 2:** `timer = 5` → `"Invalid"` (matches none of the rules).

## D. Brute Force Approach

No separate brute-force approach applies — the problem is already a direct `O(1)` rule mapping.

## E. Optimized Approach

Check the exact mutually exclusive conditions in order (`timer == 0`, `timer == 30`, `timer > 30 && timer <= 90`), falling back to `"Invalid"`.

## F. Step-by-Step Dry Run

| `timer` | `== 0` | `== 30` | `30 < timer <= 90` | Output |
| :---: | :---: | :---: | :---: | :---: |
| `0` | Yes | — | — | `"Green"` |
| `30` | No | Yes | — | `"Orange"` |
| `60` | No | No | Yes | `"Red"` |
| `5` | No | No | No | `"Invalid"` |
| `91` | No | No | No | `"Invalid"` |

## G. Visual Explanation

```mermaid
flowchart TD
    A["Input: timer"] --> B{"timer == 0?"}
    B -- Yes --> C["Return Green"]
    B -- No --> D{"timer == 30?"}
    D -- Yes --> E["Return Orange"]
    D -- No --> F{"30 < timer <= 90?"}
    F -- Yes --> G["Return Red"]
    F -- No --> H["Return Invalid"]
```

## H. C++ Solution

```cpp
class Solution {
public:
    string trafficSignal(int timer) {
        if (timer == 0) return "Green";
        if (timer == 30) return "Orange";
        if (timer > 30 && timer <= 90) return "Red";

        return "Invalid";
    }
};
```

## I. Complexity Analysis

- **Time Complexity:** `O(1)` — at most three integer comparisons.
- **Space Complexity:** `O(1)` — no extra data structures.

## J. Key Learnings

- **Main Concept:** Clean guard-clause conditional mapping.
- **Common Mistake:** Using `>= 30` instead of strict `> 30` (overlaps `"Orange"` at `30`) or `< 90` instead of `<= 90` (misses `90`).
