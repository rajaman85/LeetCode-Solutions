# 167. Two Sum II - Input Array Is Sorted

## A. Problem Overview

- **Problem #:** 167
- **Title:** Two Sum II - Input Array Is Sorted
- **Difficulty:** Medium
- **Topics & Patterns:** Array, Two Pointers, Binary Search
- **LeetCode URL:** https://leetcode.com/problems/two-sum-ii-input-array-is-sorted/
- **C++ Solution:** [0167-two-sum-ii-input-array-is-sorted.cpp](./0167-two-sum-ii-input-array-is-sorted.cpp)

## B. Understand the Problem

- **What is given?** A **1-indexed** integer array `numbers` already sorted in non-decreasing order, and an integer `target`.
- **What do we need to find?** Two distinct positions `index1 < index2` such that `numbers[index1] + numbers[index2] == target`.
- **Conditions:**
  - Exactly one valid solution exists.
  - Cannot use the same element twice.
  - Must use only **constant extra space (`O(1)`)**.
- **Expected output:** A 2-element vector `[index1, index2]` using **1-based indexing**.

**Constraints:**

- `2 <= numbers.length <= 3 * 10^(4)`
- `-1000 <= numbers[i] <= 1000`
- `numbers` is sorted in non-decreasing order.
- `-1000 <= target <= 1000`
- The tests are generated such that there is exactly one solution.

## C. Examples

### Example 1

- **Input:** `numbers = [2,7,11,15], target = 9`
- **Output:** `[1,2]`
- **Explanation:** The sum of `2` and `7` is `9`. Therefore, `index1 = 1`, `index2 = 2`. We return `[1, 2]`.

### Example 2

- **Input:** `numbers = [2,3,4], target = 6`
- **Output:** `[1,3]`
- **Explanation:** The sum of `2` and `4` is `6`. Therefore `index1 = 1`, `index2 = 3`. We return `[1, 3]`.

### Example 3

- **Input:** `numbers = [-1,0], target = -1`
- **Output:** `[1,2]`
- **Explanation:** The sum of `-1` and `0` is `-1`. Therefore `index1 = 1`, `index2 = 2`. We return `[1, 2]`.

## D. Brute Force Approach

Check every pair `(i, j)` with `0 <= i < j < n`:

1. If `numbers[i] + numbers[j] == target`, return `{i + 1, j + 1}`.

- **Time Complexity:** `O(n^2)`.
- **Space Complexity:** `O(1)`.
- **Alternative (Binary Search):** For each index `i`, binary search for `target - numbers[i]` in `[i + 1, n - 1]`. This improves time to `O(n log n)` with `O(1)` space, but still doesn't fully exploit both ends being sorted.
- **Why optimization is needed:** We can find the exact pair in a single `O(n)` pass while keeping `O(1)` space. (Note: a hash map achieves `O(n)` time, but violates the `O(1)` extra space constraint.)

## E. Optimized Approach

**Main Observation (Inward Two Pointers):**

Because `numbers` is sorted in non-decreasing order, place `left = 0` (smallest element) and `right = n - 1` (largest element) and evaluate `sum = numbers[left] + numbers[right]`:

- If `sum == target`: found the unique answer! Return `{left + 1, right + 1}`.
- If `sum < target`: the current sum is **too small**. Even pairing `numbers[left]` with the largest remaining number `numbers[right]` isn't enough, so `numbers[left]` can never be part of the answer with any remaining element. Move `left++` to increase the sum.
- If `sum > target`: the current sum is **too large**. Even pairing `numbers[right]` with the smallest remaining number `numbers[left]` is too big, so `numbers[right]` can never be part of the answer. Move `right--` to decrease the sum.

**Data Structures Used:** Two integer pointers (`left`, `right`).

**Beginner Intuition:** Start with the smallest + largest pair. Too low? Swap up the smallest (`left++`). Too high? Swap down the largest (`right--`). Each step safely eliminates one entire candidate from consideration.

