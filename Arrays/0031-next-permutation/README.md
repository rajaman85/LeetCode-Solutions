# 31. Next Permutation

## A. Problem Overview

| Field | Value |
| :--- | :--- |
| **Problem Number** | 31 |
| **Title** | Next Permutation |
| **Difficulty** | Medium |
| **Topics & Patterns** | Array, Two Pointers |
| **LeetCode URL** | https://leetcode.com/problems/next-permutation/ |
| **C++ Solution** | [`0031-next-permutation.cpp`](./0031-next-permutation.cpp) |
| **Interactive Visualization** | [Open interactive visualization](./visualization.html) |

## B. Understand the Problem

- **What is given?** An array of integers `nums` (may contain duplicates).
- **What do we need to find?** Rearrange `nums` into the **next lexicographically greater** permutation (dictionary order).
- **Conditions:**
  - If no larger permutation exists (i.e., `nums` is completely sorted in descending order), rearrange it into the **lowest** possible order (ascending).
  - The modification must happen **in place** using only **`O(1)` extra memory**.
- **Expected output:** None (`void`); `nums` itself is updated.

## C. Examples

**Example 1:**
```text
Input: nums = [1,2,3]
Output: [1,3,2]
```

**Example 2:**
```text
Input: nums = [3,2,1]
Output: [1,2,3]
```

**Example 3:**
```text
Input: nums = [1,1,5]
Output: [1,5,1]
```

*(Also noted in the official statement: `arr = [2, 3, 1]` becomes `[3, 1, 2]`.)*

**Constraints:**
- `1 <= nums.length <= 100`
- `0 <= nums[i] <= 100`

## D. Brute Force Approach

1. Generate all distinct permutations of `nums` (up to `n!`).
2. Sort them in lexicographical order.
3. Find the current arrangement and replace `nums` with the next one (or the first one if it is the last).

- **Time Complexity:** `O(n! * n)` (or worse if sorting duplicates).
- **Space Complexity:** `O(n! * n)`.
- **Why optimization is needed:** Even for `n = 15`, `15!` exceeds `10^12` permutations — completely infeasible for `n <= 100`, and it violates the `O(1)` in-place memory requirement.

## E. Optimized Approach

- **Main observation:** To get the *very next* dictionary word, change the prefix as **far to the right** as possible, make the smallest possible increase at that pivot position, and reset everything after the pivot to the **smallest** (ascending) order.
- **How to find the pivot `i`:** Scan right-to-left for the first index `i` where `nums[i] < nums[i + 1]`. Everything to the right of `i` (`nums[i+1 .. n-1]`) is already **non-increasing** (sorted descending), meaning no rearrangement purely inside that suffix can make the array larger.
- **How to pick the swap partner `j`:** Scan right-to-left from `n - 1` for the first element strictly greater than `nums[i]` (`nums[j] > nums[i]`). Because the suffix is non-increasing, the first such `j` from the right is guaranteed to be the **smallest** element in the suffix that is strictly larger than `nums[i]`.
- **Why reversing the suffix works:** After swapping `nums[i]` and `nums[j]`, the suffix `nums[i+1 .. n-1]` **remains non-increasing**. Reversing it in place instantly sorts it in ascending order in `O(n)` time and `O(1)` space!
- **Wrap-around edge case:** If no pivot exists (`i == -1`), the whole array is already descending, so reversing `nums.begin() + (-1) + 1` (i.e., the entire array) yields the lowest ascending permutation without needing a separate branch.
- **Beginner intuition:** Think of reading a car odometer or dictionary numbers: you increment the rightmost digit that still has a larger digit to its right, then roll all trailing digits down to their smallest arrangement.

## F. Step-by-Step Dry Run

Tracing `nums = [2, 3, 1]` (mentioned in the official statement, `n = 3`):

| Step | Phase | `i` | `j` | Comparison | Array State | Action |
| :---: | :--- | :---: | :---: | :--- | :--- | :--- |
| 1 | Find pivot | 1 | — | `nums[1]=3 >= nums[2]=1` | `[2, 3, 1]` | Decrement `i` to `0` |
| 2 | Find pivot | 0 | — | `nums[0]=2 >= nums[1]=3` (False) | `[2, 3, 1]` | Stop! Pivot is `i = 0` |
| 3 | Find swap `j` | 0 | 2 | `nums[2]=1 <= nums[0]=2` | `[2, 3, 1]` | Decrement `j` to `1` |
| 4 | Find swap `j` | 0 | 1 | `nums[1]=3 <= nums[0]=2` (False) | `[2, 3, 1]` | Stop! Swap partner `j = 1` |
| 5 | Swap | 0 | 1 | Swap `nums[0]` and `nums[1]` | `[3, 2, 1]` | Pivot increased by min amount |
| 6 | Reverse suffix | 0 | — | Reverse `[1..2]` (`[2, 1]`) | `[3, 1, 2]` | Final answer: `[3, 1, 2]` |

