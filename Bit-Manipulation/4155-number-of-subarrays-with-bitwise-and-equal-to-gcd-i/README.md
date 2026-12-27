# 4155. Number of Subarrays With Bitwise AND Equal to GCD I

## A. Problem Overview

- **Problem:** 4155. Number of Subarrays With Bitwise AND Equal to GCD I
- **Difficulty:** Medium
- **Topics / Patterns:** Bit Manipulation, Math (GCD), Prefix/Suffix State Compression
- **Language:** Python3
- **LeetCode Link:** [https://leetcode.com/problems/number-of-subarrays-with-bitwise-and-equal-to-gcd-i/](https://leetcode.com/problems/number-of-subarrays-with-bitwise-and-equal-to-gcd-i/)
- **Solution File:** [4155-number-of-subarrays-with-bitwise-and-equal-to-gcd-i.py](./4155-number-of-subarrays-with-bitwise-and-equal-to-gcd-i.py)

## B. Understand the Problem

Given an integer array `nums` (`1 <= n <= 10^5`, `1 <= nums[i] <= 10^9`), count how many non-empty contiguous subarrays have:
`bitwise_AND(subarray) == GCD(subarray)`.

## C. Examples

- **Example 1:** `nums = [2, 6, 3]` → **`4`** (`[2]`, `[6]`, `[3]`, `[2, 6]`).
- **Example 2:** `nums = [1, 3, 7]` → **`5`** (`[1]`, `[3]`, `[7]`, `[1, 3]`, `[1, 3, 7]`).
- **Example 3:** `nums = [4, 4, 4]` → **`6`** (all `6` subarrays equal `4`).

## D. Brute Force Approach

Checking all `O(n^2)` subarrays times out when `n = 10^5`.

## E. Optimized Approach

**Key observation (logarithmic distinct states):**
As you extend a subarray leftward from right endpoint `r`:
- Its **bitwise AND** can only **lose set bits** → at most `~30` distinct values.
- Its **GCD** can only **drop by at least a factor of 2** → at most `~30` distinct values.
- Therefore, there are at most `~60` distinct `(and_val, gcd_val)` pairs ending at any index `r`!

Compress consecutive equal `(and_val, gcd_val)` pairs into tuples `(a, g, count)`. At each new element `x`, extend every state from `prev`, merge adjacent duplicates in `curr`, and add `count` to `ans` whenever `a == g`.

*(Note: in Python3 on LeetCode, `math.gcd` is available in scope — when running standalone, add `from math import gcd`.)*

## F. Step-by-Step Dry Run

`nums = [2, 6, 3]`:

| `x` | `curr` States `(AND, GCD, count)` | Matches (`a == g`) | Total `ans` |
| :---: | :--- | :---: | :---: |
| `2` | `[(2, 2, 1)]` | `+1` | `1` |
| `6` | `[(6, 6, 1), (2, 2, 1)]` (`2&6=2, gcd(2,6)=2`) | `+2` | `3` |
| `3` | `[(3, 3, 1), (2, 3, 1), (2, 1, 1)]` | `+1` (`(3,3)`) | **`4`** |

## G. Visual Explanation

```mermaid
flowchart TD
    A["Process element x"] --> B["Start curr = [(x, x, 1)]"]
    B --> C["For each (a, g, cnt) in prev"]
    C --> D["na = a & x, ng = gcd(g, x)"]
    D --> E{"Matches curr.back()?"}
    E -- Yes --> F["Add cnt to curr.back()"]
    E -- No --> G["Append (na, ng, cnt)"]
    F --> H["Sum cnt where a == g"]
    G --> H
    H --> I["prev = curr"]
```

## H. Python3 Solution

```python
class Solution:
    def countSubarrays(self, nums: list[int]) -> int:
        ans=0;
        prev=[]

        for x in nums:
            curr=[(x,x,1)]
            for a,g,cnt in prev:
                na= a&x
                ng=gcd(g,x)
                if curr[-1][0]== na and curr[-1][1]==ng:
                    curr[-1]=(na,ng,curr[-1][2]+cnt)
                else:
                    curr.append((na,ng,cnt))

            for a,g,cnt in curr:
                if a==g:
                    ans+=cnt
            prev=curr
        return ans
```

## I. Complexity Analysis

- **Time Complexity:** `O(n log M)` (`M = max(nums) <= 10^9`, since `prev` has at most `~60` compressed runs; note GCD itself adds a tiny factor inside transitions).
- **Space Complexity:** `O(log M)` — only stores the compressed runs ending at the previous index.

## J. Key Learnings

- **Main Concept:** **Monotonic operation run compression** (works for bitwise AND, bitwise OR, and GCD).
- **Common Mistake:** Using a dictionary without checking order (merging only adjacent runs matches the `O(log M)` run structure directly — in Part II [`4156`](../4156-number-of-subarrays-with-bitwise-and-equal-to-gcd-ii/README.md) those runs become contiguous `[lo, hi]` index intervals!).
- **Next Problem:** [4156. Number of Subarrays With Bitwise AND Equal to GCD II](../4156-number-of-subarrays-with-bitwise-and-equal-to-gcd-ii/README.md).
