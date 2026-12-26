# 672. Bulb Switcher II

## A. Problem Overview

| Field | Details |
| --- | --- |
| **Problem #** | 672 |
| **Title** | Bulb Switcher II |
| **Difficulty** | Medium |
| **Topics & Patterns** | Math, Bit Manipulation, Depth-First Search, Breadth-First Search |
| **LeetCode URL** | [Bulb Switcher II](https://leetcode.com/problems/bulb-switcher-ii/) |
| **C++ Solution** | [0672-bulb-switcher-ii.cpp](./0672-bulb-switcher-ii.cpp) |

## B. Understand the Problem

- **What is given?** Two integers `n` (number of bulbs labeled `1` to `n`, all initially **ON**) and `presses` (exact total number of button presses you must make).
- **Four buttons on the wall:**
  1. **Button 1:** Flips all bulbs (`1, 2, 3, ...`).
  2. **Button 2:** Flips even-labeled bulbs (`2, 4, 6, ...`).
  3. **Button 3:** Flips odd-labeled bulbs (`1, 3, 5, ...`).
  4. **Button 4:** Flips bulbs with label `j = 3k + 1` (`1, 4, 7, 10, ...`).
- **What to find?** The number of **distinct** possible bulb configurations after performing **exactly** `presses` button presses (you may press any button any number of times).
- **Conditions & Constraints:**
  - `1 <= n <= 1000`.
  - `0 <= presses <= 1000`.
- **Expected output:** An integer count of distinct reachable bulb states.

## C. Examples

### Example 1
```text
Input: n = 1, presses = 1
Output: 2
Explanation: Status can be:
- [off] by pressing button 1
- [on] by pressing button 2
```

### Example 2
```text
Input: n = 2, presses = 1
Output: 3
Explanation: Status can be:
- [off, off] by pressing button 1
- [on, off] by pressing button 2
- [off, on] by pressing button 3
```

### Example 3
```text
Input: n = 3, presses = 1
Output: 4
Explanation: Status can be:
- [off, off, off] by pressing button 1
- [on, off, on] by pressing button 2
- [off, on, off] by pressing button 3
- [off, on, on] by pressing button 4
```

## D. Brute Force Approach

Simulate every sequence of `presses` choices from `{1, 2, 3, 4}` using BFS/DFS.
- Without pruning, there are `4^presses` sequences (completely impossible for `presses = 1000`).
- Even with state deduplication, simulating every press one by one wastes huge effort because button presses **commute** and **cancel out**.

## E. Optimized Approach

- **Main observation:** Pressing buttons is just **XOR over GF(2)**:
  1. **Order does not matter:** Pressing B1 then B2 gives the exact same result as B2 then B1.
  2. **Pressing twice cancels out:** Pressing any button an even number of times does nothing; pressing it an odd number of times flips its bulbs once.
  3. Therefore, instead of `4^presses` sequences, there are only **`2^4 = 16`** possible effective button combinations (`mask` from `0` to `15`)!
- **When is a `mask` reachable in exactly `presses` moves?**
  - Let `cnt = popcount(mask)` be the number of buttons pressed an odd number of times.
  - To hit `presses` total moves, we spend `cnt` presses on those buttons, and the remaining `presses - cnt` presses must be spent in self-cancelling pairs!
  - So `mask` is reachable **if and only if** `cnt <= presses && (presses - cnt) % 2 == 0`.
- **How the submitted code finishes:** For every valid `mask`, it starts with `string bulbs(n, '1')`, applies the matching button flips for each bulb `i` from `0` to `n - 1`, inserts `bulbs` into an `unordered_set<string>`, and returns `states.size()`.
- **Even more optimal textbook alternative (`O(1)` time & space):** Every button's flip rule depends only on `label mod 2` and `label mod 3`, so the pattern repeats identically every **`lcm(2, 3) = 6`** bulbs! That means checking `min(n, 6)` (or even `min(n, 3)` + a closed-form case table for `presses == 0, 1, 2, >= 3`) solves the problem in **`O(1)` time and `O(1)` space**. The submitted solution simulates all `n` bulbs instead (`O(n)`), which easily passes since `n <= 1000`.
- **Portability note:** `__builtin_popcount` is a GCC/Clang compiler extension (standard C++20 provides `std::popcount` in `<bit>`).

## F. Step-by-Step Dry Run

Tracing **Example 3:** `n = 3, presses = 1`.

A `mask` is valid iff `cnt <= 1` and `(1 - cnt) % 2 == 0` → only `cnt == 1` passes! Out of `0..15`, exactly 4 masks pass:

| `mask` (binary) | `cnt` | Valid? | Buttons applied | Bulb 1 (`i=0`) | Bulb 2 (`i=1`) | Bulb 3 (`i=2`) | Resulting state |
| --- | --- | --- | --- | --- | --- | --- | --- |
| `0001` (`1`) | `1` | Yes | B1 (all) | `0` | `0` | `0` | `"000"` |
| `0010` (`2`) | `1` | Yes | B2 (even labels: 2) | `1` | `0` | `1` | `"101"` |
| `0100` (`4`) | `1` | Yes | B3 (odd labels: 1, 3) | `0` | `1` | `0` | `"010"` |
| `1000` (`8`) | `1` | Yes | B4 (`i % 3 == 0`: 1) | `0` | `1` | `1` | `"011"` |
| All other 12 masks | `0,2,3,4` | No | Skipped | — | — | — | — |

Unique states inserted into `states`: `{"000", "101", "010", "011"}` → returns **`4`**.

## G. Visual Explanation

```mermaid
flowchart TD
    A["Loop mask = 0 .. 15 (4 buttons)"] --> B["cnt = popcount(mask)"]
    B --> C{"cnt <= presses AND (presses - cnt) % 2 == 0 ?"}
    C -- No --> D["Skip mask"]
    C -- Yes --> E["Start bulbs = string(n, '1')"]
    E --> F["Apply active buttons (B1, B2, B3, B4) across i = 0..n-1"]
    F --> G["Insert bulbs into unordered_set states"]
    D --> H["Next mask"]
    G --> H
    H --> I["Return states.size()"]
```

Parity reduces an exponential sequence space (`4^presses`) down to at most `16` subsets of buttons. Deduplicating the resulting bulb strings counts only genuinely distinct configurations (for instance, `B1` and `B2+B3` produce the exact same state!).

## H. C++ Solution

```cpp
/*
 * Problem: 672. Bulb Switcher II
 * Difficulty: Medium
 * Primary Topic: Bit Manipulation
 * Approach: Enumerate all 16 switch-press bitmasks matching parity
 * Time Complexity: O(n)
 * Space Complexity: O(n)
 * Link: https://leetcode.com/problems/bulb-switcher-ii/
 */

class Solution {
public:
    int flipLights(int n, int presses) {
        unordered_set<string> states;

        for (int mask = 0; mask < 16; mask++) {
            int cnt = __builtin_popcount(mask);

            if (cnt > presses || (presses - cnt) % 2 != 0)
                continue;

            string bulbs(n, '1');

            for (int i = 0; i < n; i++) {
                if (mask & 1)
                    bulbs[i] = bulbs[i] == '1' ? '0' : '1';

                if ((mask & 2) && (i + 1) % 2 == 0)
                    bulbs[i] = bulbs[i] == '1' ? '0' : '1';

                if ((mask & 4) && (i + 1) % 2 == 1)
                    bulbs[i] = bulbs[i] == '1' ? '0' : '1';

                if ((mask & 8) && i % 3 == 0)
                    bulbs[i] = bulbs[i] == '1' ? '0' : '1';
            }

            states.insert(bulbs);
        }

        return states.size();
    }
};
```

### Code Walkthrough
- `for (int mask = 0; mask < 16; mask++)` enumerates every subset of the 4 buttons.
- `if (cnt > presses || (presses - cnt) % 2 != 0) continue;` filters out masks unreachable in exactly `presses` moves.
- Inside the `i` loop, note the 0-based vs 1-based label checks:
  - Button 1 (`mask & 1`): flips every bulb.
  - Button 2 (`mask & 2`): flips even labels → `(i + 1) % 2 == 0`.
  - Button 3 (`mask & 4`): flips odd labels → `(i + 1) % 2 == 1`.
  - Button 4 (`mask & 8`): flips `j = 3k + 1` → `(i + 1) = 3k + 1` → `i % 3 == 0`.
- `states.insert(bulbs)` automatically deduplicates equivalent button combos (like `B1` vs `B2 + B3`).

## I. Complexity Analysis

- **Time Complexity:** `O(n)`. The outer loop runs a constant `16` times, and each valid mask builds and hashes an `n`-character string (`O(16 * n) = O(n)`). *(Note: using `min(n, 6)` or the closed-form case table reduces this to `O(1)`.)*
- **Space Complexity:** `O(n)`. At most `8` distinct bulb configurations ever exist (even across all 16 masks), each stored as an `n`-character string in `states`. *(With `min(n, 6)`, this drops to `O(1)`.)*

## J. Key Learnings

- **Main DSA concept:** Commutative toggle operations over GF(2) + bitmask enumeration with parity filtering.
- **Key observation:** When operations commute and cancel in pairs, only the **parity** (odd/even count) of each operation matters—collapsing `4^presses` into `2^4 = 16` subsets!
- **Common mistakes:**
  - Forgetting that leftover presses must be **even** (`(presses - cnt) % 2 == 0`).
  - Mixing up 0-indexed `i` with 1-indexed bulb label `i + 1` (especially for Button 4: `j = 3k + 1` corresponds to `i % 3 == 0`, not `(i + 1) % 3 == 0`).
  - Missing that `B1 = B2 ⊕ B3`, so counting masks without deduplicating states gives the wrong answer.
- **When to reuse this pattern:** Lights-out / toggle puzzles with a small number of buttons, regardless of how huge `presses` is.
- **Similar problems:**
  - [Bulb Switcher](https://leetcode.com/problems/bulb-switcher/) (Medium)
  - [Number of Times Binary String Is Prefix-Aligned](https://leetcode.com/problems/number-of-times-binary-string-is-prefix-aligned/) (Medium)
