## A. Problem Overview

- **Problem:** 3842. Toggle Light Bulbs
- **Difficulty:** Easy
- **Topics & Patterns:** Array, Hash Table, Sorting, Simulation
- **LeetCode URL:** [Toggle Light Bulbs](https://leetcode.com/problems/toggle-light-bulbs/)
- **Solution File:** [3842-toggle-light-bulbs.cpp](./3842-toggle-light-bulbs.cpp)

## B. Understand the Problem

- **What is given?** An integer array `bulbs` containing bulb numbers between `1` and `100`.
- **What do we need to find?** Every bulb numbered `1..100` that ends up **ON** after toggling each bulb listed in `bulbs`.
- **Conditions:**
  - All 100 bulbs start **OFF**.
  - Seeing a bulb number toggles its state: OFF becomes ON, and ON becomes OFF.
  - Return the active bulb numbers sorted in **ascending order** (or an empty list if none are on).
- **Expected output:** A sorted `vector<int>` of bulb numbers that were toggled an **odd** number of times.

## C. Examples

### Example 1

```
Input: bulbs = [10,30,20,10]
Output: [20,30]
Explanation:
- The bulbs[0] = 10^(th) light bulb is currently off. We switch it on.
- The bulbs[1] = 30^(th) light bulb is currently off. We switch it on.
- The bulbs[2] = 20^(th) light bulb is currently off. We switch it on.
- The bulbs[3] = 10^(th) light bulb is currently on. We switch it off.
- In the end, the 20^(th) and the 30^(th) light bulbs are on.
```

### Example 2

```
Input: bulbs = [100,100]
Output: []
Explanation:
- The bulbs[0] = 100^(th) light bulb is currently off. We switch it on.
- The bulbs[1] = 100^(th) light bulb is currently on. We switch it off.
- In the end, no light bulb is on.
```

### Constraints

- `1 <= bulbs.length <= 100`
- `1 <= bulbs[i] <= 100`

## D. Brute Force Approach

Count how many times each bulb appears using a hash map (or sort `bulbs` and count consecutive runs), collect all bulbs with odd counts, and sort the final result.

- **Time Complexity:** `O(n log n)` with sorting, or `O(n + k log k)` with a hash map plus sorting the `k` remaining ON bulbs.
- **Space Complexity:** `O(n)` for the hash map (excluding output).
- **Why optimize?** Bulb IDs are strictly bounded to `[1, 100]`, so we can use a tiny direct-indexed boolean/bit array and skip sorting altogether!

## E. Optimized Approach

- **Main observation:** A bulb ends up ON if and only if it is toggled an **odd** number of times. We don't even need the exact count — just its parity (`0` for OFF, `1` for ON), updated via XOR: `state[x] ^= 1`.
- **Data structure:** Fixed-size `vector<int> state(101, 0)` indexed directly by bulb number `1..100`.
- **Algorithm:**
  1. For each `x` in `bulbs`, flip `state[x] ^= 1`.
  2. Scan `i` from `1` to `100` in ascending order; whenever `state[i]` is `1`, push `i` to `ans`.
- **Why it works:** Scanning indices `1..100` naturally produces the answer in strictly ascending order — no sorting step needed!
- **Beginner intuition:** Think of 100 numbered light switches on a wall; every time a number is called out, flip that switch, then read off the numbers whose switch is still up from left to right.

## F. Step-by-Step Dry Run

Input: `bulbs = [10, 30, 20, 10]`

All `state[1..100]` start at `0`.

| Step | `x` | Operation | New `state[x]` | Currently ON bulbs |
| --- | --- | --- | --- | --- |
| 1 | `10` | `state[10] ^= 1` | `1` | `{10}` |
| 2 | `30` | `state[30] ^= 1` | `1` | `{10, 30}` |
| 3 | `20` | `state[20] ^= 1` | `1` | `{10, 20, 30}` |
| 4 | `10` | `state[10] ^= 1` | `0` | `{20, 30}` |

Final scan `i = 1..100`: only `state[20] == 1` and `state[30] == 1`.

Final result: **`[20, 30]`**.

## G. Visual Explanation

```mermaid
flowchart LR
    A["state[1..100] = 0"] --> B["For each x in bulbs: state[x] ^= 1"]
    B --> C["Scan i = 1 to 100 in ascending order"]
    C --> D{"state[i] == 1?"}
    D -- Yes --> E["Push i to ans"]
    D -- No --> F["Skip i"]
    E --> G["Return sorted ans"]
```

Using a fixed direct-address array indexed by bulb ID simultaneously tracks odd/even toggle parity and sorts the output for free during the final sweep.

## H. C++ Solution

```cpp
/*
 * Problem: 3842. Toggle Light Bulbs
 * Difficulty: Easy
 * Primary Topic: Arrays
 * Approach: Toggle parity bit per bulb index in fixed-size state array
 * Time Complexity: O(n)
 * Space Complexity: O(1)
 * Link: https://leetcode.com/problems/toggle-light-bulbs/
 */

class Solution {
public:
    vector<int> toggleLightBulbs(vector<int>& bulbs) {
        vector<int> state(101, 0);
        vector<int> ans;

        for (int x : bulbs) {
            state[x] ^= 1;
        }

        for (int i = 1; i <= 100; i++) {
            if (state[i]) {
                ans.push_back(i);
            }
        }

        return ans;
    }
};
```

### Key Code Breakdown

- **`vector<int> state(101, 0);`** Index `0` is unused so bulb numbers `1..100` map directly to `state[1..100]` without `- 1` index arithmetic.
- **`state[x] ^= 1;`** Bitwise XOR with `1` cleanly flips `0 -> 1` and `1 -> 0` in one instruction.
- **Ascending sweep:** Looping `i` from `1` to `100` guarantees `ans` is sorted ascending without calling `std::sort`.

## I. Complexity Analysis

- **Time Complexity:** `O(n)` (more precisely `O(n + K)` where `K = 100` is a constant bound from the constraints).
  - First loop processes all `n` toggle events in `O(n)`.
  - Second loop checks the fixed range `1..100` in `O(K) = O(1)`.
- **Space Complexity:** `O(1)` auxiliary space (excluding the returned vector `ans`).
  - `state` always has constant size `101` regardless of input size.

## J. Key Learnings

- **Main DSA concept:** Fixed-range direct addressing / parity toggling (Counting Sort principle).
- **Key observation:** When keys come from a small known integer range (`1..100`), a direct-indexed array beats a hash map on speed, simplicity, *and* automatic sorted output.
- **Common mistakes:**
  - Sizing `state` to `100` instead of `101`, causing an out-of-bounds write when `x == 100`.
  - Forgetting that toggling even times turns a bulb back OFF (must check parity, not merely whether it was seen).
- **When to reuse this pattern:** Finding elements with odd occurrences in a bounded range, simulating on/off switches, or bucket-sorting small integer keys.
- **Related problems:**
  - [136. Single Number](https://leetcode.com/problems/single-number/) (Easy) — XOR parity cancellation
  - [319. Bulb Switcher](https://leetcode.com/problems/bulb-switcher/) (Medium)
