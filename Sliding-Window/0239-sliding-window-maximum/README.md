# 239. Sliding Window Maximum

## A. Problem Overview

- **Problem #:** 239
- **Title:** Sliding Window Maximum
- **Difficulty:** Hard
- **Topics & Patterns:** Array, Queue, Sliding Window, Monotonic Queue (Deque)
- **LeetCode URL:** https://leetcode.com/problems/sliding-window-maximum/
- **C++ Solution:** [0239-sliding-window-maximum.cpp](./0239-sliding-window-maximum.cpp)
- **Interactive Visualization:** [visualization.html](./visualization.html)

## B. Understand the Problem

- **What is given?** An integer array `nums` and a window size `k`.
- **What do we need to find?** The **maximum element** inside every contiguous window of length `k` as it slides from left to right by `1` position at a time.
- **Conditions:**
  - Total number of windows is `n - k + 1`.
  - Window at step `i` (once `i >= k - 1`) covers `[i - k + 1 .. i]`.
- **Expected output:** A `vector<int>` containing the maximum of each window in order.

**Constraints:**

- `1 <= nums.length <= 10^(5)`
- `-10^(4) <= nums[i] <= 10^(4)`
- `1 <= k <= nums.length`

## C. Examples

### Example 1

- **Input:** `nums = [1,3,-1,-3,5,3,6,7], k = 3`
- **Output:** `[3,3,5,5,6,7]`
- **Explanation:**
  ```text
  Window position                Max
  ---------------               -----
  [1  3  -1] -3  5  3  6  7       3
   1 [3  -1  -3] 5  3  6  7       3
   1  3 [-1  -3  5] 3  6  7       5
   1  3  -1 [-3  5  3] 6  7       5
   1  3  -1  -3 [5  3  6] 7       6
   1  3  -1  -3  5 [3  6  7]      7
  ```

### Example 2

- **Input:** `nums = [1], k = 1`
- **Output:** `[1]`
- **Explanation:** There is only one window `[1]`, whose maximum is `1`.

## D. Brute Force Approach

For each of the `n - k + 1` window positions, scan all `k` elements inside the window to find the max:

- **Time Complexity:** `O(n * k)`.
- **Space Complexity:** `O(1)` auxiliary.
- **Alternative (Max-Heap / Multiset):** Keep window elements in a `priority_queue` or `multiset` — improves time to `O(n log n)` / `O(n log k)`.
- **Why optimization is needed:** For `n = 10^5, k = 5 * 10^4`, `O(n * k) = 5 * 10^9` times out. A **monotonic deque** brings it down to pure **`O(n)` time** and **`O(k)` space**!

## E. Optimized Approach

**Main Observation (Monotonic Decreasing Deque of Indices):**

Suppose index `a < b` are both inside the current window, and `nums[a] <= nums[b]`. Can `nums[a]` **ever** be the maximum of the current window or *any future window*?

**No!** Because `nums[b]` is both **larger (or equal)** AND **newer** (it stays in the window longer than `nums[a]`). So `nums[a]` is permanently useless and can be discarded!

We store **indices** in a `deque<int> dq` maintaining two invariants at all times:
1. **Window validity:** All indices in `dq` lie inside `[i - k + 1 .. i]` (oldest index at the **front**).
2. **Strictly decreasing values:** `nums[dq[0]] > nums[dq[1]] > ... > nums[dq.back()]`.

For each index `i` from `0` to `n - 1`:
1. **Expire outdated front:** While `!dq.empty() && dq.front() <= i - k`, call `dq.pop_front()`.
2. **Maintain decreasing order:** While `!dq.empty() && nums[dq.back()] <= nums[i]`, call `dq.pop_back()`.
3. **Insert current index:** `dq.push_back(i)`.
4. **Record maximum:** Once the first full window forms (`i >= k - 1`), the front index holds the maximum: `ans.push_back(nums[dq.front()])`.

**Data Structures Used:** `deque<int> dq` (double-ended queue supporting `O(1)` push/pop from both ends).

**Beginner Intuition:** Think of the deque as a "VIP leaderboard" of candidates still inside the window, ordered from tallest (`front`) to shortest (`back`). Whenever a new taller person walks in from the right, every shorter person in front of them gets kicked off the back — they'll never win again!

## F. Step-by-Step Dry Run

Trace on **Example 1**: `nums = [1, 3, -1, -3, 5, 3, 6, 7]`, `k = 3`.

