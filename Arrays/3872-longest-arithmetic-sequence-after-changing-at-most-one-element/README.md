## A. Problem Overview

- **Problem:** 3872. Longest Arithmetic Sequence After Changing At Most One Element
- **Difficulty:** Medium
- **Topics & Patterns:** Array, Enumeration
- **LeetCode URL:** [Longest Arithmetic Sequence After Changing At Most One Element](https://leetcode.com/problems/longest-arithmetic-sequence-after-changing-at-most-one-element/)
- **Solution File:** [3872-longest-arithmetic-sequence-after-changing-at-most-one-element.cpp](./3872-longest-arithmetic-sequence-after-changing-at-most-one-element.cpp)

## B. Understand the Problem

- **What is given?** An integer array `nums` of length `n >= 4` containing positive integers up to `10^5`.
- **What do we need to find?** The maximum length of a **contiguous arithmetic subarray** you can get after replacing **at most one** element in `nums` with *any* integer (including negative integers or zero, as seen in Example 2).
- **Conditions:**
  - A subarray is arithmetic if every pair of consecutive elements has the exact same difference `d`.
  - You can modify at most one index `i` (`0 <= i < n`).
- **Expected output:** A single integer — the longest possible arithmetic subarray length.

## C. Examples

### Example 1

```
Input: nums = [9,7,5,10,1]
Output: 5
Explanation:
- Replace nums[3] = 10 with 3. The array becomes [9, 7, 5, 3, 1].
- Select the subarray [9, 7, 5, 3, 1], which is arithmetic because consecutive elements have a common difference of -2.
```

### Example 2

```
Input: nums = [1,2,6,7]
Output: 3
Explanation:
- Replace nums[0] = 1 with -2. The array becomes [-2, 2, 6, 7].
- Select the subarray [-2, 2, 6, 7], which is arithmetic because consecutive elements have a common difference of 4.
```

### Constraints

- `4 <= nums.length <= 10^(5)`
- `1 <= nums[i] <= 10^(5)`

## D. Brute Force Approach

Try changing each index `i` to every plausible value (based on its left neighbor's difference, its right neighbor's difference, or the average of `nums[i - 1]` and `nums[i + 1]`), and for each trial scan the whole array in `O(n)` to find the longest arithmetic subarray.

- **Time Complexity:** `O(n^2)` — for `n = 10^5`, scanning the array `O(n)` times times out.
- **Space Complexity:** `O(1)`.
- **Why optimize?** Re-scanning the entire array for each modified index `i` repeats work. Precomputing arithmetic run lengths ending at and starting at every index lets us evaluate modifying index `i` in `O(1)` time!

## E. Optimized Approach

- **Main observation:** Precompute two arrays:
  - `left[i]` = length of the longest arithmetic subarray **ending** at index `i`.
    - `left[0] = 1`, `left[1] = 2`. For `i >= 2`, if `nums[i] - nums[i - 1] == nums[i - 1] - nums[i - 2]`, then `left[i] = left[i - 1] + 1`, else `2`.
  - `right[i]` = length of the longest arithmetic subarray **starting** at index `i`.
    - `right[n - 1] = 1`, `right[n - 2] = 2`. For `i <= n - 3`, if `nums[i + 1] - nums[i] == nums[i + 2] - nums[i + 1]`, then `right[i] = right[i + 1] + 1`, else `2`.
- **Evaluating every possible changed index `i`:**
  - **Endpoints:**
    - Change `nums[n - 1]` to extend the left run ending at `n - 2` -> `left[n - 2] + 1`.
    - Change `nums[0]` to extend the right run starting at `1` -> `right[1] + 1`.
    - (This also covers the "change nothing" case: if the whole array is already arithmetic, `left[n - 2] + 1 == n`!)
  - **Interior index `i` (`1 <= i <= n - 2`):**
    1. **Extend left run only:** change `nums[i]` to match the left difference -> `left[i - 1] + 1`.
    2. **Extend right run only:** change `nums[i]` to match the right difference -> `right[i + 1] + 1`.
    3. **Bridge left and right together:** we can connect `nums[i - 1]` and `nums[i + 1]` through a single integer `nums[i]` only if `diff = nums[i + 1] - nums[i - 1]` is **even**. Then the required common difference is `d = diff / 2`, and `nums[i]` becomes `nums[i - 1] + d`:
       - Left contribution `a`: `left[i - 1]` if `i > 1 && nums[i - 1] - nums[i - 2] == d`, otherwise `1` (just `nums[i - 1]`).
       - Right contribution `b`: `right[i + 1]` if `i + 2 < n && nums[i + 2] - nums[i + 1] == d`, otherwise `1` (just `nums[i + 1]`).
       - Total bridged length = `a + b + 1`.
- **Beginner intuition:** Replacing one element can either tack one extra step onto an existing streak (`left[i-1] + 1` or `right[i+1] + 1`), or act as the missing middle link between two streaks that share the exact same step size `d`.

## F. Step-by-Step Dry Run

Input: `nums = [9, 7, 5, 10, 1]` (`n = 5`)

**Precomputation:**
- `left`: `left[0] = 1`, `left[1] = 2`.
  - `i = 2`: `5 - 7 == 7 - 9` (`-2 == -2`) -> `left[2] = 3`.
  - `i = 3`: `10 - 5 != 5 - 7` (`5 != -2`) -> `left[3] = 2`.
  - `i = 4`: `1 - 10 != 10 - 5` (`-9 != 5`) -> `left[4] = 2`.
  - Result: `left = [1, 2, 3, 2, 2]`.
- `right`: `right[4] = 1`, `right[3] = 2`.
  - `i = 2`: `10 - 5 != 1 - 10` (`5 != -9`) -> `right[2] = 2`.
  - `i = 1`: `5 - 7 != 10 - 5` (`-2 != 5`) -> `right[1] = 2`.
  - `i = 0`: `7 - 9 == 5 - 7` (`-2 == -2`) -> `right[0] = 3`.
  - Result: `right = [3, 2, 2, 2, 1]`.

Initial `ans = max(left[3], right[1]) + 1 = max(2, 2) + 1 = 3`.

| `i` | Extend `max(left[i-1], right[i+1]) + 1` | `diff = nums[i+1] - nums[i-1]` | Even? `d` | `a` (left match `d`) | `b` (right match `d`) | Bridge `a + b + 1` | Best `ans` |
| --- | --- | --- | --- | --- | --- | --- | --- |
| `1` | `max(1, 2) + 1 = 3` | `5 - 9 = -4` | Yes, `d = -2` | `1` (`i > 1` false) | `1` (`10-5 != -2`) | `3` | `3` |
| `2` | `max(2, 2) + 1 = 3` | `10 - 7 = 3` | No (odd) | — | — | — | `3` |
| `3` | `max(3, 1) + 1 = 4` | `1 - 5 = -4` | Yes, `d = -2` | `left[2] = 3` (`5-7 == -2`) | `1` (`i+2 < n` false) | **`5`** | **`5`** |

Final result: **`5`** (replacing `nums[3] = 10` with `3` yields `[9, 7, 5, 3, 1]`).

## G. Visual Explanation

```mermaid
flowchart TD
    A["Precompute left[i] (runs ending at i) and right[i] (runs starting at i)"] --> B["Init ans = max(left[n-2], right[1]) + 1"]
    B --> C["For each interior index i = 1 .. n - 2"]
    C --> D["Option 1: Extend left or right -> max(left[i-1], right[i+1]) + 1"]
    C --> E{"(nums[i+1] - nums[i-1]) even?"}
    E -- Yes --> F["d = diff / 2, match left & right slopes -> a + b + 1"]
    E -- No --> G["Skip bridge"]
    D --> H["Update ans"]
    F --> H
    G --> H
```

Every index `i` is evaluated in `O(1)` by considering whether changing `nums[i]` extends one neighboring arithmetic run or bridges both sides with a common step `d`.

## H. C++ Solution

```cpp
/*
 * Problem: 3872. Longest Arithmetic Sequence After Changing At Most One Element
 * Difficulty: Medium
 * Primary Topic: Arrays
 * Approach: Prefix and suffix arithmetic progression lengths bridging one changed index
 * Time Complexity: O(n)
 * Space Complexity: O(n)
 * Link: https://leetcode.com/problems/longest-arithmetic-sequence-after-changing-at-most-one-element/
 */

class Solution {
public:
    int longestArithmetic(vector<int>& nums) {
        int n = nums.size();

        vector<int> left(n, 2), right(n, 2);

        left[0] = 1;
        right[n - 1] = 1;

        for (int i = 2; i < n; i++) {
            if (nums[i] - nums[i - 1] == nums[i - 1] - nums[i - 2]) {
                left[i] = left[i - 1] + 1;
            }
        }

        for (int i = n - 3; i >= 0; i--) {
            if (nums[i + 1] - nums[i] == nums[i + 2] - nums[i + 1]) {
                right[i] = right[i + 1] + 1;
            }
        }

        int ans = max(left[n - 2], right[1]) + 1;

        for (int i = 1; i < n - 1; i++) {
            ans = max(ans, max(left[i - 1], right[i + 1]) + 1);

            int diff = nums[i + 1] - nums[i - 1];

            if (diff % 2 == 0) {
                int d = diff / 2;

                int a = 1, b = 1;

                if (i > 1 && nums[i - 1] - nums[i - 2] == d) {
                    a = left[i - 1];
                }

                if (i + 2 < n && nums[i + 2] - nums[i + 1] == d) {
                    b = right[i + 1];
                }

                ans = max(ans, a + b + 1);
            }
        }

        return ans;
    }
};
```

### Key Code Breakdown

- **Initialization:** Every two adjacent elements automatically form an arithmetic subarray of length `2`, so initializing `left` and `right` to `2` (with `left[0] = 1` and `right[n - 1] = 1`) keeps both DP loops crisp and short.
- **Endpoint handling:** `max(left[n - 2], right[1]) + 1` covers replacing `nums[n - 1]` or `nums[0]`, and also guarantees we never miss an unchanged full-array arithmetic progression.
- **Bridge check:** Verifying `diff % 2 == 0` ensures the replacement value must be an **integer**. (In C++, `-4 % 2 == 0` and `-3 % 2 == -1 != 0`, so `% 2 == 0` works correctly for negative differences too!)
- **Slope verification:** Checking `nums[i - 1] - nums[i - 2] == d` and `nums[i + 2] - nums[i + 1] == d` prevents mistakenly merging two runs that have *different* common differences!
- **Overflow note:** Values lie in `[1, 10^5]`, so `diff` is within `[-10^5, 10^5]`, completely safe in 32-bit `int`.

## I. Complexity Analysis

- **Time Complexity:** `O(n)`
  - Three simple linear passes: build `left`, build `right`, and sweep interior indices `i`.
- **Space Complexity:** `O(n)`
  - Two auxiliary vectors `left` and `right`, each of length `n`.

## J. Key Learnings

- **Main DSA concept:** Prefix + Suffix run-length precomputation ("delete/change at most one element" pattern).
- **Key observation:** Changing one index `i` separates the problem cleanly into independent information from `i - 1` (`left[i - 1]`) and `i + 1` (`right[i + 1]`), plus a parity check (`(nums[i + 1] - nums[i - 1]) % 2 == 0`) to test whether `nums[i]` can bridge them as an integer.
- **Common mistakes:**
  - Checking `diff % 2 == 1` instead of `diff % 2 == 0` (breaks on negative odd differences in C++).
  - Bridging `left[i - 1]` and `right[i + 1]` without verifying both sides actually have slope `d = diff / 2`!
  - Forgetting that replacing `nums[0]` or `nums[n - 1]` can extend an adjacent run (for example, in `[1, 2, 6, 7]`, replacing `nums[0]` with `-2` yields `[-2, 2, 6]` of length `3`).
- **When to reuse this pattern:** Anytime a subarray problem allows deleting, skipping, or modifying **at most one** element — precompute prefix state and suffix state, then combine around each split index `i`.
- **Related problems:**
  - [413. Arithmetic Slices](https://leetcode.com/problems/arithmetic-slices/) (Medium)
  - [1186. Maximum Subarray Sum with One Deletion](https://leetcode.com/problems/maximum-subarray-sum-with-one-deletion/) (Medium)
  - [2261. K Divisible Elements Subarrays](https://leetcode.com/problems/k-divisible-elements-subarrays/) (Medium)
