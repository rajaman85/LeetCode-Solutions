# 3738. Longest Non-Decreasing Subarray After Replacing at Most One Element

## A. Problem Overview

| Field | Details |
| :--- | :--- |
| **Problem #** | 3738 |
| **Title** | Longest Non-Decreasing Subarray After Replacing at Most One Element |
| **Difficulty** | Medium |
| **Topics & Patterns** | Array, Dynamic Programming, Prefix/Suffix DP |
| **LeetCode URL** | [Longest Non-Decreasing Subarray After Replacing at Most One Element](https://leetcode.com/problems/longest-non-decreasing-subarray-after-replacing-at-most-one-element/) |
| **C++ Solution** | [3738-longest-non-decreasing-subarray-after-replacing-at-most-one-element.cpp](./3738-longest-non-decreasing-subarray-after-replacing-at-most-one-element.cpp) |

---

## B. Understand the Problem

- **What is given?** An integer array `nums` (`1 <= nums.length <= 10^5`, values in `[-10^9, 10^9]`).
- **What to find?** The length of the **longest contiguous non-decreasing subarray** obtainable after replacing **at most one** element with any integer value.
- **Conditions:**
  - "Non-decreasing" means `a[k] >= a[k - 1]` (equal adjacent values are allowed!).
  - You can replace 0 or 1 element with **any** integer (even negative, huge, or equal to a neighbor).
- **Expected output:** A single integer representing the maximum achievable subarray length.

---

## C. Examples

### Example 1
```text
Input: nums = [1,2,3,1,2]

Output: 4

Explanation:

Replacing nums[3] = 1 with 3 gives the array [1, 2, 3, 3, 2].

The longest non-decreasing subarray is [1, 2, 3, 3], which has a length of 4.
```

### Example 2
```text
Input: nums = [2,2,2,2,2]

Output: 5

Explanation:

All elements in nums are equal, so it is already non-decreasing and the entire nums forms a subarray of length 5.
```

### Constraints
- `1 <= nums.length <= 10^5`
- `-10^9 <= nums[i] <= 10^9`

---

## D. Brute Force Approach

1. For every index `i` (and the "no replacement" case), imagine changing `nums[i]` to any value that fits its neighbors (`nums[i-1]`, `nums[i+1]`, or `-∞`/`+∞`).
2. Scan the entire array in $O(n)$ time to measure the longest non-decreasing contiguous run.
3. Return the overall maximum length.

- **Time Complexity:** $O(n^2)$
- **Space Complexity:** $O(1)$
- **Why optimization is needed:** For `n = 10^5`, $n^2 = 10^{10}$ operations will time out. Precomputing run lengths ending at and starting at every index reduces each candidate replacement check to $O(1)$!

---

## E. Optimized Approach

- **Main Observation (Prefix + Suffix Bridging):**
  Precompute two arrays of length `n`, initialized to `1`:
  1. **`left[i]`** = length of the longest non-decreasing subarray **ending at index `i`**.
     - `if (nums[i] >= nums[i - 1]) left[i] = left[i - 1] + 1;`
  2. **`right[i]`** = length of the longest non-decreasing subarray **starting at index `i`**.
     - `if (nums[i] <= nums[i + 1]) right[i] = right[i + 1] + 1;`

  Now suppose we **replace `nums[i]`** with a well-chosen value. There are three ways `nums[i]` can extend or join runs:
  1. **Extend the left run** (set `nums[i] = nums[i - 1]`): length = `left[i - 1] + 1` (if `i > 0`).
  2. **Extend the right run** (set `nums[i] = nums[i + 1]`): length = `right[i + 1] + 1` (if `i < n - 1`).
  3. **Bridge both runs together**: if `nums[i - 1] <= nums[i + 1]`, we can pick any value `v` with `nums[i - 1] <= v <= nums[i + 1]` (for example, `v = nums[i - 1]`) and smoothly connect the left run, `nums[i]`, and the right run!
     length = `left[i - 1] + 1 + right[i + 1]`.

- **Why "0 replacements" is already covered:**
  - If `n == 1`, `ans` starts at `1`.
  - For any `n >= 2`, if the array already has a non-decreasing run `[l..r]` (even the entire array `[0..n-1]`), picking `i = r` (with `r > 0`) gives `left[r - 1] + 1 >= r - l + 1`, so `left[i - 1] + 1` and `right[i + 1] + 1` automatically equal or exceed any unedited run length!
- **Data Structures:** Two `vector<int>` arrays `left` and `right` of size `n`.

---

## F. Step-by-Step Dry Run

Trace on **Example 1**: `nums = [1, 2, 3, 1, 2]` (`n = 5`).

### Step 1 & 2: Compute `left` and `right`
| Index `i` | `0` | `1` | `2` | `3` | `4` |
| :--- | :---: | :---: | :---: | :---: | :---: |
| **`nums[i]`** | `1` | `2` | `3` | `1` | `2` |
| **`left[i]`** (ends at `i`) | `1` | `2` | `3` | `1` | `2` |
| **`right[i]`** (starts at `i`) | `3` | `2` | `1` | `2` | `1` |

### Step 3: Evaluate replacing each index `i` (`ans = 1`)
| `i` | `nums[i]` | Extend left (`left[i-1] + 1`) | Extend right (`right[i+1] + 1`) | Bridge condition `nums[i-1] <= nums[i+1]`? | Bridge length | Running `ans` |
| :---: | :---: | :---: | :---: | :---: | :---: | :---: |
| `0` | `1` | — | `right[1] + 1 = 3` | — | — | `3` |
| `1` | `2` | `left[0] + 1 = 2` | `right[2] + 1 = 2` | `1 <= 3` (Yes) | `1 + 1 + 1 = 3` | `3` |
| `2` | `3` | `left[1] + 1 = 3` | `right[3] + 1 = 3` | `2 <= 1` (No) | — | `3` |
| `3` | `1` | **`left[2] + 1 = 4`** | `right[4] + 1 = 2` | `3 <= 2` (No) | — | **`4`** |
| `4` | `2` | `left[3] + 1 = 2` | — | — | — | `4` |

Final answer: `ans = 4` (replacing `nums[3] = 1` with `3` yields `[1, 2, 3, 3]`).

---

## G. Visual Explanation

```mermaid
flowchart TD
    A["Init left[0..n-1] = 1, right[0..n-1] = 1"] --> B["Forward pass: if nums[i] >= nums[i-1], left[i] = left[i-1] + 1"]
    B --> C["Backward pass: if nums[i] <= nums[i+1], right[i] = right[i+1] + 1"]
    C --> D["Init ans = 1, loop i from 0 to n - 1"]
    D --> E["Extend left: ans = max(ans, left[i-1] + 1)"]
    E --> F["Extend right: ans = max(ans, right[i+1] + 1)"]
    F --> G{"0 < i < n-1 and nums[i-1] <= nums[i+1]?"}
    G -->|Yes| H["Bridge: ans = max(ans, left[i-1] + right[i+1] + 1)"]
    G -->|No| D
    H --> D
    D -->|"done"| I["Return ans"]
```

**Walkthrough:** Splitting the array around the single replaced element `nums[i]` means the left side and right side are pure uninterrupted runs. Checking extend-left, extend-right, and bridge catches every optimal answer in one linear sweep.

---

## H. C++ Solution

```cpp
/*
 * Problem: 3738. Longest Non-Decreasing Subarray After Replacing at Most One Element
 * Difficulty: Medium
 * Primary Topic: Dynamic Programming
 * Approach: Prefix and suffix non-decreasing subarray lengths bridged at each index
 * Time Complexity: O(n)
 * Space Complexity: O(n)
 * Link: https://leetcode.com/problems/longest-non-decreasing-subarray-after-replacing-at-most-one-element/
 */

class Solution {
public:
    int longestSubarray(vector<int>& nums) {
        int n = nums.size();

        vector<int> left(n, 1), right(n, 1);

        for (int i = 1; i < n; i++) {
            if (nums[i] >= nums[i - 1]) {
                left[i] = left[i - 1] + 1;
            }
        }

        for (int i = n - 2; i >= 0; i--) {
            if (nums[i] <= nums[i + 1]) {
                right[i] = right[i + 1] + 1;
            }
        }

        int ans = 1;

        for (int i = 0; i < n; i++) {
            if (i > 0) {
                ans = max(ans, left[i - 1] + 1);
            }

            if (i < n - 1) {
                ans = max(ans, right[i + 1] + 1);
            }

            if (i > 0 && i < n - 1 &&
                nums[i - 1] <= nums[i + 1]) {

                ans = max(ans, left[i - 1] + right[i + 1] + 1);
            }
        }

        return ans;
    }
};
```

### Code Breakdown
- **`left` array (`nums[i] >= nums[i - 1]`)** — Stores length of the non-decreasing run ending at `i`. Uses `>=` since equal elements are valid.
- **`right` array (`nums[i] <= nums[i + 1]`)** — Stores length of the non-decreasing run starting at `i`.
- **`int ans = 1;`** — Safely handles the single-element edge case `n == 1`.
- **Three `ans = max(...)` checks per index `i`** — Evaluates extending left, extending right, and bridging across `i` when `nums[i - 1] <= nums[i + 1]`.

---

## I. Complexity Analysis

- **Time Complexity: $O(n)$**
  Three independent linear loops perform $O(1)$ work per element.
- **Space Complexity: $O(n)$**
  Stores the `left` and `right` DP arrays of length `n`.

---

## J. Key Learnings

- **Main DSA Concept:** Prefix / Suffix DP for "At Most One Modification" problems.
- **Key Observation:** Replacing `nums[i]` acts like a hinge between `left[i - 1]` and `right[i + 1]`. Because we can set `nums[i]` to **any** integer, bridging only requires `nums[i - 1] <= nums[i + 1]` (unlike *strictly increasing*, which would require `nums[i - 1] + 2 <= nums[i + 1]`!).
- **Common Mistakes:**
  - Checking strict inequality `<` instead of non-decreasing `<=` (fails on duplicates like `[2, 2, 2, 2, 2]`).
  - Forgetting the extend-left / extend-right options when bridging isn't possible (misses Example 1 where `nums[3] = 1` extends `[1, 2, 3]` to length 4!).
  - Initializing `ans = 0` instead of `1` (fails when `nums.size() == 1`).
- **When to Reuse This Pattern:** Anytime a contiguous subarray/sequence problem allows deleting or modifying exactly/at most one element (e.g., Longest Subarray of 1's After Deleting One Element, Maximum Subarray Sum with One Deletion).
- **Similar Problems:**
  - None listed in official metadata (conceptually related to *Longest Subarray of 1's After Deleting One Element* and *Maximum Subarray Sum with One Deletion*).