## F. Step-by-Step Dry Run

Trace on **Example 1**: `numbers = [2, 7, 11, 15]`, `target = 9`.

| Step | `left` | `right` | `numbers[left]` | `numbers[right]` | `sum` | Comparison vs `9` | Action |
| :---: | :---: | :---: | :---: | :---: | :---: | :--- | :--- |
| 1 | 0 | 3 | 2 | 15 | 17 | `17 > 9` | `right--` (to 2) |
| 2 | 0 | 2 | 2 | 11 | 13 | `13 > 9` | `right--` (to 1) |
| 3 | 0 | 1 | 2 | 7 | **9** | `9 == 9` | Return `{0 + 1, 1 + 1}` = **`[1, 2]`** |

## G. Visual Explanation

```mermaid
flowchart TD
    A["left = 0, right = numbers.size() - 1"] --> B{"left < right?"}
    B -- "No" --> G["Return {}"]
    B -- "Yes" --> C["sum = numbers[left] + numbers[right]"]
    C --> D{"Compare sum vs target"}
    D -- "sum == target" --> E["Return {left + 1, right + 1}"]
    D -- "sum < target" --> F["left++ (need larger sum)"]
    D -- "sum > target" --> H["right-- (need smaller sum)"]
    F --> B
    H --> B
```

Every comparison rules out either the entire left row or entire right column in the conceptual pair-sum matrix, reaching the target in at most `n - 1` steps.

## H. C++ Solution

```cpp
/*
 * Problem: 167. Two Sum II - Input Array Is Sorted
 * Difficulty: Medium
 * Primary Topic: Two Pointers
 * Approach: Inward two-pointer sweep on sorted array
 * Time Complexity: O(n)
 * Space Complexity: O(1)
 * Link: https://leetcode.com/problems/two-sum-ii-input-array-is-sorted/
 */

class Solution {
public:
    vector<int> twoSum(vector<int>& numbers, int target) {
        int left = 0;
        int right = numbers.size() - 1;

        while (left < right) {
            int sum = numbers[left] + numbers[right];

            if (sum == target) {
                return {left + 1, right + 1};
            }
            else if (sum < target) {
                left++;
            }
            else {
                right--;
            }
        }

        return {};
    }
};
```

**Key Lines Explained:**

- `int left = 0; int right = numbers.size() - 1;` — starts at the minimum and maximum elements.
- `while (left < right)` — guarantees two **distinct** indices are used.
- `return {left + 1, right + 1};` — converts 0-based C++ indices to the required **1-based** indices.
- **Overflow note:** With `-1000 <= numbers[i] <= 1000`, `sum` stays in `[-2000, 2000]`, well within 32-bit `int`.

## I. Complexity Analysis

- **Time Complexity:** `O(n)`
  - Each iteration moves either `left` right or `right` left by `1`, performing `O(1)` work per step. At most `n - 1` steps occur.
- **Space Complexity:** `O(1)`
  - Only three integer variables (`left`, `right`, `sum`) are used beyond the fixed-size 2-element return vector.

## J. Key Learnings

- **Main DSA Concept:** Inward two-pointer sweep leveraging sorted monotonicity.
- **Key Observation:** Sorting turns a hash-map problem into an `O(1)`-space two-pointer problem.
- **Common Mistakes:**
  - Returning 0-based `{left, right}` instead of 1-based `{left + 1, right + 1}`.
  - Using a hash map and violating the constant extra space requirement.
- **When to Reuse This Pattern:** Any sorted pair-sum search (and as the inner engine of `3Sum`, `4Sum`, `Two Sum Less Than K`, etc.).
- **Similar Problems:**
  - [Two Sum](https://leetcode.com/problems/two-sum/) (Easy)
  - [Two Sum IV - Input is a BST](https://leetcode.com/problems/two-sum-iv-input-is-a-bst/) (Easy)
  - [Two Sum Less Than K](https://leetcode.com/problems/two-sum-less-than-k/) (Easy)
