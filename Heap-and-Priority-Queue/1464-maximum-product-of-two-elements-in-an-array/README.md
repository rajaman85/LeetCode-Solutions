# 1464. Maximum Product of Two Elements in an Array

## A. Problem Overview

- **Problem Number:** 1464
- **Title:** Maximum Product of Two Elements in an Array
- **Difficulty:** Easy
- **Topics & Patterns:** Array, Sorting, Heap (Priority Queue)
- **LeetCode URL:** [https://leetcode.com/problems/maximum-product-of-two-elements-in-an-array/](https://leetcode.com/problems/maximum-product-of-two-elements-in-an-array/)
- **C++ Solution:** [./1464-maximum-product-of-two-elements-in-an-array.cpp](./1464-maximum-product-of-two-elements-in-an-array.cpp)

## B. Understand the Problem

- **What is given?** An array `nums` of positive integers (`nums[i] >= 1`, length `>= 2`).
- **What do we need to find?** The maximum possible value of `(nums[i] - 1) * (nums[j] - 1)` where `i != j`.
- **Important conditions:**
  - `i` and `j` must be **different indices** (even if `nums[i] == nums[j]`).
  - All values satisfy `1 <= nums[i] <= 10^3`, so `(nums[i] - 1) >= 0` always.
- **Expected output:** A single integer — the maximum product.

## C. Examples

**Example 1:**

- **Input:** `nums = [3,4,5,2]`
- **Output:** `12`
- **Explanation:** If you choose the indices `i=1` and `j=2` (indexed from 0), you will get the maximum value, that is, `(nums[1]-1)*(nums[2]-1) = (4-1)*(5-1) = 3*4 = 12`.

**Example 2:**

- **Input:** `nums = [1,5,4,5]`
- **Output:** `16`
- **Explanation:** Choosing the indices `i=1` and `j=3` (indexed from 0), you will get the maximum value of `(5-1)*(5-1) = 16`.

**Example 3:**

- **Input:** `nums = [3,7]`
- **Output:** `12`
- **Explanation:** The only pair of distinct indices is `(0, 1)`, giving `(3-1)*(7-1) = 2*6 = 12`.

**Constraints:**

- `2 <= nums.length <= 500`
- `1 <= nums[i] <= 10^3`

## D. Brute Force Approach

Use two nested loops checking every pair `(i, j)` with `i < j`, updating `best = max(best, (nums[i] - 1) * (nums[j] - 1))`.

- **Time Complexity:** `O(n^2)`
- **Space Complexity:** `O(1)`
- **Why optimize?** Since every `nums[i] - 1 >= 0`, we don't need to test all pairs — the largest product is always formed by the two largest numbers in the array.

## E. Optimized Approach

The submitted solution uses a **max-heap** constructed directly from `num`, then pops the top two elements.

- **Main observation:** Because `nums[i] >= 1`, subtracting 1 keeps all terms non-negative. Therefore, maximizing `(nums[i] - 1) * (nums[j] - 1)` reduces directly to finding the two largest values in the array (duplicates allowed as long as they come from different indices).
- **Why this runs in `O(n)` time:** Calling `priority_queue<int> pq(num.begin(), num.end());` invokes Floyd's linear-time heapify (`std::make_heap`) in `O(n)`. Extracting just 2 maximums takes only `O(log n)`.
- **Alternative (more space-optimal):** A single linear pass tracking `max1` and `max2` runs in `O(n)` time and **`O(1)` extra space**, compared to `O(n)` extra space for the max-heap. Both are optimal in time; the heap solution is concise and readable when practicing priority queues.

## F. Step-by-Step Dry Run

Trace on Example 2: `num = [1, 5, 4, 5]`.

| Step | Operation | State / Value |
|-----:|-----------|---------------|
| 1 | `priority_queue<int> pq(num.begin(), num.end())` | Max-heap contains `[5, 5, 4, 1]` |
| 2 | `a = pq.top() - 1; pq.pop();` | `a = 5 - 1 = 4`, heap now `[5, 4, 1]` |
| 3 | `b = pq.top() - 1; pq.pop();` | `b = 5 - 1 = 4`, heap now `[4, 1]` |
| 4 | `return a * b;` | `4 * 4 = 16` |

Output: `16`. Matches Example 2!

## G. Visual Explanation

```mermaid
flowchart TD
    A["Input: vector num"] --> B["Build max-heap pq in O(n)"]
    B --> C["Pop largest: a = pq.top() - 1"]
    C --> D["Pop 2nd largest: b = pq.top() - 1"]
    D --> E["Return a * b"]
```

Using a heap handles duplicate maximums cleanly (like the two `5`s in `[1,5,4,5]`), because each element from `num` occupies its own entry in `pq`.

## H. C++ Solution

```cpp
/*
 * Problem: 1464. Maximum Product of Two Elements in an Array
 * Difficulty: Easy
 * Primary Topic: Heap and Priority Queue
 * Approach: Max-heap popping the two largest elements
 * Time Complexity: O(n)
 * Space Complexity: O(n)
 * Link: https://leetcode.com/problems/maximum-product-of-two-elements-in-an-array/
 */

class Solution {
public:
    int maxProduct(vector<int>& num) {
        priority_queue <int> pq(num.begin(),num.end());

        int a=pq.top()-1;pq.pop();
        int b=pq.top()-1;pq.pop();

        return a*b;
    }

};
```

**Code Walkthrough:**

- `priority_queue<int> pq(num.begin(), num.end());` builds a max-heap over all array elements in linear time (`O(n)`).
- Popping twice retrieves the two largest values (guaranteed safe since `nums.length >= 2`), subtracts `1` from each, and returns their product.

## I. Complexity Analysis

- **Time Complexity:** `O(n)`
  - Building a binary heap from an iterator range uses bottom-up heapify, which takes `O(n)` time (not `O(n log n)`!).
  - Two pops take `O(log n)`, which is dominated by `O(n)`.
- **Space Complexity:** `O(n)` to store a copy of `num` inside the heap. (Note: tracking `max1` and `max2` in a single scan achieves `O(n)` time with `O(1)` space.)

## J. Key Learnings

- **Main DSA Concept:** Recognizing when finding the top 2 elements replaces an `O(n^2)` pair search; using `priority_queue`'s `O(n)` range constructor.
- **Key Observation:** Non-negativity (`nums[i] >= 1`) guarantees the maximum product always comes from the two largest values. (If negatives were allowed, the two *smallest* values could also produce the maximum product!)
- **Common Mistakes:**
  - Deduplicating values (e.g. putting them in a `set`), which breaks `[1, 5, 4, 5]` because equal values at *different* indices are allowed.
  - Returning `nums[i] * nums[j]` instead of `(nums[i] - 1) * (nums[j] - 1)`.
- **When to Reuse This Pattern:** Any "pick top `k` elements" problem; prefer `O(1)`-space variable tracking when `k` is tiny (like `k = 2`).
- **Similar Problems:** No direct similar questions listed on LeetCode; conceptually related to *Maximum Product of Three Numbers* (628) and *Kth Largest Element in an Array* (215).
