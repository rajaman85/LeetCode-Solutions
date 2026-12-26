# 75. Sort Colors

## A. Problem Overview

- **Problem #:** 75
- **Title:** Sort Colors
- **Difficulty:** Medium
- **Topics & Patterns:** Array, Two Pointers, Sorting, Dutch National Flag
- **LeetCode URL:** https://leetcode.com/problems/sort-colors/
- **C++ Solution:** [0075-sort-colors.cpp](./0075-sort-colors.cpp)
- **Interactive Visualization:** [visualization.html](./visualization.html)

## B. Understand the Problem

- **What is given?** An integer array `nums` of length `n` containing only `0` (red), `1` (white), and `2` (blue).
- **What do we need to find?** Rearrange `nums` **in-place** so all `0`s come first, followed by all `1`s, followed by all `2`s.
- **Conditions:**
  - Do **not** use the built-in `sort` function.
  - Follow-up goal: solve it in **one pass** using **`O(1)` extra space**.
- **Expected output:** Modify `nums` in-place (function returns `void`).

**Constraints:**

- `n == nums.length`
- `1 <= n <= 300`
- `nums[i]` is either `0`, `1`, or `2`.

## C. Examples

### Example 1

- **Input:** `nums = [2,0,2,1,1,0]`
- **Output:** `[0,0,1,1,2,2]`
- **Explanation:** The array has two `0`s, two `1`s, and two `2`s. Sorting them in-place places all `0`s first, then all `1`s, then all `2`s.

### Example 2

- **Input:** `nums = [2,0,1]`
- **Output:** `[0,1,2]`
- **Explanation:** The array has one each of `0`, `1`, and `2`, arranged in-place in the order `0, 1, 2`.

## D. Brute Force Approach

**Counting Sort (Two-Pass):**

1. First pass: count occurrences of `0`, `1`, and `2` in three variables `c0`, `c1`, `c2`.
2. Second pass: overwrite `nums` with `c0` zeros, then `c1` ones, then `c2` twos.

- **Time Complexity:** `O(n)` (two passes).
- **Space Complexity:** `O(1)`.
- **Why optimization is needed:** Although already asymptotically `O(n)` time and `O(1)` space, counting sort requires **two passes**. The follow-up asks for a **one-pass** in-place algorithm.

## E. Optimized Approach

**Main Observation (Dutch National Flag Algorithm):**

Divide the array into **four regions** maintained by three pointers (`low`, `mid`, `high`):

- `[0 .. low - 1]`: confirmed `0`s (red)
- `[low .. mid - 1]`: confirmed `1`s (white)
- `[mid .. high]`: **unexamined** elements
- `[high + 1 .. n - 1]`: confirmed `2`s (blue)

Start with `low = 0`, `mid = 0`, `high = n - 1`. While `mid <= high`, inspect `nums[mid]`:

