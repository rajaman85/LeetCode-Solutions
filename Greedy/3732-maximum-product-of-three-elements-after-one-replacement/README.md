## A. Problem Overview

| Field | Details |
| :--- | :--- |
| **Problem Number** | 3732 |
| **Title** | Maximum Product of Three Elements After One Replacement |
| **Difficulty** | Medium |
| **Topics & Patterns** | Array, Math, Greedy, Sorting |
| **LeetCode URL** | [Maximum Product of Three Elements After One Replacement](https://leetcode.com/problems/maximum-product-of-three-elements-after-one-replacement/) |
| **C++ Solution** | [3732-maximum-product-of-three-elements-after-one-replacement.cpp](./3732-maximum-product-of-three-elements-after-one-replacement.cpp) |

## B. Understand the Problem

- **What is given?** An integer array `nums` of length at least `3`, where elements lie in `[-10^(5), 10^(5)]`.
- **What to find?** The **maximum possible product of any 3 elements at distinct indices** after replacing **exactly one** element in `nums` with any integer in `[-10^(5), 10^(5)]`.
- **Conditions:**
  - You must perform **exactly one** replacement (and the replacement value can be positive, negative, or zero within `[-10^(5), 10^(5)]`).
  - The 3 chosen elements must be at **distinct indices**.
- **Expected output:** The maximum achievable product (returned as `long long` in C++ since products can reach `10^(15)`).

## C. Examples

Official examples from LeetCode:

**Example 1:**

```
Input: nums = [-5,7,0]

Output: 3500000

Explanation:

Replacing 0 with -10^(5) gives the array [-5, 7, -10^(5)], which has a product (-5) * 7 * (-10^(5)) = 3500000. The maximum product is 3500000.
```

**Example 2:**

```
Input: nums = [-4,-2,-1,-3]

Output: 1200000

Explanation:

Two ways to achieve the maximum product include:

- [-4, -2, -3] → replace -2 with 10^(5) → product = (-4) * 10^(5) * (-3) = 1200000.

- [-4, -1, -3] → replace -1 with 10^(5) → product = (-4) * 10^(5) * (-3) = 1200000.

The maximum product is 1200000.
```

**Example 3:**

```
Input: nums = [0,10,0]

Output: 0

Explanation:

There is no way to replace an element with another integer and not have a 0 in the array. Hence, the product of all three elements will always be 0, and the maximum product is 0.
```

**Constraints:**

- `3 <= nums.length <= 10^(5)`
- `-10^(5) <= nums[i] <= 10^(5)`

## D. Brute Force Approach

1. Try replacing every index `r` with both extreme values `+10^(5)` and `-10^(5)`.
2. For each modified array, check all triples `(i, j, k)` with distinct indices (or sort the array to grab max positive/negative extremes) and compute the maximum product.
3. **Complexity:** Checking all triples is `O(n^3)` per replacement (`O(n^4)` total). Even checking sorted arrays per replacement takes `O(n^2 log n)` time.
4. **Why optimization is needed:** With `n <= 10^5`, we need a direct `O(n)` greedy observation.

## E. Optimized Approach

- **Main observation (signs don't restrict us!):**
  Because we are allowed to replace **one** element with **either `+10^(5)` or `-10^(5)`**, we can **always force the sign of the 3-element product to be non-negative**:
  - Pick **any two** untouched elements `a` and `b` from distinct indices.
  - Since `nums.length >= 3`, there is always at least one **third** distinct index `c` to replace!
  - If `a * b >= 0`, replace `c` with **`+10^(5)`** -> product = `|a| * |b| * 10^(5)`.
  - If `a * b < 0`, replace `c` with **`-10^(5)`** -> product = `|a| * |b| * 10^(5)`.
- **Greedy conclusion:** No matter what signs exist in `nums`, the maximum achievable product is **always**:
  `max(|a| * |b|) * 100000`
  where `first` and `second` are the **two largest absolute values** in `nums`!
- **Edge case (multiple zeros, e.g. `[0, 10, 0]`):** `first = 10`, `second = 0` -> product is `0`, which is exact because any pair of untouched elements includes at least one `0`.
- **Single-pass tracking:** Scan `nums` once, compute `val = abs((long long)x)`, and maintain `first >= second`.
- **Why `>=` matters when updating `first`:** If `val == first` (e.g., `nums = [-5, 5, 1]`), using `if (val >= first)` ensures `second` gets updated to `first` (so `first = 5, second = 5` instead of dropping the duplicate `5`!).
- **Beginner intuition:** Your wildcard replacement lets you both multiply by `100,000` *and* pick whichever `+` or `-` sign makes the answer positive. So just grab the two biggest numbers by size (ignoring minus signs) and multiply by `100,000`.

## F. Step-by-Step Dry Run

**Trace 1 — Example 1: `nums = [-5, 7, 0]`**

| `x` | `val = \|x\|` | Comparison | `first` | `second` |
| :---: | :---: | :--- | :---: | :---: |
| Init | — | — | `0` | `0` |
| `-5` | `5` | `5 >= 0` -> shift `first` to `second` | `5` | `0` |
| `7` | `7` | `7 >= 5` -> shift `first` to `second` | `7` | `5` |
| `0` | `0` | Neither branch taken | `7` | `5` |

Result: `7 * 5 * 100000 =` **`3500000`**.

**Trace 2 — Example 2: `nums = [-4, -2, -1, -3]`**

| `x` | `val = \|x\|` | Comparison | `first` | `second` |
| :---: | :---: | :--- | :---: | :---: |
| `-4` | `4` | `4 >= 0` | `4` | `0` |
| `-2` | `2` | `2 > 0` | `4` | `2` |
| `-1` | `1` | Neither | `4` | `2` |
| `-3` | `3` | `3 > 2` | `4` | `3` |

Result: `4 * 3 * 100000 =` **`1200000`**.

**Trace 3 — Example 3: `nums = [0, 10, 0]`**
- After scanning all elements: `first = 10`, `second = 0`.
- Result: `10 * 0 * 100000 =` **`0`**.

## G. Visual Explanation

```mermaid
flowchart TD
    A["Init: first = 0, second = 0 (long long)"] --> B["For each x in nums"]
    B --> C["val = abs((long long)x)"]
    C --> D{"val >= first?"}
    D -- "Yes" --> E["second = first, first = val"]
    D -- "No" --> F{"val > second?"}
    F -- "Yes" --> G["second = val"]
    F -- "No" --> H["Keep first and second"]
    E --> I["Next x"]
    G --> I
    H --> I
    I --> J{"More elements?"}
    J -- "Yes" --> B
    J -- "No" --> K["Return first * second * 100000"]
```

Choosing `+10^(5)` or `-10^(5)` for the third element cancels any negative sign from the pair `(a, b)`, reducing the entire problem to tracking the top two absolute values.

## H. C++ Solution

```cpp
/*
 * Problem: 3732. Maximum Product of Three Elements After One Replacement
 * Difficulty: Medium
 * Primary Topic: Greedy
 * Approach: Track two largest absolute values and multiply by 100000
 * Time Complexity: O(n)
 * Space Complexity: O(1)
 * Link: https://leetcode.com/problems/maximum-product-of-three-elements-after-one-replacement/
 */

class Solution {
public:
    long long maxProduct(vector<int>& nums) {
        long long first = 0, second = 0;

        for (int x : nums) {
            long long val = abs((long long)x);

            if (val >= first) {
                second = first;
                first = val;
            }
            else if (val > second) {
                second = val;
            }
        }

        return first * second * 100000;
    }
};
```

**Line-by-line breakdown:**

- `long long first = 0, second = 0;`: Stores the two largest absolute values; `long long` prevents overflow when multiplying up to `10^5 * 10^5 * 10^5 = 10^15`.
- `long long val = abs((long long)x);`: Safely casts before taking `abs` (avoids `abs(INT_MIN)` UB in general practice).
- `if (val >= first) { second = first; first = val; }`: Updates both variables when a new maximum (or tie!) is found.
- `else if (val > second) { second = val; }`: Updates `second` if `val` falls strictly between `second` and `first`.
- `return first * second * 100000;`: Because `first` and `second` are `long long`, the entire multiplication is performed in 64-bit arithmetic. (Note: the problem statement says "return an integer", while the exact LeetCode C++ signature uses `long long` because answers reach `10^(15)`.)

## I. Complexity Analysis

- **Time Complexity: `O(n)`**
  A single linear pass through `nums` finds the two largest absolute values without sorting.
- **Space Complexity: `O(1)`**
  Only three `long long` variables (`first`, `second`, `val`) are used.

## J. Key Learnings

- **Main DSA concept:** Greedy extreme selection using sign flexibility.
- **Key observation:** Being able to replace one element with either `+M` or `-M` eliminates sign headaches completely — the best answer only depends on the two largest magnitudes `|a|` and `|b|`.
- **Common mistakes:**
  - Returning `int` or multiplying `int * int * int` and overflowing 32-bit signed integers (max answer is `10^(15)`!).
  - Using `val > first` instead of `val >= first`, which fails on ties like `[5, 5, 1]` (`second` would stay `1` instead of `5`).
  - Sorting the entire array and forgetting negative values can have the largest magnitudes (e.g., `[-100000, -100000, 1]`).
- **When to reuse this pattern:** Product-maximization problems where one wildcard choice lets you control the sign.
- **Similar problems:**
  - [Maximum Product of Three Numbers](https://leetcode.com/problems/maximum-product-of-three-numbers/) (Easy)
