# 315. Count of Smaller Numbers After Self

## A. Problem Overview

| Field | Value |
| :--- | :--- |
| **Problem Number** | 315 |
| **Title** | Count of Smaller Numbers After Self |
| **Difficulty** | Hard |
| **Topics & Patterns** | Array, Binary Search, Divide and Conquer, Binary Indexed Tree, Segment Tree, Merge Sort, Ordered Set, Treap |
| **LeetCode URL** | https://leetcode.com/problems/count-of-smaller-numbers-after-self/ |
| **C++ Solution** | [`0315-count-of-smaller-numbers-after-self.cpp`](./0315-count-of-smaller-numbers-after-self.cpp) |
| **Interactive Visualization** | [Open interactive visualization](./visualization.html) |

## B. Understand the Problem

- **What is given?** An integer array `nums` of length `n`.
- **What do we need to find?** An array `counts` of length `n`, where `counts[i]` equals the number of elements **strictly smaller** than `nums[i]` that appear **to the right** of index `i` (i.e., `j > i` and `nums[j] < nums[i]`).
- **Conditions:**
  - Equal elements (`nums[j] == nums[i]`) do **not** count — it must be strictly smaller.
  - Because `n` can be up to `10^5`, an `O(n^2)` solution will time out.
- **Expected output:** A vector of `n` integers (`counts`).

## C. Examples

**Example 1:**
```text
Input: nums = [5,2,6,1]
Output: [2,1,1,0]
Explanation:
To the right of 5 there are 2 smaller elements (2 and 1).
To the right of 2 there is only 1 smaller element (1).
To the right of 6 there is 1 smaller element (1).
To the right of 1 there is 0 smaller element.
```

**Example 2:**
```text
Input: nums = [-1]
Output: [0]
```

**Example 3:**
```text
Input: nums = [-1,-1]
Output: [0,0]
```

**Constraints:**
- `1 <= nums.length <= 10^(5)`
- `-10^(4) <= nums[i] <= 10^(4)`

## D. Brute Force Approach

For every index `i`, scan every index `j > i` and increment `counts[i]` whenever `nums[j] < nums[i]`.

- **Time Complexity:** `O(n^2)` — roughly `5 * 10^9` checks for `n = 10^5`.
- **Space Complexity:** `O(1)` extra (excluding the output array).
- **Why optimization is needed:** `n = 10^5` requires an `O(n log n)` algorithm such as Merge Sort inversion counting or a Fenwick Tree (Binary Indexed Tree).

## E. Optimized Approach

This solution uses **Divide and Conquer (Merge Sort counting inversions on an index array)**!

- **Main observation:** Notice we are counting **right inversions** — pairs `(leftIdx, rightIdx)` with `leftIdx < rightIdx` and `nums[leftIdx] > nums[rightIdx]`.
- **Key trick (Sort indices, not values!):** Moving values around inside `nums` would make us lose track of each element's original index in `ans`. Instead, we keep `nums` untouched and sort an index array `idx = [0, 1, ..., n - 1]` by comparing `nums[idx[...]]`.
- **Why counting during merge works:** When merging a sorted left half `[l .. mid]` and a sorted right half `[mid + 1 .. r]`:
  - **Every** element originally in the right half starts strictly **to the right** of **every** element in the left half.
  - Keep a counter `count = 0` of how many elements from the **right** half have already been placed into `temp` (meaning they are strictly smaller than the current left element).
  - If `nums[idx[j]] < nums[idx[i]]`: right element jumps ahead! Push `idx[j++]` and do `count++`.
  - Otherwise (`nums[idx[i]] <= nums[idx[j]]`): **all `count` right-half elements placed so far are strictly smaller than `nums[idx[i]]`!** Add `count` to `ans[idx[i]]` and push `idx[i++]`.
  - After the right half finishes, every remaining left element `idx[i]` also receives `ans[idx[i]] += count`!
- **Why strictly `<` (not `<=`) matters:** Using `nums[idx[j]] < nums[idx[i]]` ensures equal elements from the right half do **not** increment `count`, keeping duplicates like `[-1, -1]` returning `[0, 0]`.
- **Beginner intuition:** Whenever we merge two sorted halves, every time an element from the *left* finally wins its turn to move into the merged result, we just ask: "How many smaller guys from the *right* already snuck past me?" That number gets added directly to its answer!
- *(Alternative approaches: Binary Indexed Tree / Fenwick Tree with coordinate compression or value offset `+10001`, or Segment Tree — also `O(n log n)` time and `O(n)` space.)*

## F. Step-by-Step Dry Run

Tracing **Example 1**: `nums = [5, 2, 6, 1]` (`idx = [0, 1, 2, 3]`, `ans = [0, 0, 0, 0]`):

| Call | Left Half (idx / val) | Right Half (idx / val) | Merge Steps (`count` = right taken) | `ans` After | `idx[l..r]` After |
| :--- | :--- | :--- | :--- | :--- | :--- |
| `solve(0, 1)` | `[0]` (`5`) | `[1]` (`2`) | `2 < 5`: take `idx=1` (`count=1`); leftover `idx=0`: `ans[0] += 1` | `[1, 0, 0, 0]` | `[1, 0]` (`2, 5`) |
| `solve(2, 3)` | `[2]` (`6`) | `[3]` (`1`) | `1 < 6`: take `idx=3` (`count=1`); leftover `idx=2`: `ans[2] += 1` | `[1, 0, 1, 0]` | `[3, 2]` (`1, 6`) |
| `solve(0, 3)` | `[1, 0]` (`2, 5`) | `[3, 2]` (`1, 6`) | `1 < 2`: take `idx=3` (`count=1`) <br> `6 < 2` false: `ans[1] += 1`, take `idx=1` <br> `6 < 5` false: `ans[0] += 1`, take `idx=0` <br> leftover right: take `idx=2` | **`[2, 1, 1, 0]`** | `[3, 1, 0, 2]` (`1, 2, 5, 6`) |

