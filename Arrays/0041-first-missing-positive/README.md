# 41. First Missing Positive

## A. Problem Overview

| Field | Value |
| :--- | :--- |
| **Problem Number** | 41 |
| **Title** | First Missing Positive |
| **Difficulty** | Hard |
| **Topics & Patterns** | Array, Hash Table (In-Place Cyclic Sort) |
| **LeetCode URL** | https://leetcode.com/problems/first-missing-positive/ |
| **C++ Solution** | [`0041-first-missing-positive.cpp`](./0041-first-missing-positive.cpp) |
| **Interactive Visualization** | [Open interactive visualization](./visualization.html) |

## B. Understand the Problem

- **What is given?** An unsorted integer array `nums` of length `n` that may contain negatives, zeros, duplicates, and very large numbers (up to `2^31 - 1`).
- **What do we need to find?** The **smallest positive integer** (`1, 2, 3, ...`) that does **not** appear in `nums`.
- **Conditions:**
  - Must run in **`O(n)` time**.
  - Must use **`O(1)` auxiliary space** (modify `nums` in place if needed).
- **Expected output:** A single positive integer in the range `[1, n + 1]`.

## C. Examples

**Example 1:**
```text
Input: nums = [1,2,0]
Output: 3
Explanation: The numbers in the range [1,2] are all in the array.
```

**Example 2:**
```text
Input: nums = [3,4,-1,1]
Output: 2
Explanation: 1 is in the array but 2 is missing.
```

**Example 3:**
```text
Input: nums = [7,8,9,11,12]
Output: 1
Explanation: The smallest positive integer 1 is missing.
```

**Constraints:**
- `1 <= nums.length <= 10^(5)`
- `-2^(31) <= nums[i] <= 2^(31) - 1`

## D. Brute Force Approach

1. Start checking candidate positive integers `x = 1, 2, 3, ...`.
2. For each `x`, scan the entire array `nums` to see if `x` is present.
3. Return the first `x` that is missing.

