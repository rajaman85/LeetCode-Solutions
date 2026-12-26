# 347. Top K Frequent Elements

## A. Problem Overview

- **Problem Number:** 347
- **Title:** Top K Frequent Elements
- **Difficulty:** Medium
- **Topics & Patterns:** Array, Hash Table, Divide and Conquer, Sorting, Heap (Priority Queue), Bucket Sort, Counting, Quickselect
- **LeetCode URL:** [https://leetcode.com/problems/top-k-frequent-elements/](https://leetcode.com/problems/top-k-frequent-elements/)
- **C++ Solution:** [./0347-top-k-frequent-elements.cpp](./0347-top-k-frequent-elements.cpp)
- **Interactive Visualization:** [./visualization.html](./visualization.html)

## B. Understand the Problem

- **What is given?** An integer array `nums` and an integer `k`.
- **What do we need to find?** The `k` distinct integers that appear most often in `nums`.
- **Important conditions:**
  - The answer may be returned in **any order**.
  - `k` is always valid (`1 <= k <= number of unique elements`).
  - The answer is **guaranteed to be unique** (no tie-breaking ambiguity at the k-th boundary).
  - Follow-up: Can we beat `O(n log n)` time complexity?
- **Expected output:** A `vector<int>` of length `k` containing the `k` most frequent elements.

## C. Examples

**Example 1:**

- **Input:** `nums = [1,1,1,2,2,3], k = 2`
- **Output:** `[1,2]`
- **Explanation:** `1` appears 3 times, `2` appears 2 times, and `3` appears 1 time. The 2 most frequent elements are `1` and `2`.

**Example 2:**

- **Input:** `nums = [1], k = 1`
- **Output:** `[1]`
- **Explanation:** There is only one element (`1`) with frequency 1, so it is the top 1 frequent element.

**Example 3:**

- **Input:** `nums = [1,2,1,2,1,2,3,1,3,2], k = 2`
- **Output:** `[1,2]`
- **Explanation:** `1` appears 4 times, `2` appears 4 times, and `3` appears 2 times. The 2 most frequent elements are `1` and `2`.

**Constraints:**

- `1 <= nums.length <= 10^(5)`
- `-10^(4) <= nums[i] <= 10^(4)`
- `k` is in the range `[1, the number of unique elements in the array]`.
- It is guaranteed that the answer is unique.

## D. Brute Force Approach

1. Count the frequency of every unique number using an `unordered_map<int, int>`.
2. Copy all `(frequency, value)` pairs into a vector.
3. Sort the entire vector in descending order of frequency.
4. Return the values of the first `k` entries.

- **Time Complexity:** `O(n + u log u)`, where `u` is the number of unique elements (`O(n log n)` in the worst case when all elements are distinct).
- **Space Complexity:** `O(u)` for the hash map and the list of pairs.
- **Why optimize?** Sorting *all* `u` unique elements wastes work when we only care about the top `k`. Maintaining only the top `k` candidates avoids paying `log u` per item when `k` is small.

## E. Optimized Approach

The submitted solution uses a **frequency hash map + min-heap of size capped at `k`**.

- **Main observation:** Think of the min-heap as an exclusive VIP club with only `k` seats, where the **least frequent** member sits right at the door (`pq.top()`). Whenever a new unique number enters and the club exceeds `k` members, we immediately evict the lowest-frequency element at the top. After scanning all unique elements, the `k` survivors must be the `k` most frequent elements.
- **Why a min-heap instead of a max-heap?** A max-heap would store all `u` unique elements (`O(u log u)` to build/extract or `O(u + k log u)`). A **min-heap** keeps size bounded at `k`, so each push/pop costs only `O(log k)`.
- **Data structures:**
  - `unordered_map<int, int> freq` to count occurrences in `O(1)` average time per element.
  - `priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq` storing `{frequency, value}` pairs so the pair with the smallest frequency is always at the top.
- **Note on textbook follow-up:** This `O(n log k)` solution beats `O(n log n)` whenever `k << n`, though in the worst case (`k ≈ n`) it reaches `O(n log n)`. If strict worst-case `O(n)` is required, **Bucket Sort** (array of buckets indexed by frequency `0..n`) achieves `O(n)` time and `O(n)` space; **Quickselect** achieves `O(n)` average time.

## F. Step-by-Step Dry Run

Trace on Example 1: `nums = [1, 1, 1, 2, 2, 3]`, `k = 2`.

**Phase 1: Build frequency map `freq`**

| Index | `x = nums[i]` | `freq` after update |
|------:|--------------:|---------------------|
| 0 | 1 | `{1: 1}` |
| 1 | 1 | `{1: 2}` |
| 2 | 1 | `{1: 3}` |
| 3 | 2 | `{1: 3, 2: 1}` |
| 4 | 2 | `{1: 3, 2: 2}` |
| 5 | 3 | `{1: 3, 2: 2, 3: 1}` |

**Phase 2: Maintain min-heap `pq` of max size `k = 2`**

(For readability, suppose we iterate over entries in order `(1,3)`, `(2,2)`, `(3,1)`. Note that `unordered_map` iteration order is arbitrary, but the final surviving set is identical regardless of order!)

| Entry `(val, count)` | Pushed `{count, val}` | `pq.size() > 2`? | Action | Min-Heap `pq` (top first) |
|----------------------|-----------------------|------------------|--------|---------------------------|
| `(1, 3)` | `{3, 1}` | No (`1 <= 2`) | Keep | `[{3, 1}]` |
| `(2, 2)` | `{2, 2}` | No (`2 <= 2`) | Keep | `[{2, 2}, {3, 1}]` |
| `(3, 1)` | `{1, 3}` | Yes (`3 > 2`) | Pop top `{1, 3}` | `[{2, 2}, {3, 1}]` |

**Phase 3: Extract `ans` from `pq`**

| Step | `pq.top()` | Pushed to `ans` | `ans` | Remaining `pq` |
|-----:|------------|-----------------|-------|----------------|
| 1 | `{2, 2}` | `2` | `[2]` | `[{3, 1}]` |
| 2 | `{3, 1}` | `1` | `[2, 1]` | `[]` |

Since any order is accepted, `[2, 1]` is a valid output matching `[1, 2]`.

## G. Visual Explanation

```mermaid
flowchart TD
    A["Input: nums, k"] --> B["Count frequencies in unordered_map freq"]
    B --> C["Create min-heap pq storing (count, value)"]
    C --> D["For each (value, count) in freq"]
    D --> E["Push (count, value) into pq"]
    E --> F{"pq.size() > k?"}
    F -- "Yes" --> G["Pop smallest frequency at pq.top()"]
    F -- "No" --> H["Keep current heap"]
    G --> H
    H --> I{"More entries in freq?"}
    I -- "Yes" --> D
    I -- "No" --> J["Pop all k elements from pq into ans"]
    J --> K["Return ans"]
```

The diagram shows the three clear phases: aggregate frequencies, filter through a size-`k` min-heap so only the top `k` frequencies survive, and drain the heap into the result vector.

[Open interactive visualization](./visualization.html)

## H. C++ Solution

```cpp
/*
 * Problem: 347. Top K Frequent Elements
 * Difficulty: Medium
 * Primary Topic: Heap and Priority Queue
 * Approach: Frequency map with min-heap capped at size k
 * Time Complexity: O(n log k)
 * Space Complexity: O(n)
 * Link: https://leetcode.com/problems/top-k-frequent-elements/
 */

class Solution {
public:
    vector<int> topKFrequent(vector<int>& nums, int k) {
        unordered_map<int, int> freq;

        for (int x : nums) {
            freq[x]++;
        }

        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;

        for (auto it : freq) {
            pq.push({it.second, it.first});

            if (pq.size() > k) {
                pq.pop();
            }
        }

        vector<int> ans;

        while (!pq.empty()) {
            ans.push_back(pq.top().second);
            pq.pop();
        }

        return ans;
    }
};
```

**Code Walkthrough:**

- `unordered_map<int, int> freq` maps each value `x` to how many times it occurs.
- `priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq` configures C++'s default max-heap into a **min-heap**. Pairs are ordered lexicographically, so placing `it.second` (the frequency) first guarantees the lowest-frequency element stays at `pq.top()`.
- Pushing every entry and popping whenever `pq.size() > k` ensures the heap never holds more than `k + 1` elements momentarily and always retains the `k` largest frequencies seen so far.
- Finally, draining `pq` extracts `.second` (the original element value) into `ans`.

## I. Complexity Analysis

- **Time Complexity:** `O(n log k)`
  - Building `freq` takes `O(n)` average time.
  - Iterating over `u <= n` unique entries performs one push and at most one pop on a heap of size at most `k`, costing `O(u log k)`.
  - Draining `k` elements costs `O(k log k)`.
  - Combined: `O(n + u log k)`, which simplifies to `O(n log k)`.
- **Space Complexity:** `O(n)`
  - `freq` stores up to `u <= n` entries: `O(u)`.
  - `pq` stores at most `k + 1` pairs: `O(k)`.
  - `ans` stores `k` integers: `O(k)`.
  - Overall worst-case space is `O(n)`.

## J. Key Learnings

- **Main DSA Concept:** Top-K pattern using a **min-heap** of size `k` paired with frequency counting.
- **Key Observation:** To keep the `k` *largest* items, evict the *smallest* one whenever the container exceeds size `k` — hence a min-heap (not a max-heap).
- **Common Mistakes:**
  - Putting `{value, frequency}` instead of `{frequency, value}` in the pair, causing the heap to order by value instead of frequency.
  - Forgetting `greater<pair<int, int>>`, which defaults to a max-heap and keeps the *least* frequent elements instead.
  - Using `pq.pop()` inside the extraction loop without reading `pq.top().second` first.
- **When to Reuse This Pattern:** Whenever a problem asks for the top/best `k` elements ranked by frequency, distance, or score without needing all `n` elements fully sorted.
- **Similar Problems:**
  - [Word Frequency](https://leetcode.com/problems/word-frequency/) (Medium)
  - [Kth Largest Element in an Array](https://leetcode.com/problems/kth-largest-element-in-an-array/) (Medium)
  - [Sort Characters By Frequency](https://leetcode.com/problems/sort-characters-by-frequency/) (Medium)
  - [Split Array into Consecutive Subsequences](https://leetcode.com/problems/split-array-into-consecutive-subsequences/) (Medium)