Final returned vector: **`[2, 1, 1, 0]`**.

## G. Visual Explanation

```mermaid
flowchart TD
    A["solve(0, 3): [5, 2, 6, 1]"] --> B["solve(0, 1): [5, 2]"]
    A --> C["solve(2, 3): [6, 1]"]
    B --> D["merge(0, 1): 2 jumps 5 -> ans[0] += 1"]
    C --> E["merge(2, 3): 1 jumps 6 -> ans[2] += 1"]
    D --> F["sorted left: [idx 1 (2), idx 0 (5)]"]
    E --> G["sorted right: [idx 3 (1), idx 2 (6)]"]
    F --> H["merge(0, 3): 1 jumps 2 and 5 -> ans[1] += 1, ans[0] += 1"]
    G --> H
    H --> I["Result ans = [2, 1, 1, 0]"]
```

Each pair of indices `(leftIdx, rightIdx)` crosses from different halves during **exactly one** merge step, so every valid inversion is counted once and never double-counted.

[Open interactive visualization](./visualization.html) to explore the recursion tree, index sorting, and live `count` accumulation across official examples.

## H. C++ Solution

```cpp
/*
 * Problem: 315. Count of Smaller Numbers After Self
 * Difficulty: Hard
 * Primary Topic: Arrays
 * Approach: Divide-and-conquer merge sort counting inversions on indices
 * Time Complexity: O(n log n)
 * Space Complexity: O(n)
 * Link: https://leetcode.com/problems/count-of-smaller-numbers-after-self/
 */

class Solution {
public:
    vector<int> countSmaller(vector<int>& nums) {
        int n = nums.size();
        vector<int> ans(n, 0), idx(n);

        for (int i = 0; i < n; i++)
            idx[i] = i;

        function<void(int, int)> solve = [&](int l, int r) {
            if (l >= r) return;

            int mid = l + (r - l) / 2;

            solve(l, mid);
            solve(mid + 1, r);

            vector<int> temp;
            int i = l, j = mid + 1, count = 0;

            while (i <= mid && j <= r) {
                if (nums[idx[j]] < nums[idx[i]]) {
                    temp.push_back(idx[j++]);
                    count++;
                } else {
                    ans[idx[i]] += count;
                    temp.push_back(idx[i++]);
                }
            }

            while (i <= mid) {
                ans[idx[i]] += count;
                temp.push_back(idx[i++]);
            }

            while (j <= r)
                temp.push_back(idx[j++]);

            for (int k = l; k <= r; k++)
                idx[k] = temp[k - l];
        };

        solve(0, n - 1);
        return ans;
    }
};
```

**Line-by-line walkthrough:**
- `idx[i] = i` creates the indirection array so sorting rearranges original indices without disturbing `nums` or losing where to write into `ans`.
- `if (l >= r) return;` stops recursion at subarrays of size `0` or `1` (base case: zero internal inversions).
- `count` resets to `0` for every merge and tracks how many right-half elements have been emitted before the current left-half element.
- `if (nums[idx[j]] < nums[idx[i]])` uses strict `<` so equal values from the right do **not** increment `count`.
- When a left-half element is emitted (either in the main loop or the leftover `while (i <= mid)` loop), `ans[idx[i]] += count;` adds all smaller right-half elements that jumped ahead of it during this merge.
- Finally, `temp` is copied back into `idx[l..r]` so the parent call sees a sorted slice.
- *(Minor implementation caveat: allocating a fresh `vector<int> temp` inside each call without `reserve` adds repeated heap allocations, and `std::function` has slight type-erasure overhead. Asymptotic complexity remains `O(n log n)` time and `O(n)` peak space, though reusing a single shared `temp` buffer with a member function is slightly faster in practice.)*

## I. Complexity Analysis

- **Time Complexity:** `O(n log n)`
  - Recursion splits the array into `log n` levels.
  - At each level, the merge loops visit all `n` indices linearly (`O(n)` per level).
  - Total: `O(n log n)`.
- **Space Complexity:** `O(n)`
  - `ans` and `idx` each take `O(n)`.
  - At any instant, `temp` uses at most `O(n)` auxiliary memory (destroyed upon returning from each merge).
  - Recursion call stack depth is `O(log n)`.

## J. Key Learnings

- **Main DSA concept:** **Merge Sort Inversion Counting** with an **index indirection array**.
- **Key observation:** Every pair `(a, b)` with `a < b` gets separated into left and right halves at **exactly one** recursion level, making merge time the ideal place to count cross-half relationships.
- **Common mistakes:**
  - Sorting `nums` directly and losing original indices when updating `ans`.
  - Using `<=` instead of `<` in `nums[idx[j]] < nums[idx[i]]`, which mistakenly counts equal elements as smaller.
  - Forgetting `ans[idx[i]] += count;` inside the leftover `while (i <= mid)` loop!
  - Adding `count` to `ans[i]` instead of `ans[idx[i]]`.
- **When to reuse this pattern:** Counting inversions, reverse pairs, range-sum pairs, or "smaller/greater elements to the right/left" problems when `n <= 10^5`.
- **Similar problems:**
  - [Count of Range Sum](https://leetcode.com/problems/count-of-range-sum/) (Hard)
  - [Queue Reconstruction by Height](https://leetcode.com/problems/queue-reconstruction-by-height/) (Medium)
  - [Reverse Pairs](https://leetcode.com/problems/reverse-pairs/) (Hard)
  - [How Many Numbers Are Smaller Than the Current Number](https://leetcode.com/problems/how-many-numbers-are-smaller-than-the-current-number/) (Easy)
