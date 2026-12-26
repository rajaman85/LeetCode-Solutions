## A. Problem Overview

- **Problem:** 1929. Concatenation of Array
- **Difficulty:** Easy
- **Topics & Patterns:** Array, Simulation
- **LeetCode URL:** [Concatenation of Array](https://leetcode.com/problems/concatenation-of-array/)
- **Solution File:** [1929-concatenation-of-array.cpp](./1929-concatenation-of-array.cpp)

## B. Understand the Problem

- **What is given?** An integer array `nums` of length `n`.
- **What do we need to find?** An array `ans` of length `2n` formed by placing two copies of `nums` back-to-back.
- **Conditions:** For every `0 <= i < n`, `ans[i] == nums[i]` and `ans[i + n] == nums[i]`.
- **Expected output:** The concatenated `vector<int>` of length `2n`.

## C. Examples

### Example 1

```
Input: nums = [1,2,1]
Output: [1,2,1,1,2,1]
Explanation: The array ans is formed as follows:
- ans = [nums[0],nums[1],nums[2],nums[0],nums[1],nums[2]]
- ans = [1,2,1,1,2,1]
```

### Example 2

```
Input: nums = [1,3,2,1]
Output: [1,3,2,1,1,3,2,1]
Explanation: The array ans is formed as follows:
- ans = [nums[0],nums[1],nums[2],nums[3],nums[0],nums[1],nums[2],nums[3]]
- ans = [1,3,2,1,1,3,2,1]
```

### Constraints

- `n == nums.length`
- `1 <= n <= 1000`
- `1 <= nums[i] <= 1000`

## D. Brute Force Approach

Concatenating two copies of an array requires writing all `2n` elements at least once, so any solution is already bounded below by `Omega(n)` time and `O(n)` output space. There is no slower brute-force variant worth considering.

## E. Optimized Approach

- **Main observation:** The first half of `ans` is already an exact copy of `nums`, and the second half is simply `nums` appended again in the same order.
- **Algorithm:**
  1. Initialize `vector<int> ans = nums;` (copies indices `0 .. n - 1`).
  2. Range-loop through `nums` and `push_back` each element (fills indices `n .. 2n - 1`).
- **Why it works:** Preserves element order exactly and leaves the original `nums` unmodified.
- **Minor implementation detail:** Calling `ans.reserve(2 * nums.size())` (or pre-sizing `vector<int> ans(2 * n)` and filling `ans[i] = ans[i + n] = nums[i]` in one loop) avoids extra vector reallocation when the second copy is pushed.

## F. Step-by-Step Dry Run

Input: `nums = [1, 2, 1]`

| Step | Action | `ans` state |
| --- | --- | --- |
| Init | `vector<int> ans = nums;` | `[1, 2, 1]` |
| Loop 1 | `num = 1`, `push_back(1)` | `[1, 2, 1, 1]` |
| Loop 2 | `num = 2`, `push_back(2)` | `[1, 2, 1, 1, 2]` |
| Loop 3 | `num = 1`, `push_back(1)` | `[1, 2, 1, 1, 2, 1]` |

Final result: **`[1, 2, 1, 1, 2, 1]`**.

## G. Visual Explanation

```mermaid
flowchart LR
    N["nums = [1, 2, 1]"] --> C1["Copy first half: [1, 2, 1]"]
    C1 --> C2["Append each num in nums"]
    C2 --> OUT["ans = [1, 2, 1, 1, 2, 1]"]
```

Initializing `ans` from `nums` builds the first half immediately, and iterating over `nums` appends the second identical half.

## H. C++ Solution

```cpp
/*
 * Problem: 1929. Concatenation of Array
 * Difficulty: Easy
 * Primary Topic: Arrays
 * Approach: Copy vector and append all elements once
 * Time Complexity: O(n)
 * Space Complexity: O(n)
 * Link: https://leetcode.com/problems/concatenation-of-array/
 */

class Solution {
public:
    vector<int> getConcatenation(vector<int>& nums) {
        vector<int> ans= nums;
        for(int num :nums){
            ans.push_back(num);
        }
        return ans;
    }
};
```

### Key Code Breakdown

- **`vector<int> ans = nums;`** Uses `std::vector`'s copy constructor to copy all `n` elements into `ans` cleanly.
- **`for(int num : nums) ans.push_back(num);`** Appends a second copy of every element in order. Iterating over `nums` (not `ans`) is crucial — iterating over `ans` while pushing to it would invalidate iterators and cause undefined behavior!

## I. Complexity Analysis

- **Time Complexity:** `O(n)`
  - Copying `nums` takes `O(n)`.
  - Appending `n` elements takes `O(n)` amortized time (even if `ans` reallocates once to double its capacity from `n` to `2n`, that copy is `O(n)`).
- **Space Complexity:** `O(n)`
  - `ans` stores `2n` elements. No other significant extra memory is used.

## J. Key Learnings

- **Main DSA concept:** Basic dynamic array (`std::vector`) copying and appending.
- **Key observation:** Never append to the same vector you are currently iterating over with a range-based `for` loop — always iterate over the unmodified source `nums`.
- **Common mistakes:**
  - Writing `for (int num : ans) ans.push_back(num);` (iterator invalidation / infinite loop / crash).
  - Mutating `nums` in place when doing a two-pass copy (same bug if looping until `nums.size()` dynamically).
- **When to reuse this pattern:** Duplicating a cyclic array (e.g., circular subarray or "next greater element in circular array" tricks) or building doubled buffers.
- **Similar problems:**
  - [1470. Shuffle the Array](https://leetcode.com/problems/shuffle-the-array/) (Easy)
  - [1920. Build Array from Permutation](https://leetcode.com/problems/build-array-from-permutation/) (Easy)