1. **`nums[mid] == 0`:** Swap `nums[low]` and `nums[mid]`, then increment **both** `low` and `mid`.
   - *Why advance `mid`?* Anything at `low` (when `low < mid`) was already examined and is guaranteed to be `1`! (When `low == mid`, it's just the `0` itself.)
2. **`nums[mid] == 1`:** It belongs in the middle region, so simply increment `mid`.
3. **`nums[mid] == 2`:** Swap `nums[mid]` and `nums[high]`, then decrement `high` **only**.
   - *Why NOT advance `mid`?* The element swapped in from `high` came from the unexamined region — it could be `0`, `1`, or `2`, so it must be checked on the next iteration!

**Data Structures Used:** Three integer pointers (`low`, `mid`, `high`).

**Beginner Intuition:** Think of sorting balls into three bins: `0`s get tossed to the left boundary (`low`), `1`s stay put in the middle as your hand (`mid`) walks right, and `2`s get tossed to the right boundary (`high`) — and whatever unknown ball bounces back from the right must be looked at before moving on.

## F. Step-by-Step Dry Run

Trace on **Example 1**: `nums = [2, 0, 2, 1, 1, 0]` (`n = 6`).

| Step | `low` | `mid` | `high` | `nums[mid]` | Action | Array State |
| :---: | :---: | :---: | :---: | :---: | :--- | :--- |
| 1 | 0 | 0 | 5 | 2 | `swap(nums[0], nums[5])`, `high--` | `[0, 0, 2, 1, 1, 2]` |
| 2 | 0 | 0 | 4 | 0 | `swap(nums[0], nums[0])`, `low++`, `mid++` | `[0, 0, 2, 1, 1, 2]` |
| 3 | 1 | 1 | 4 | 0 | `swap(nums[1], nums[1])`, `low++`, `mid++` | `[0, 0, 2, 1, 1, 2]` |
| 4 | 2 | 2 | 4 | 2 | `swap(nums[2], nums[4])`, `high--` | `[0, 0, 1, 1, 2, 2]` |
| 5 | 2 | 2 | 3 | 1 | `mid++` | `[0, 0, 1, 1, 2, 2]` |
| 6 | 2 | 3 | 3 | 1 | `mid++` | `[0, 0, 1, 1, 2, 2]` |
| Stop | 2 | 4 | 3 | — | `mid <= high` is false | **`[0, 0, 1, 1, 2, 2]`** |

Notice how in Step 1, swapping `2` with `high` brought a `0` to index `0`. Because we did **not** increment `mid`, Step 2 correctly processed that `0`!

## G. Visual Explanation

```mermaid
flowchart TD
    A["low = 0, mid = 0, high = n - 1"] --> B{"mid <= high?"}
    B -- "No" --> G["Done (array sorted)"]
    B -- "Yes" --> C{"nums[mid] value?"}
    C -- "0" --> D["swap(nums[low], nums[mid]), low++, mid++"]
    C -- "1" --> E["mid++"]
    C -- "2" --> F["swap(nums[mid], nums[high]), high--"]
    D --> B
    E --> B
    F --> B
```

Every iteration shrinks the unexamined region `[mid .. high]` by exactly `1` element (either `mid` increases by `1` or `high` decreases by `1`), preserving the three-color invariants until no unexamined elements remain.

[Open interactive visualization](./visualization.html)

## H. C++ Solution

```cpp
/*
 * Problem: 75. Sort Colors
 * Difficulty: Medium
 * Primary Topic: Two Pointers
 * Approach: Dutch National Flag three-way partitioning in one pass
 * Time Complexity: O(n)
 * Space Complexity: O(1)
 * Link: https://leetcode.com/problems/sort-colors/
 */

class Solution {
public:
    void sortColors(vector<int>& nums) {
        int low = 0, mid = 0;
        int high = nums.size() - 1;

        while (mid <= high) {
            if (nums[mid] == 0) {
                swap(nums[low], nums[mid]);
                low++;
                mid++;
            }
            else if (nums[mid] == 1) {
                mid++;
            }
            else {
                swap(nums[mid], nums[high]);
                high--;
            }
        }
    }
};
```

**Key Lines Explained:**

- `int low = 0, mid = 0; int high = nums.size() - 1;` — initially the entire array `[0 .. n - 1]` is unexamined.
- `while (mid <= high)` — stops only when the unexamined region is empty; using `<` instead of `<=` would leave one element at `mid == high` unchecked!
- `if (nums[mid] == 0)` — swaps into the `0`s boundary and advances both `low` and `mid`.
- `else if (nums[mid] == 1)` — already in the right zone, advance `mid`.
- `else` (must be `2`) — swaps into the `2`s boundary and decrements `high` while keeping `mid` stationary so the newly swapped element gets inspected.

## I. Complexity Analysis

- **Time Complexity:** `O(n)`
  - The distance `high - mid + 1` starts at `n` and decreases by `1` on every single loop iteration, performing `O(1)` work per step. Exactly `n` iterations run in a single pass.
- **Space Complexity:** `O(1)`
  - Only three integer variables (`low`, `mid`, `high`) are used; all swaps are in-place.

## J. Key Learnings

- **Main DSA Concept:** Dutch National Flag (three-way partitioning).
- **Key Observation:** Maintaining clear loop invariants for `[0..low-1]`, `[low..mid-1]`, `[mid..high]`, and `[high+1..n-1]` makes pointer updates provably correct.
- **Common Mistakes:**
  - Incrementing `mid` after swapping with `high` (skips inspecting the incoming element, leaving misplaced `0`s or `2`s).
  - Using `while (mid < high)` instead of `while (mid <= high)` (can leave the final element unsorted).
- **When to Reuse This Pattern:** Whenever partitioning elements into **three** categories in-place (`< pivot`, `== pivot`, `> pivot`), such as in 3-way quicksort with many duplicate keys.
- **Similar Problems:**
  - [Sort List](https://leetcode.com/problems/sort-list/) (Medium)
  - [Wiggle Sort](https://leetcode.com/problems/wiggle-sort/) (Medium)
  - [Wiggle Sort II](https://leetcode.com/problems/wiggle-sort-ii/) (Medium)
