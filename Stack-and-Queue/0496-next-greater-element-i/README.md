# 496. Next Greater Element I

## A. Problem Overview

| Field | Details |
| --- | --- |
| **Problem #** | 496 |
| **Title** | Next Greater Element I |
| **Difficulty** | Easy |
| **Topics & Patterns** | Array, Hash Table, Stack, Monotonic Stack |
| **LeetCode URL** | [https://leetcode.com/problems/next-greater-element-i/](https://leetcode.com/problems/next-greater-element-i/) |
| **C++ Solution** | [0496-next-greater-element-i.cpp](./0496-next-greater-element-i.cpp) |

## B. Understand the Problem

- **What is given?** Two 0-indexed arrays `nums1` and `nums2` with **all unique integers**, where every element of `nums1` also appears in `nums2`.
- **What do we need to find?** For each element `x` in `nums1`, find the **first element strictly greater than `x` appearing to the right of `x` in `nums2`**. If none exists, record `-1`.
- **Conditions:**
  - Elements are distinct, so each value maps uniquely to one position in `nums2` and one next-greater answer.
  - The search is strictly to the right (not circular).
- **Expected output:** An array `ans` of length `nums1.length` containing the next greater element (or `-1`) for each item in `nums1`.

### Constraints

- 1 <= nums1.length <= nums2.length <= 1000
- 0 <= nums1[i], nums2[i] <= 10^(4)
- All integers in nums1 and nums2 are unique.
- All the integers of nums1 also appear in nums2.

## C. Examples

**Example 1:**

- **Input:** `nums1 = [4,1,2], nums2 = [1,3,4,2]`
- **Output:** `[-1,3,-1]`
- **Explanation:**
  - `4` in `nums2 = [1,3,4,2]`: only `2` is to its right (smaller), so answer is `-1`.
  - `1` in `nums2 = [1,3,4,2]`: the first greater element to its right is `3`.
  - `2` in `nums2 = [1,3,4,2]`: nothing is to its right, so answer is `-1`.

**Example 2:**

- **Input:** `nums1 = [2,4], nums2 = [1,2,3,4]`
- **Output:** `[3,-1]`
- **Explanation:**
  - `2` in `nums2 = [1,2,3,4]`: the first greater element to its right is `3`.
  - `4` in `nums2 = [1,2,3,4]`: nothing is to its right, so answer is `-1`.

## D. Brute Force Approach

For each element `x` in `nums1`:
1. Scan `nums2` to find the index `j` where `nums2[j] == x`.
2. Scan `k` from `j + 1` to `nums2.size() - 1` until `nums2[k] > x`.
3. Push `nums2[k]` if found, otherwise `-1`.

- **Time Complexity:** `O(m * n)` — where `m = nums1.length` and `n = nums2.length`.
- **Space Complexity:** `O(1)` auxiliary (excluding output).
- **Why optimize?** The follow-up asks for an **`O(nums1.length + nums2.length)`** solution. Repeatedly scanning `nums2` wastes work recalculating next-greater relationships that can be discovered in one linear sweep.

## E. Optimized Approach

- **Main observation:** Precompute the next greater element for **every** element in `nums2` in a single left-to-right pass using a **monotonic decreasing stack**, and store the results in a hash map (`unordered_map<int, int>`) for instant lookup when answering `nums1`.
- **Data structures:**
  1. `stack<int> st`: holds values from `nums2` that have *not yet found* a greater element to their right, maintained in strictly decreasing order from bottom to top.
  2. `unordered_map<int, int> mp`: maps each value `v` to its next greater element.
- **Why it works:**
  - As we iterate through `x` in `nums2`: while `st` is non-empty and `st.top() < x`, `x` is the **very first** element to the right that is larger than `st.top()`. So record `mp[st.top()] = x` and pop `st.top()`.
  - Then push `x` onto `st` so it can wait for its own next greater element.
  - Any elements still left on `st` after the loop have no next greater element; they simply won't exist as keys in `mp`.
  - Finally, iterate through `nums1`: if `x` is in `mp`, append `mp[x]`, otherwise append `-1`.
- **Beginner intuition:** Think of `st` as a waiting room for numbers looking for someone taller to walk past. Because everyone shorter than the newcomer immediately gets matched and leaves, the waiting room stays sorted tallest-at-bottom to shortest-at-top.

## F. Step-by-Step Dry Run

Input: `nums1 = [4, 1, 2]`, `nums2 = [1, 3, 4, 2]`.

### Pass 1: Scan `nums2`

| Element `x` | Action | Stack (bottom -> top) | Map `mp` |
| --- | --- | --- | --- |
| `1` | Stack empty -> push `1` | `[1]` | `{}` |
| `3` | `1 < 3` -> `mp[1] = 3`, pop `1`; push `3` | `[3]` | `{1: 3}` |
| `4` | `3 < 4` -> `mp[3] = 4`, pop `3`; push `4` | `[4]` | `{1: 3, 3: 4}` |
| `2` | `4 < 2` false -> push `2` | `[4, 2]` | `{1: 3, 3: 4}` |

### Pass 2: Build `ans` from `nums1`

| Query `x` | In `mp`? | Value appended | `ans` |
| --- | --- | --- | --- |
| `4` | No | `-1` | `[-1]` |
| `1` | Yes (`3`) | `3` | `[-1, 3]` |
| `2` | No | `-1` | `[-1, 3, -1]` |

Final output: **`[-1, 3, -1]`**.

## G. Visual Explanation

```mermaid
flowchart TD
    A["Empty stack st, empty map mp"] --> B["For each x in nums2"]
    B --> C{"st not empty AND st.top() < x?"}
    C -->|Yes| D["mp[st.top()] = x; st.pop()"]
    D --> C
    C -->|No| E["st.push(x)"]
    E --> F{"More in nums2?"}
    F -->|Yes| B
    F -->|No| G["For each x in nums1"]
    G --> H{"x in mp?"}
    H -->|Yes| I["ans.push_back(mp[x])"]
    H -->|No| J["ans.push_back(-1)"]
    I --> K["Return ans"]
    J --> K
```

A single monotonic decreasing sweep fills `mp` with every element's next greater neighbor, after which answering each query in `nums1` is just a hash-map lookup.

## H. C++ Solution

```cpp
/*
 * Problem: 496. Next Greater Element I
 * Difficulty: Easy
 * Primary Topic: Stack and Queue
 * Approach: Monotonic decreasing stack populating next-greater hash map
 * Time Complexity: O(n + m)
 * Space Complexity: O(n)
 * Link: https://leetcode.com/problems/next-greater-element-i/
 */

class Solution {
public:
    vector<int> nextGreaterElement(vector<int>& nums1, vector<int>& nums2) {
        unordered_map<int, int> mp;
        stack<int> st;

        for (int x : nums2) {
            while (!st.empty() && st.top() < x) {
                mp[st.top()] = x;
                st.pop();
            }

            st.push(x);
        }

        vector<int> ans;

        for (int x : nums1) {
            if (mp.find(x) != mp.end())
                ans.push_back(mp[x]);
            else
                ans.push_back(-1);
        }

        return ans;
    }
};
```

### Code Walkthrough

- `unordered_map<int, int> mp;` works safely without key collisions because all integers in `nums2` are guaranteed unique.
- `while (!st.empty() && st.top() < x)` resolves every smaller element waiting on the stack once `x` arrives.
- `mp.find(x) != mp.end()` distinguishes elements with a next greater value from elements still left on the stack (which default to `-1`) — notice this avoids accidentally inserting default `0` entries via `mp[x]`.
- Minor notes: `ans.reserve(nums1.size())` is omitted (harmless), and standalone compilation needs `#include <vector>`, `<stack>`, and `<unordered_map>`.

## I. Complexity Analysis

- **Time Complexity:** `O(m + n)` average — where `m = nums1.length` and `n = nums2.length`. Each element of `nums2` is pushed once and popped at most once (`O(n)` total), and each element of `nums1` performs one average-`O(1)` hash-map lookup (`O(m)`). *(Note: adversarial hash collisions in C++ `unordered_map` can degrade lookups in the theoretical worst case, though average runtime is linear.)*
- **Space Complexity:** `O(n)` auxiliary — `st` and `mp` hold at most `n` entries from `nums2` (plus `O(m)` for the returned `ans` vector).

## J. Key Learnings

- **Main DSA concept:** Monotonic decreasing stack + hash map precomputation.
- **Key observation:** Storing values as map keys works cleanly here specifically because `nums2` has no duplicates.
- **Common mistakes:**
  - Using `mp[x]` directly without `mp.find(x)` (returns `0` instead of `-1` when absent).
  - Forgetting that `unordered_map` only works directly when elements are unique (if duplicates existed, you'd need to key by index).
  - Checking `<=` instead of `<` (the problem asks for strictly *greater*).
- **When to reuse this pattern:** Any "next greater/smaller element to the right" problem — this is the foundational monotonic-stack template.
- **Similar problems:**
  - [Next Greater Element II](https://leetcode.com/problems/next-greater-element-ii/) (Medium)
  - [Next Greater Element III](https://leetcode.com/problems/next-greater-element-iii/) (Medium)
  - [Daily Temperatures](https://leetcode.com/problems/daily-temperatures/) (Medium)
  - [Sum of Subarray Ranges](https://leetcode.com/problems/sum-of-subarray-ranges/) (Medium)
