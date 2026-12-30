# 2948. Make Lexicographically Smallest Array by Swapping Elements

## A. Problem Overview

- **Problem:** 2948. Make Lexicographically Smallest Array by Swapping Elements
- **Difficulty:** Medium
- **Topics / Patterns:** Array, Sorting, Connected Components (Group Partitioning)
- **Language:** C++
- **LeetCode Link:** [https://leetcode.com/problems/make-lexicographically-smallest-array-by-swapping-elements/](https://leetcode.com/problems/make-lexicographically-smallest-array-by-swapping-elements/)
- **Solution File:** [2948-make-lexicographically-smallest-array-by-swapping-elements.cpp](./2948-make-lexicographically-smallest-array-by-swapping-elements.cpp)

## B. Understand the Problem

You can swap any two elements `nums[i]` and `nums[j]` (any number of times) if `|nums[i] - nums[j]| <= limit`. Return the **lexicographically smallest** array achievable.

## C. Examples

- **Example 1:** `nums = [1,5,3,9,8], limit = 2` → **`[1,3,5,8,9]`**.
- **Example 2:** `nums = [1,7,6,18,2,1], limit = 3` → **`[1,6,7,18,1,2]`**.

## D. Brute Force Approach

Build a graph connecting every pair with `|nums[i] - nums[j]| <= limit`, run Union-Find/DFS, and sort values and indices per component.

- **Time Complexity:** `O(n^2)` — too slow for large `n`.
- **Space Complexity:** `O(n^2)`.

## E. Optimized Approach

Because swapping is **transitive**, once we sort `(value, original_index)` pairs, connected components are simply **maximal contiguous blocks** where consecutive values differ by at most `limit`!

For each contiguous block `[i, j)`:
1. The values are already sorted in ascending order.
2. Sort the block's original `indices` ascending.
3. Place the smallest value at the smallest index, second smallest at second smallest, etc.

## F. Step-by-Step Dry Run

`nums = [1, 7, 6, 18, 2, 1], limit = 3`:
- Sorted pairs: `[(1,0), (1,5), (2,4), (6,2), (7,1), (18,3)]`.
- Group 1 (`<= 3` gap): values `[1, 1, 2]`, indices sorted `[0, 4, 5]` → `ans[0]=1, ans[4]=1, ans[5]=2`.
- Group 2: values `[6, 7]`, indices sorted `[1, 2]` → `ans[1]=6, ans[2]=7`.
- Group 3: values `[18]`, indices sorted `[3]` → `ans[3]=18`.
- Result: **`[1, 6, 7, 18, 1, 2]`**.

## G. Visual Explanation

```mermaid
flowchart LR
    A["Pair (nums[i], i) and sort by value"] --> B["Split into blocks where gap <= limit"]
    B --> C["Sort each block's original indices"]
    C --> D["Assign sorted values to sorted indices"]
```

## H. C++ Solution

```cpp
class Solution {
public:
    vector<int> lexicographicallySmallestArray(vector<int>& nums, int limit) {
        int n = nums.size();

        vector<pair<int, int>> arr;

        for (int i = 0; i < n; i++)
            arr.push_back({nums[i], i});

        sort(arr.begin(), arr.end());

        vector<int> ans(n);

        int i = 0;

        while (i < n) {
            int j = i + 1;

            while (j < n && arr[j].first - arr[j - 1].first <= limit)
                j++;

            vector<int> values, indices;

            for (int k = i; k < j; k++) {
                values.push_back(arr[k].first);
                indices.push_back(arr[k].second);
            }

            sort(indices.begin(), indices.end());

            for (int k = 0; k < values.size(); k++)
                ans[indices[k]] = values[k];

            i = j;
        }

        return ans;
    }
};
```

- Sorting pairs `(value, index)` replaces Union-Find completely with a single linear grouping pass.

## I. Complexity Analysis

- **Time Complexity:** `O(n log n)` — sorting pairs once, plus sorting disjoint index subsets summing to `n`.
- **Space Complexity:** `O(n)`.

## J. Key Learnings

- **Main Concept:** Sorting turns transitive threshold-swap graphs (`|a - b| <= limit`) into contiguous intervals.
- **Common Mistake:** Comparing `arr[j].first - arr[i].first <= limit` instead of adjacent `arr[j].first - arr[j - 1].first <= limit` (misses transitive swaps!).