On **Example 2** (`nums = [3, 2, 1]`): `i` drops to `1 -> 0 -> -1`, the `if (i >= 0)` swap is skipped, and `reverse(begin + 0, end)` turns `[3, 2, 1]` into `[1, 2, 3]`.

## G. Visual Explanation

```mermaid
flowchart TD
    A["Start: n = nums.size(), i = n - 2"] --> B{"i >= 0 and nums[i] >= nums[i + 1]?"}
    B -- Yes --> C["i = i - 1"]
    C --> B
    B -- No --> D{"i >= 0?"}
    D -- No --> E["Skip swap (array is descending)"]
    D -- Yes --> F["j = n - 1"]
    F --> G{"nums[j] <= nums[i]?"}
    G -- Yes --> H["j = j - 1"]
    H --> G
    G -- No --> I["swap(nums[i], nums[j])"]
    E --> J["reverse(nums[i + 1 .. n - 1])"]
    I --> J
    J --> K["Done: next permutation in place"]
```

[Open interactive visualization](./visualization.html) to step through the pivot scan, successor search, swap, and suffix reversal on official examples.

## H. C++ Solution

```cpp
/*
 * Problem: 31. Next Permutation
 * Difficulty: Medium
 * Primary Topic: Arrays
 * Approach: Find rightmost pivot, swap with next greater element, reverse suffix
 * Time Complexity: O(n)
 * Space Complexity: O(1)
 * Link: https://leetcode.com/problems/next-permutation/
 */

class Solution {
public:
    void nextPermutation(vector<int>& nums) {
        int n = nums.size();
        int i = n - 2;

        while (i >= 0 && nums[i] >= nums[i + 1]) {
            i--;
        }

        if (i >= 0) {
            int j = n - 1;

            while (nums[j] <= nums[i]) {
                j--;
            }

            swap(nums[i], nums[j]);
        }

        reverse(nums.begin() + i + 1, nums.end());
    }
};
```

**Line-by-line walkthrough:**
- `int i = n - 2;` starts at the second-to-last element because `i + 1` must be valid. (If `n == 1`, `i = -1`, the loops are skipped, and reversing an empty/single-element tail is a safe no-op.)
- `while (i >= 0 && nums[i] >= nums[i + 1]) i--;` skips the entire non-increasing suffix. Using `>=` (not `>`) is essential so duplicates don't get chosen as false pivots.
- `if (i >= 0)` finds `j` from the right with `nums[j] > nums[i]` (again using `<=` in the skip loop to handle duplicates strictly) and swaps `nums[i]` with `nums[j]`.
- `reverse(nums.begin() + i + 1, nums.end());` turns the still-descending suffix into ascending order, and naturally reverses the entire array when `i == -1`.

## I. Complexity Analysis

- **Time Complexity:** `O(n)`
  - Finding `i` scans at most `n` elements.
  - Finding `j` scans at most `n` elements.
  - Reversing the suffix visits at most `n` elements.
  - Total work is at most three linear passes (`O(3n) = O(n)`).
- **Space Complexity:** `O(1)`
  - Everything is done in place using only integer indices `n`, `i`, and `j`.

## J. Key Learnings

- **Main DSA concept:** Lexicographical ordering + **Two Pointers** in-place suffix manipulation.
- **Key observation:** Swapping the pivot with the smallest strictly greater element in a non-increasing suffix **preserves** the non-increasing property of the suffix — so reversing is enough instead of sorting.
- **Common mistakes:**
  - Using `>` instead of `>=` (or `<` instead of `<=`) when skipping equal elements, causing infinite loops or redundant swaps on duplicates like `[1, 5, 1]`.
  - Calling `sort` on the suffix (`O(n log n)`) when a simple `reverse` is `O(n)`.
  - Forgetting `n == 1` or completely descending arrays (`i == -1`).
- **When to reuse this pattern:** Anytime a problem asks for the next/previous lexicographical sequence, the next greater integer using the same digits, or enumerating permutations iteratively.
- **Similar problems:**
  - [Permutations](https://leetcode.com/problems/permutations/) (Medium)
  - [Permutations II](https://leetcode.com/problems/permutations-ii/) (Medium)
  - [Permutation Sequence](https://leetcode.com/problems/permutation-sequence/) (Hard)
  - [Palindrome Permutation II](https://leetcode.com/problems/palindrome-permutation-ii/) (Medium)