*(A slightly better baseline stores all elements in an `unordered_set` or sorts `nums` first, giving `O(n)` space or `O(n log n)` time — both violate the problem's strict `O(n)` time and `O(1)` space constraint.)*

- **Time Complexity:** `O(n^2)` (pure scan) or `O(n log n)` (sort).
- **Space Complexity:** `O(1)` (scan/in-place sort) or `O(n)` (hash set).
- **Why optimization is needed:** We need both `O(n)` time **and** `O(1)` extra space simultaneously.

## E. Optimized Approach

- **Main observation (Pigeonhole Bound):** For an array of length `n`, the answer is **always** in `{1, 2, ..., n + 1}`.
  - Why? Even if the array holds `1, 2, ..., n`, the answer is `n + 1`. If even one slot is occupied by a duplicate, negative, zero, or number `> n`, at least one integer in `[1, n]` must be missing.
- **Core trick (Cyclic Sort / Index as Hash Table):** Use the array itself as its own bucket map! Place every valid number `v` (where `1 <= v <= n`) at its "home" index **`v - 1`**:
  - `1` belongs at index `0`
  - `2` belongs at index `1`
  - ...
  - `n` belongs at index `n - 1`
- **Why the `while` loop is still `O(n)`:** Every swap puts at least **one** value into its final home position `nums[v - 1] = v`, and once a number is in its home position, it is never swapped again. Therefore, across the entire outer `for` loop, at most `n` swaps can happen in total.
- **Why `nums[nums[i] - 1] != nums[i]` is critical:** It prevents infinite loops when duplicates exist (for example, `[1, 1]`), because if the target home slot already holds the same value, we stop swapping and move on.
- **Beginner intuition:** Imagine assigning seat `v` to every guest holding ticket `1..n`. Anyone with an invalid ticket (`<= 0` or `> n`) just sits wherever is left over. Afterward, walk down the row from seat `1` — the first seat missing its rightful ticket holder gives you the answer!

## F. Step-by-Step Dry Run

Tracing **Example 2**: `nums = [3, 4, -1, 1]` (`n = 4`):

### Phase 1: In-Place Cyclic Sort
| Step | `i` | `nums[i]` | Valid `1..4`? | Target `idx = nums[i] - 1` | `nums[idx] != nums[i]`? | Action | Array After |
| :---: | :---: | :---: | :---: | :---: | :---: | :--- | :--- |
| 1 | 0 | 3 | Yes | 2 | `-1 != 3` (Yes) | Swap `(0, 2)` | `[-1, 4, 3, 1]` |
| 2 | 0 | -1 | No | — | — | Exit `while`; `i++` | `[-1, 4, 3, 1]` |
| 3 | 1 | 4 | Yes | 3 | `1 != 4` (Yes) | Swap `(1, 3)` | `[-1, 1, 3, 4]` |
| 4 | 1 | 1 | Yes | 0 | `-1 != 1` (Yes) | Swap `(1, 0)` | `[1, -1, 3, 4]` |
| 5 | 1 | -1 | No | — | — | Exit `while`; `i++` | `[1, -1, 3, 4]` |
| 6 | 2 | 3 | Yes | 2 | `3 != 3` (No) | Exit `while`; `i++` | `[1, -1, 3, 4]` |
| 7 | 3 | 4 | Yes | 3 | `4 != 4` (No) | Exit `while`; `i++` | `[1, -1, 3, 4]` |

### Phase 2: Find First Mismatch
| `i` | Expected `i + 1` | Actual `nums[i]` | Match? | Action |
| :---: | :---: | :---: | :---: | :--- |
| 0 | 1 | 1 | Yes | Continue |
| 1 | 2 | -1 | No | **Return `2`** |

## G. Visual Explanation

```mermaid
flowchart TD
    A["Start: n = nums.size(), i = 0"] --> B{"i < n?"}
    B -- Yes --> C{"1 <= nums[i] <= n and nums[nums[i] - 1] != nums[i]?"}
    C -- Yes --> D["swap(nums[i], nums[nums[i] - 1])"]
    D --> C
    C -- No --> E["i = i + 1"]
    E --> B
    B -- No --> F["Scan i from 0 to n - 1"]
    F --> G{"First nums[i] != i + 1?"}
    G -- Yes --> H["Return i + 1"]
    G -- No --> I["Return n + 1"]
```

[Open interactive visualization](./visualization.html) to watch each valid number jump to its home index `v - 1` and see the final scan detect the missing positive integer.

## H. C++ Solution

```cpp
/*
 * Problem: 41. First Missing Positive
 * Difficulty: Hard
 * Primary Topic: Arrays
 * Approach: In-place cyclic sort placing each value v at index v - 1
 * Time Complexity: O(n)
 * Space Complexity: O(1)
 * Link: https://leetcode.com/problems/first-missing-positive/
 */

class Solution {
public:
    int firstMissingPositive(vector<int>& nums) {
        int n = nums.size();

        for (int i = 0; i < n; i++) {
            while (nums[i] >= 1 && nums[i] <= n &&
                   nums[nums[i] - 1] != nums[i]) {
                swap(nums[i], nums[nums[i] - 1]);
            }
        }

        for (int i = 0; i < n; i++) {
            if (nums[i] != i + 1)
                return i + 1;
        }

        return n + 1;
    }
};
```

**Line-by-line walkthrough:**
- `nums[i] >= 1 && nums[i] <= n` checks range **before** indexing `nums[nums[i] - 1]`, preventing out-of-bounds access and ignoring negatives, zeros, and numbers larger than `n`. (Because `nums[i] - 1` is only computed when `nums[i] >= 1`, `INT_MIN - 1` overflow can never happen.)
- `nums[nums[i] - 1] != nums[i]` ensures we never swap two equal values (avoiding infinite loops on duplicates).
- `swap(nums[i], nums[nums[i] - 1]);` works cleanly in C++ because both reference arguments are bound **before** `std::swap` modifies either value, so the second reference correctly points to the old `nums[i] - 1` slot. (For maximum clarity in interviews, many developers store `int correct = nums[i] - 1;` first.)
- The second loop returns the first `i + 1` not found at index `i`.
- If every position `0..n-1` holds `1..n`, return `n + 1`.

## I. Complexity Analysis

- **Time Complexity:** `O(n)`
  - Even though there is a `while` loop inside a `for` loop, each swap permanently places at least one value into its correct index `v - 1`. At most `n` swaps occur in total, plus at most `n` loop advances and `n` final scan checks (`O(n)` amortized/total).
- **Space Complexity:** `O(1)`
  - The array is rearranged in place using only integer variables `n` and `i`.

## J. Key Learnings

- **Main DSA concept:** **Cyclic Sort** (using array indices as an implicit hash table for values in `[1, n]`).
- **Key observation:** When an answer must fall in `[1, n + 1]`, values outside `[1, n]` are irrelevant and can never fill a valid slot.
- **Common mistakes:**
  - Checking `nums[i] != i + 1` instead of `nums[nums[i] - 1] != nums[i]`, which causes an **infinite loop** on duplicate inputs like `[1, 1]`.
  - Using `if` instead of `while`, leaving the newly swapped-in value unplaced at index `i`.
  - Forgetting to return `n + 1` when the array is `[1, 2, ..., n]`.
- **When to reuse this pattern:** Problems asking for missing numbers, duplicate numbers, or misplaced elements in an array whose values lie in `[0, n]` or `[1, n]` with `O(1)` extra space.
- **Similar problems:**
  - [Missing Number](https://leetcode.com/problems/missing-number/) (Easy)
  - [Find the Duplicate Number](https://leetcode.com/problems/find-the-duplicate-number/) (Medium)
  - [Find All Numbers Disappeared in an Array](https://leetcode.com/problems/find-all-numbers-disappeared-in-an-array/) (Easy)
  - [Couples Holding Hands](https://leetcode.com/problems/couples-holding-hands/) (Hard)
