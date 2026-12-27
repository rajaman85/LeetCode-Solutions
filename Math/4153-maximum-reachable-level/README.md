# 4153. Maximum Reachable Level

## A. Problem Overview

- **Problem:** 4153. Maximum Reachable Level
- **Difficulty:** Easy
- **Topics / Patterns:** Math, Greedy
- **Language:** C++
- **LeetCode Link:** [https://leetcode.com/problems/maximum-reachable-level/](https://leetcode.com/problems/maximum-reachable-level/)
- **Solution File:** [4153-maximum-reachable-level.cpp](./4153-maximum-reachable-level.cpp)

## B. Understand the Problem

You start at level `x` (`1 <= x <= 100`) with `t` total minutes (`1 <= t <= 1000`):
- Each level up from `p < 70` to `p + 1` costs `fastRate` minutes.
- Each level up from `p >= 70` to `p + 1` costs `slowRate` minutes.
- Partial levels don't count, and level is capped at `100`.
- Return the maximum reachable level.

## C. Examples

- **Example 1:** `x = 68, fastRate = 2, slowRate = 5, t = 9` → **`71`**
  - `68 -> 70`: `2 * 2 = 4` min (`t` left: `5`). `70 -> 71`: `5` min (`t` left: `0`).
- **Example 2:** `x = 70, fastRate = 2, slowRate = 5, t = 12` → **`72`**
  - `70 -> 72`: `2 * 5 = 10` min (`t` left: `2 < 5`).

Constraints: `1 <= x <= 100`, `1 <= fastRate <= slowRate <= 100`, `1 <= t <= 1000`.

## D. Brute Force Approach

Simulating one level-up at a time in a `while` loop takes `O(100)` (also tiny, since max level is `100`). Direct integer division avoids the loop altogether.

## E. Optimized Approach

Handle the two rate tiers in order:
1. If `x < 70`, buy up to `min(70 - x, t / fastRate)` fast levels and subtract the spent time from `t`.
2. If now `x >= 70 && x < 100`, buy up to `min(100 - x, t / slowRate)` slow levels.
3. Return `x`.

*(Unused fast-tier time carries cleanly into the slow tier — it is always exact because you cannot skip level `70` and every level `>= 70` costs `slowRate`.)*

## F. Step-by-Step Dry Run

`x = 68, fastRate = 2, slowRate = 5, t = 9`:

| Phase | Condition | Available Cap | Affordable Levels | New `x` | Remaining `t` |
| :--- | :--- | :---: | :---: | :---: | :---: |
| Fast (`< 70`) | `68 < 70` | `70 - 68 = 2` | `min(2, 9/2) = 2` | `70` | `9 - 4 = 5` |
| Slow (`70..99`) | `70 >= 70 && 70 < 100` | `100 - 70 = 30` | `min(30, 5/5) = 1` | **`71`** | `0` |

## G. Visual Explanation

```mermaid
flowchart LR
    A["Start at level x with time t"] --> B{"x < 70?"}
    B -- Yes --> C["fastLevels = min(70 - x, t / fastRate)"]
    C --> D["x += fastLevels, t -= fastLevels * fastRate"]
    B -- No --> E{"70 <= x < 100?"}
    D --> E
    E -- Yes --> F["slowLevels = min(100 - x, t / slowRate)"]
    F --> G["x += slowLevels"]
    E -- No --> H["Return x"]
    G --> H
```

## H. C++ Solution

```cpp
class Solution {
public:
    int maxLevel(int x, int fastRate, int slowRate, int t) {
        if(x<70){
            int levelToSeventy= 70-x;
            int fastLevels= min(levelToSeventy,t/fastRate);
            x+=fastLevels;
            t-=fastLevels*fastRate;
        }
        if(x>=70 && x<100){
            int levelsToMax=100-x;
            int slowLevels = min (levelsToMax, t/slowRate);
            x+=slowLevels;
        }
        return x;
    }
};
```

## I. Complexity Analysis

- **Time Complexity:** `O(1)` — constant arithmetic operations.
- **Space Complexity:** `O(1)` — only a few scalar integers.

## J. Key Learnings

- **Main Concept:** Piecewise linear / tiered resource consumption in `O(1)`.
- **Common Mistake:** Forgetting to cap at level `100` or forgetting to subtract `fastLevels * fastRate` from `t` before the slow phase.
- **Reuse:** Progressive tax brackets, tiered pricing calculators, XP/level systems.
