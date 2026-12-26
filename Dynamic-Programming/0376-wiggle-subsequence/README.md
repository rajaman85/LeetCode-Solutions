# 376. Wiggle Subsequence

## A. Problem Overview

| Field | Details |
| :--- | :--- |
| **Problem Number** | 376 |
| **Title** | Wiggle Subsequence |
| **Difficulty** | Medium |
| **Topics & Patterns** | Array, Dynamic Programming (State Machine / Rolling DP), Greedy |
| **LeetCode URL** | [https://leetcode.com/problems/wiggle-subsequence/](https://leetcode.com/problems/wiggle-subsequence/) |
| **C++ Solution** | [0376-wiggle-subsequence.cpp](./0376-wiggle-subsequence.cpp) |

## B. Understand the Problem

- **What is given?** An integer array `nums`.
- **What do we need to find?** The length of the longest **wiggle subsequence** of `nums`.
- **Constraints & rules:**
  - Successive differences in a wiggle sequence strictly alternate between positive (`+`) and negative (`-`).
  - The first difference can be either positive or negative.
  - Sequences of length `1` (and length `2` with non-equal elements) are trivially wiggle sequences.
  - Zero differences (equal consecutive values) are **not** allowed.
  - `1 <= nums.length <= 1000`
  - `0 <= nums[i] <= 1000`
  - Follow-up: Solve it in `O(n)` time.
- **Expected output:** A single integer — the longest wiggle subsequence length.

## C. Examples

### Example 1

```text
Input: nums = [1,7,4,9,2,5]
Output: 6
Explanation: The entire sequence is a wiggle sequence with differences (6, -3, 5, -7, 3).
```

### Example 2

```text
Input: nums = [1,17,5,10,13,15,10,5,16,8]
Output: 7
Explanation: There are several subsequences that achieve this length.
One is [1, 17, 10, 13, 10, 16, 8] with differences (16, -7, 3, -3, 6, -8).
```

### Example 3

```text
Input: nums = [1,2,3,4,5,6,7,8,9]
Output: 2
```

**Why Example 3 gives 2:** Because every difference is positive, you can only keep two elements (one upward step), e.g., `[1, 9]`.

## D. Brute Force Approach

- **Brute force:** Try all `2^n` subsequences and check if adjacent differences alternate in sign — `O(n * 2^n)`.
- **Standard `O(n^2)` DP:** Maintain `up[i]` and `down[i]` (longest wiggle ending at index `i` with an upward/downward final step) by scanning all previous indices `j < i`. That takes `O(n^2)` time and `O(n)` space.
- **Why optimize?** We only care about the best `up` and `down` lengths seen so far, not which exact earlier index ended them!

## E. Optimized Approach

### Main Observation (Two-State Rolling DP / Peak-Valley Counting)

Track just two integers while scanning left to right:
- `up`: length of the longest wiggle subsequence seen so far whose **last step went UP**.
- `down`: length of the longest wiggle subsequence seen so far whose **last step went DOWN**.

Start both at `1` (the first element alone). At each step `i` from `1` to `n - 1`:
1. **If `nums[i] > nums[i - 1]` (going up):** We can extend the best subsequence that ended going *down* → `up = down + 1`. (`down` stays unchanged.)
2. **If `nums[i] < nums[i - 1]` (going down):** We can extend the best subsequence that ended going *up* → `down = up + 1`. (`up` stays unchanged.)
3. **If `nums[i] == nums[i - 1]` (flat):** Do nothing!

### Why Is `up = down + 1` Always Valid?

Think about an increasing run like `5 -> 10 -> 13 -> 15`:
- Even though `down` was fixed when we left `5`, we can safely replace the end of the upward subsequence with `10`, then `13`, then `15` (a higher peak is strictly better to drop down from!).
- Because `down` didn't change during the upward climb, `up = down + 1` stays equal to `down + 1` the whole time — it effectively counts every **direction change (peak or valley)**.

### Beginner Intuition

Every time the graph switches from climbing to falling (or falling to climbing), you earn `+1` to your wiggle length. Monotonic stretches in the same direction only upgrade your peak/valley position without adding a new turn.

## F. Step-by-Step Dry Run

Trace on **Example 2**: `nums = [1, 17, 5, 10, 13, 15, 10, 5, 16, 8]`

| `i` | `nums[i-1]` → `nums[i]` | Direction | Update | `up` | `down` |
| :--- | :--- | :--- | :--- | :--- | :--- |
| Init | — | — | — | `1` | `1` |
| `1` | `1 → 17` | UP | `up = down + 1 = 2` | `2` | `1` |
| `2` | `17 → 5` | DOWN | `down = up + 1 = 3` | `2` | `3` |
| `3` | `5 → 10` | UP | `up = down + 1 = 4` | `4` | `3` |
| `4` | `10 → 13` | UP | `up = down + 1 = 4` | `4` | `3` |
| `5` | `13 → 15` | UP | `up = down + 1 = 4` | `4` | `3` |
| `6` | `15 → 10` | DOWN | `down = up + 1 = 5` | `4` | `5` |
| `7` | `10 → 5` | DOWN | `down = up + 1 = 5` | `4` | `5` |
| `8` | `5 → 16` | UP | `up = down + 1 = 6` | `6` | `5` |
| `9` | `16 → 8` | DOWN | `down = up + 1 = 7` | `6` | `7` |

Final return value: `max(up, down) = max(6, 7) = 7`.

## G. Visual Explanation

```mermaid
flowchart TD
    Init["Init: up = 1, down = 1"] --> Loop["For i = 1 to n - 1"]
    Loop --> Cmp{"Compare nums[i] and nums[i - 1]"}
    Cmp -->|"nums[i] > nums[i - 1]"| Up["up = down + 1"]
    Cmp -->|"nums[i] < nums[i - 1]"| Down["down = up + 1"]
    Cmp -->|"equal"| Flat["Keep up and down unchanged"]
    Up --> Next["Next index"]
    Down --> Next
    Flat --> Next
    Next --> Done["Return max(up, down)"]
```

Notice how `up` and `down` alternate taking the lead: repeated steps in the same direction keep the count flat until the trend reverses.

## H. C++ Solution

```cpp
/*
 * Problem: 376. Wiggle Subsequence
 * Difficulty: Medium
 * Primary Topic: Dynamic Programming
 * Approach: Track longest alternating up/down subsequence lengths in one pass
 * Time Complexity: O(n)
 * Space Complexity: O(1)
 * Link: https://leetcode.com/problems/wiggle-subsequence/
 */

class Solution {
public:
    int wiggleMaxLength(vector<int>& nums) {
        int n = nums.size();

        if (n == 0) return 0;

        int up = 1, down = 1;

        for (int i = 1; i < n; i++) {
            if (nums[i] > nums[i - 1]) {
                up = down + 1;
            }
            else if (nums[i] < nums[i - 1]) {
                down = up + 1;
            }
        }

        return max(up, down);
    }
};
```

### Code Breakdown

- `if (n == 0) return 0;` is a clean defensive guard (constraints guarantee `n >= 1`, so `up = down = 1` safely handles `n == 1`).
- `int up = 1, down = 1;` initializes both state lengths with the single element `nums[0]`.
- `if (nums[i] > nums[i - 1]) up = down + 1;` updates the best upward-ending wiggle length.
- `else if (nums[i] < nums[i - 1]) down = up + 1;` updates the best downward-ending wiggle length.
- Equal adjacent elements trigger neither branch and are silently skipped.
- `return max(up, down);` outputs the overall longest wiggle length.

## I. Complexity Analysis

- **Time Complexity:** `O(n)` — a single linear pass over `nums` from index `1` to `n - 1`.
- **Space Complexity:** `O(1)` — only two state integers (`up`, `down`) plus loop variables.

## J. Key Learnings

- **Main DSA Concept:** State-machine / alternating-state DP with constant-space compression (also equivalent to greedy peak/valley counting).
- **Key Observation:** Replacing an intermediate value in a monotonic run with a more extreme peak/valley never hurts future turns.
- **Common Mistakes:**
  - Doing `up++` or `down++` instead of `up = down + 1` / `down = up + 1` (that counts *all* increasing/decreasing steps instead of *alternating* turns!).
  - Counting equal elements (`nums[i] == nums[i - 1]`) as a valid wiggle step.
- **When to Reuse This Pattern:** Longest alternating subsequences, stock buy/sell state machines, or any problem tracking the best answer ending in one of a few mutually exclusive states.
- **Similar Problems:**
  - [Rearrange Array Elements by Sign](https://leetcode.com/problems/rearrange-array-elements-by-sign/) (Medium)