| `i` | `nums[i]` | Pop Front (expired `<= i-3`) | Pop Back (`<= nums[i]`) | `dq` (indices) | `dq` (values) | `ans` (if `i >= 2`) |
| :---: | :---: | :--- | :--- | :--- | :--- | :--- |
| 0 | 1 | — | — | `[0]` | `[1]` | — |
| 1 | 3 | — | `0 (1)` | `[1]` | `[3]` | — |
| 2 | -1 | — | — | `[1, 2]` | `[3, -1]` | `[3]` |
| 3 | -3 | — | — | `[1, 2, 3]` | `[3, -1, -3]` | `[3, 3]` |
| 4 | 5 | `1` (`1 <= 1`) | `3 (-3)`, `2 (-1)` | `[4]` | `[5]` | `[3, 3, 5]` |
| 5 | 3 | — | — | `[4, 5]` | `[5, 3]` | `[3, 3, 5, 5]` |
| 6 | 6 | — | `5 (3)`, `4 (5)` | `[6]` | `[6]` | `[3, 3, 5, 5, 6]` |
| 7 | 7 | — | `6 (6)` | `[7]` | `[7]` | `[3, 3, 5, 5, 6, 7]` |

Final returned value: **`[3, 3, 5, 5, 6, 7]`**.

## G. Visual Explanation

```mermaid
flowchart TD
    A["dq = empty deque, ans = []"] --> B["Loop i = 0 to nums.size() - 1"]
    B --> C{"!dq.empty() and dq.front() <= i - k?"}
    C -- "Yes" --> D["dq.pop_front() (expired)"]
    D --> C
    C -- "No" --> E{"!dq.empty() and nums[dq.back()] <= nums[i]?"}
    E -- "Yes" --> F["dq.pop_back() (dominated)"]
    F --> E
    E -- "No" --> G["dq.push_back(i)"]
    G --> H{"i >= k - 1?"}
    H -- "Yes" --> I["ans.push_back(nums[dq.front()])"]
    H -- "No" --> B
    I --> B
```

Every index enters `dq` once and is removed at most once (either from the front when it falls out of the window, or from the back when a newer, larger value dominates it).

[Open interactive visualization](./visualization.html)

## H. C++ Solution

```cpp
/*
 * Problem: 239. Sliding Window Maximum
 * Difficulty: Hard
 * Primary Topic: Sliding Window
 * Approach: Monotonic decreasing deque of indices
 * Time Complexity: O(n)
 * Space Complexity: O(k)
 * Link: https://leetcode.com/problems/sliding-window-maximum/
 */

class Solution {
public:
    vector<int> maxSlidingWindow(vector<int>& nums, int k) {
        deque<int> dq;
        vector<int> ans;

        for (int i = 0; i < nums.size(); i++) {
            while (!dq.empty() && dq.front() <= i - k) {
                dq.pop_front();
            }

            while (!dq.empty() && nums[dq.back()] <= nums[i]) {
                dq.pop_back();
            }

            dq.push_back(i);

            if (i >= k - 1) {
                ans.push_back(nums[dq.front()]);
            }
        }

        return ans;
    }
};
```

**Key Lines Explained:**

- `deque<int> dq;` — stores **indices** (not raw values) so we can check expiration (`dq.front() <= i - k`) in `O(1)`.
- `while (!dq.empty() && dq.front() <= i - k) dq.pop_front();` — removes indices that fell off the left edge of the window `[i - k + 1 .. i]`.
- `while (!dq.empty() && nums[dq.back()] <= nums[i]) dq.pop_back();` — using `<=` discards older tied elements so the newer duplicate remains in the window longer.
- `if (i >= k - 1) ans.push_back(nums[dq.front()]);` — emits the window max starting once the very first window of size `k` is complete.

## I. Complexity Analysis

- **Time Complexity:** `O(n)`
  - Even with nested `while` loops, every index `0 .. n - 1` is pushed onto `dq` **exactly once** and popped **at most once**. Total deque operations are at most `2n`.
- **Space Complexity:** `O(k)` auxiliary (ignoring the output vector `ans` of size `n - k + 1`).
  - Because expired indices are evicted immediately, `dq` holds at most `k` indices at any time.

## J. Key Learnings

- **Main DSA Concept:** Monotonic decreasing deque (double-ended queue).
- **Key Observation:** An older element that is `<=` a newer element can *never* be the max of any current or future window.
- **Common Mistakes:**
  - Storing **values** instead of **indices** in `dq` (breaks duplicate handling and window expiration checks).
  - Forgetting `if (i >= k - 1)` and emitting partial window results during the first `k - 1` indices.
  - Using `dq.front() < i - k` instead of `<=` (allows a window of size `k + 1`!).
- **When to Reuse This Pattern:** Anytime you need the sliding-window min/max or monotonic queue DP optimization in `O(n)` time.
- **Similar Problems:**
  - [Minimum Window Substring](https://leetcode.com/problems/minimum-window-substring/) (Hard)
  - [Min Stack](https://leetcode.com/problems/min-stack/) (Medium)
  - [Longest Substring with At Most Two Distinct Characters](https://leetcode.com/problems/longest-substring-with-at-most-two-distinct-characters/) (Medium)
  - [Paint House II](https://leetcode.com/problems/paint-house-ii/) (Hard)
