# 3876. Construct Uniform Parity Array II

## A. Problem Overview

- **Problem:** 3876. Construct Uniform Parity Array II
- **Difficulty:** Medium
- **Topics / Patterns:** Array, Math
- **Language:** C++
- **LeetCode Link:** [https://leetcode.com/problems/construct-uniform-parity-array-ii/](https://leetcode.com/problems/construct-uniform-parity-array-ii/)
- **Solution File:** [3876-construct-uniform-parity-array-ii.cpp](./3876-construct-uniform-parity-array-ii.cpp)

## B. Understand the Problem

Same as **3875**, except any subtraction `nums1[i] - nums1[j]` must stay **`>= 1`**. Return `true` if you can make `nums2` either all even or all odd.

## C. Examples

- **Example 1:** `nums1 = [1,4,7]` → **`true`** (`[1, 4-1, 7] = [1, 3, 7]`, all odd).
- **Example 2:** `nums1 = [2,3]` → **`false`** (smallest element `2` is even and can't subtract `3` while staying `>= 1`).
- **Example 3:** `nums1 = [4,6]` → **`true`** (already all even).

## D. Brute Force Approach

Check target parity `allEven` and `allOdd` separately by scanning for a smaller element of opposite parity.

- **Time Complexity:** `O(n^2)`.
- **Space Complexity:** `O(1)`.

## E. Optimized Approach

Focus on the **smallest element `mn`** (it can never subtract any other element while staying `>= 1`, because all elements are distinct and `>= mn`):
- **All even:** possible **only** if `!hasOdd` (because if an odd element `x` exists, `x` can subtract another odd element to become even, *except* the smallest odd element has no smaller odd element to subtract!).
- **All odd:** possible **only** if `mn` is odd (`mn % 2 == 1`), so every even element (necessarily `> mn`) can subtract `mn` to become odd while staying `>= 1`!

Therefore return `mn % 2 == 1 || !hasOdd`.

## F. Step-by-Step Dry Run

- `[1, 4, 7]`: `mn = 1` (odd) → **`true`**.
- `[2, 3]`: `mn = 2` (even), `hasOdd = true` → **`false`**.
- `[4, 6]`: `mn = 4` (even), `hasOdd = false` → **`true`**.

## G. Visual Explanation

```mermaid
flowchart TD
    A["Scan nums1: find mn and hasOdd"] --> B{"mn % 2 == 1 or !hasOdd?"}
    B -- Yes --> C["Return true"]
    B -- No --> D["Return false"]
```

## H. C++ Solution

```cpp
class Solution {
public:
    bool uniformArray(vector<int>& nums1) {
        int mn = INT_MAX;
        bool hasOdd = false;

        for (int x : nums1) {
            mn = min(mn, x);
            if (x % 2)
                hasOdd = true;
        }

        return mn % 2 == 1 || !hasOdd;
    }
};
```

## I. Complexity Analysis

- **Time Complexity:** `O(n)`.
- **Space Complexity:** `O(1)`.

## J. Key Learnings

- **Main Concept:** Extreme-value analysis (`mn`) simplifies "subtract a smaller element" parity problems immediately.
- **Common Mistake:** Forgetting `!hasOdd` (returning `mn % 2 == 1` alone fails all-even arrays like `[4, 6]`).
