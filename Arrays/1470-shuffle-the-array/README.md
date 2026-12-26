## A. Problem Overview

- **Problem:** 1470. Shuffle the Array
- **Difficulty:** Easy
- **Topics & Patterns:** Array
- **LeetCode URL:** [Shuffle the Array](https://leetcode.com/problems/shuffle-the-array/)
- **Solution File:** [1470-shuffle-the-array.cpp](./1470-shuffle-the-array.cpp)

## B. Understand the Problem

- **What is given?** An integer array `nums` of length `2n` structured as two halves: `[x1, x2, ..., xn, y1, y2, ..., yn]`, plus the integer `n`.
- **What do we need to find?** A new array interleaving the two halves: `[x1, y1, x2, y2, ..., xn, yn]`.
- **Conditions:** `1 <= n <= 500`, `nums.length == 2n`, and every value is between `1` and `1000`.
- **Expected output:** A `vector<int>` of length `2n` with elements alternating between the first and second halves.

## C. Examples

### Example 1

```
Input: nums = [2,5,1,3,4,7], n = 3
Output: [2,3,5,4,1,7]
Explanation: Since x1=2, x2=5, x3=1, y1=3, y2=4, y3=7 then the answer is [2,3,5,4,1,7].
```

### Example 2

```
Input: nums = [1,2,3,4,4,3,2,1], n = 4
Output: [1,4,2,3,3,2,4,1]
```

### Example 3

```
Input: nums = [1,1,2,2], n = 2
Output: [1,2,1,2]
```

### Constraints

- `1 <= n <= 500`
- `nums.length == 2n`
- `1 <= nums[i] <= 10^3`

## D. Brute Force Approach

This problem is already a direct linear rearrangement, so there is no meaningfully slower brute-force algorithm — any valid solution must inspect every element at least once (`Omega(n)`).

## E. Optimized Approach

- **Main observation:** For every offset `i` from `0` to `n - 1`, element `x_{i+1}` sits at `nums[i]` and its partner `y_{i+1}` sits exactly `n` positions later at `nums[n + i]`.
- **Algorithm:** Run a single loop `i = 0 .. n - 1` and push `nums[i]` followed by `nums[n + i]` onto the result vector `ans`.
- **Why it works:** Each pair `(nums[i], nums[n + i])` is read in exact output order, so no sorting, swapping, or extra index bookkeeping is needed.
- **Beginner intuition:** Imagine holding two half-decks of cards side by side and dealing one card from the left deck, then one from the right deck, repeating `n` times.
- **Alternative (O(1) extra space, in-place):** Since `1 <= nums[i] <= 1000` fits inside 10 bits, you can pack each `(x, y)` pair into one 32-bit integer inside `nums[n..2n-1]` using bit shifting, then unpack into `nums[0..2n-1]`. That achieves `O(1)` auxiliary space beyond the input array, though returning a clean new vector is much easier to read and doesn't mutate `nums`.

## F. Step-by-Step Dry Run

Input: `nums = [2, 5, 1, 3, 4, 7]`, `n = 3`

| `i` | `nums[i]` (`x_{i+1}`) | `nums[n + i]` (`y_{i+1}`) | `ans` after iteration |
| --- | --- | --- | --- |
| `0` | `nums[0] = 2` | `nums[3] = 3` | `[2, 3]` |
| `1` | `nums[1] = 5` | `nums[4] = 4` | `[2, 3, 5, 4]` |
| `2` | `nums[2] = 1` | `nums[5] = 7` | `[2, 3, 5, 4, 1, 7]` |

Final result: **`[2, 3, 5, 4, 1, 7]`**.

## G. Visual Explanation

```mermaid
flowchart LR
    X0["nums[0] = 2"] --> A0["ans[0] = 2"]
    Y0["nums[3] = 3"] --> A1["ans[1] = 3"]
    X1["nums[1] = 5"] --> A2["ans[2] = 5"]
    Y1["nums[4] = 4"] --> A3["ans[3] = 4"]
    X2["nums[2] = 1"] --> A4["ans[4] = 1"]
    Y2["nums[5] = 7"] --> A5["ans[5] = 7"]
```

Each iteration `i` pairs the `i`-th element of the first half (`nums[i]`) with the `i`-th element of the second half (`nums[n + i]`).

## H. C++ Solution

```cpp
/*
 * Problem: 1470. Shuffle the Array
 * Difficulty: Easy
 * Primary Topic: Arrays
 * Approach: Single pass interleaving first and second halves
 * Time Complexity: O(n)
 * Space Complexity: O(n)
 * Link: https://leetcode.com/problems/shuffle-the-array/
 */

class Solution {
public:
    vector<int> shuffle(vector<int>& nums, int n) {
        vector<int>ans;
        for(int i=0;i<n;i++){
            ans.push_back(nums[i]);
            ans.push_back(nums[n+i]);
        }
        return ans;
    }
};
```

### Key Code Breakdown

- **`for(int i = 0; i < n; i++)`:** Iterates over the `n` index offsets, stopping before `i` enters the second half.
- **`ans.push_back(nums[i]); ans.push_back(nums[n+i]);`:** Appends the interleaved pair directly in order.
- **Minor optimization note:** Calling `ans.reserve(2 * n);` before the loop avoids repeated vector reallocations as `ans` grows (no change to asymptotic complexity).

## I. Complexity Analysis

- **Time Complexity:** `O(n)`
  - The loop runs exactly `n` times, doing `O(1)` amortized work per iteration (two `push_back` operations).
- **Space Complexity:** `O(n)`
  - The output vector `ans` stores `2n` integers. Aside from the returned vector, only the loop variable `i` (`O(1)`) is used.

## J. Key Learnings

- **Main DSA concept:** Offset-based array indexing (paired traversal of two halves).
- **Key observation:** In a split array `[x0..x_{n-1}, y0..y_{n-1}]`, paired elements are always at a fixed stride `n` apart (`i` and `i + n`).
- **Common mistakes:**
  - Looping up to `nums.size()` (`2n`) instead of `n`, causing out-of-bounds access at `nums[n + i]`.
  - Accidentally swapping the order (`nums[n + i]` before `nums[i]`).
- **When to reuse this pattern:** Interleaving two equal halves, splitting a signal into even/odd channels, or performing bit-packing in-place array rearrangements.
- **Similar problems:**
  - [1929. Concatenation of Array](https://leetcode.com/problems/concatenation-of-array/) (Easy)
  - [1920. Build Array from Permutation](https://leetcode.com/problems/build-array-from-permutation/) (Easy)
