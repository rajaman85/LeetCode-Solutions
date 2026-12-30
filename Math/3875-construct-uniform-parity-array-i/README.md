# 3875. Construct Uniform Parity Array I

## A. Problem Overview

- **Problem:** 3875. Construct Uniform Parity Array I
- **Difficulty:** Easy
- **Topics / Patterns:** Array, Math
- **Language:** C++
- **LeetCode Link:** [https://leetcode.com/problems/construct-uniform-parity-array-i/](https://leetcode.com/problems/construct-uniform-parity-array-i/)
- **Solution File:** [3875-construct-uniform-parity-array-i.cpp](./3875-construct-uniform-parity-array-i.cpp)

## B. Understand the Problem

Given an array `nums1` of distinct integers, construct `nums2` where every element is either `nums1[i]` or `nums1[i] - nums1[j]` (`j != i`, negative values allowed!). Return `true` if `nums2` can be made either all odd or all even.

## C. Examples

- **Example 1:** `nums1 = [2,3]` → **`true`** (`[2-3, 3] = [-1, 3]`, all odd).
- **Example 2:** `nums1 = [4,6]` → **`true`** (already all even).

## D. Brute Force Approach

Not needed — a mathematical invariant solves it in `O(1)`.

## E. Optimized Approach

- If there is **no odd** element: every element is already even → return `true`.
- If there is **at least one odd** element `nums1[j]`: every even element `nums1[i]` can become odd via `nums1[i] - nums1[j]` (since `even - odd = odd` and negatives are allowed in version I!) → return `true`.

Therefore the answer is **always `true`**!

## F. Step-by-Step Dry Run

Any input → **`true`**. (Contrast with version II **3876**, where `nums1[i] - nums1[j] >= 1` is required!)

## G. Visual Explanation

```mermaid
flowchart LR
    A["Check nums1"] --> B["No odd element? Already all even -> true"]
    A --> C["Has any odd x? Subtract x from every even -> all odd -> true"]
```

## H. C++ Solution

```cpp
class Solution {
public:
    bool uniformArray(vector<int>& nums1) {
        return true;
    }
};
```

## I. Complexity Analysis

- **Time Complexity:** `O(1)`.
- **Space Complexity:** `O(1)`.

## J. Key Learnings

- **Main Concept:** Always check whether subtraction results must stay positive before writing code — here negatives are allowed, guaranteeing a uniform parity array always exists!
