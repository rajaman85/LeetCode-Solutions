# 4. Median of Two Sorted Arrays

## A. Problem Overview

| Field | Value |
| :--- | :--- |
| **Problem Number** | 4 |
| **Title** | Median of Two Sorted Arrays |
| **Difficulty** | Hard |
| **Topics & Patterns** | Array, Binary Search, Divide and Conquer |
| **LeetCode URL** | https://leetcode.com/problems/median-of-two-sorted-arrays/ |
| **C++ Solution** | [`0004-median-of-two-sorted-arrays.cpp`](./0004-median-of-two-sorted-arrays.cpp) |

## B. Understand the Problem

- **What is given?** Two sorted integer arrays `nums1` (length `m`) and `nums2` (length `n`). Either array may be empty, though their combined length is at least `1`.
- **What do we need to find?** The **median** of all `m + n` elements if they were combined into a single sorted sequence.
- **Conditions:**
  - If total length `N = m + n` is **odd**, the median is the single middle element at index `N / 2`.
  - If `N` is **even**, the median is the average of the two middle elements at indices `N / 2 - 1` and `N / 2`.
  - The problem statement asks for `O(log (m+n))` overall runtime complexity.
- **Expected output:** A floating-point `double` representing the median.

## C. Examples

**Example 1:**
```text
Input: nums1 = [1,3], nums2 = [2]
Output: 2.00000
Explanation: merged array = [1,2,3] and median is 2.
```

**Example 2:**
```text
Input: nums1 = [1,2], nums2 = [3,4]
Output: 2.50000
Explanation: merged array = [1,2,3,4] and median is (2 + 3) / 2 = 2.5.
```

**Constraints:**
- `nums1.length == m`
- `nums2.length == n`
- `0 <= m <= 1000`
- `0 <= n <= 1000`
- `1 <= m + n <= 2000`
- `-10^(6) <= nums1[i], nums2[i] <= 10^(6)`

## D. Brute Force Approach

The simplest baseline concatenates both arrays into a new array and sorts it from scratch:

1. Copy all elements of `nums1` and `nums2` into a vector `s`.
2. Sort `s` using `std::sort`.
3. Return `s[n / 2]` if `n` is odd, or `(s[n / 2 - 1] + s[n / 2]) / 2.0` if `n` is even.

- **Time Complexity:** `O((m + n) log (m + n))` — sorting ignores the fact that both inputs are already sorted.
- **Space Complexity:** `O(m + n)` — stores the combined vector.
- **Why optimization is needed:** Since `nums1` and `nums2` are already sorted, paying an extra `log(m + n)` factor to re-sort them is unnecessary work.

## E. Optimized Approach

> **Honest Note on the Submitted Solution:** The saved C++ solution in [`0004-median-of-two-sorted-arrays.cpp`](./0004-median-of-two-sorted-arrays.cpp) uses **`std::merge`**, running in **`O(m + n)` time and `O(m + n)` space**. It passes LeetCode because `m + n <= 2000`, though it does **not** meet the problem's stated `O(log (m + n))` time goal.

### What the Submitted Code Does (`std::merge`)
- **Main observation:** Merging two already-sorted arrays takes linear time using two advancing pointers, which STL's `std::merge` provides directly.
- **Data structure:** A pre-reserved vector `s` of size `m + n`.
- **Why it works:** `std::merge` outputs all elements in sorted order into `s`, making the median a direct `O(1)` index lookup at `n / 2` (and `n / 2 - 1` when `n` is even).

### The Textbook Optimal Alternative (`O(log(min(m, n)))` Binary Search)
To achieve the true `O(log (m + n))` complexity with `O(1)` extra space:
- Always binary search on the **smaller** array (`nums1` after swapping if `m > n`).
- Choose a partition cut `i` in `nums1` and set `j = (m + n + 1) / 2 - i` in `nums2` so the left half holds exactly half the elements (plus 1 when total length is odd).
- A cut is valid when `nums1[i - 1] <= nums2[j]` and `nums2[j - 1] <= nums1[i]` (using `-∞` and `+∞` sentinels at boundaries).
- Once valid, the median comes straight from `max(left1, left2)` (odd) or `(max(left1, left2) + min(right1, right2)) / 2.0` (even).

## F. Step-by-Step Dry Run

Tracing the **submitted `std::merge` solution** on Example 2: `nums1 = [1, 2]`, `nums2 = [3, 4]`:

| Step | Action | `nums1` remaining | `nums2` remaining | Merged vector `s` |
| :---: | :--- | :--- | :--- | :--- |
| 1 | `s.reserve(4)` | `[1, 2]` | `[3, 4]` | `[]` |
| 2 | Compare `1` vs `3` -> take `1` | `[2]` | `[3, 4]` | `[1]` |
| 3 | Compare `2` vs `3` -> take `2` | `[]` | `[3, 4]` | `[1, 2]` |
| 4 | `nums1` exhausted -> append `3, 4` | `[]` | `[]` | `[1, 2, 3, 4]` |
| 5 | `n = 4` (even): `(s[2] + s[1]) / 2.0` | — | — | `(3 + 2) / 2.0 = 2.5` |

On Example 1 (`nums1 = [1, 3]`, `nums2 = [2]`): `s` becomes `[1, 2, 3]`, `n = 3` (odd), so it returns `s[3 / 2] = s[1] = 2.0`.

## G. Visual Explanation

```mermaid
flowchart LR
    A["nums1 (sorted, size m)"] --> M["std::merge"]
    B["nums2 (sorted, size n)"] --> M
    M --> C["Merged vector s (size n = m + n)"]
    C --> D{"n % 2 == 1?"}
    D -- Yes --> E["Return s[n / 2]"]
    D -- No --> F["Return (s[n / 2] + s[n / 2 - 1]) / 2.0"]
```

`std::merge` combines both sorted ranges in one linear pass into `s`, after which a simple parity check on `s.size()` picks either the single middle element or the floating-point mean of the two middle elements.

## H. C++ Solution

```cpp
/*
 * Problem: 4. Median of Two Sorted Arrays
 * Difficulty: Hard
 * Primary Topic: Arrays
 * Approach: Merge both sorted arrays with std::merge and pick the median
 * Time Complexity: O(m + n)
 * Space Complexity: O(m + n)
 * Link: https://leetcode.com/problems/median-of-two-sorted-arrays/
 */

class Solution {
public:
    double findMedianSortedArrays(vector<int>& nums1, vector<int>& nums2) {
        vector<int> s;
        s.reserve(nums1.size()+nums2.size());
        merge(nums1.begin(),nums1.end(),nums2.begin(),nums2.end(),back_inserter(s));
        double x;
        int n=s.size();

        if(n%2==1){
            x=s[n/2];
            return x;
        }
        else{
            x=double(s[n/2]+s[n/2-1])/double(2);
            return x;
        }
    }
};
```

**Line-by-line walkthrough:**
- `s.reserve(nums1.size() + nums2.size());` pre-allocates the exact capacity so `back_inserter(s)` never triggers vector reallocations during the merge.
- `merge(..., back_inserter(s));` runs the standard two-pointer merge of two sorted ranges into `s`.
- `int n = s.size();` stores total merged length (guaranteed `>= 1` by constraints).
- `if (n % 2 == 1)` returns the exact middle element `s[n / 2]` converted to `double`.
- `else` casts the sum `s[n / 2] + s[n / 2 - 1]` to `double` before dividing by `double(2)` to avoid integer truncation (for instance, `5 / 2` becoming `2` instead of `2.5`).
  - Note: With `-10^6 <= nums[i] <= 10^6`, `s[n/2] + s[n/2-1]` cannot overflow `int`.

## I. Complexity Analysis

For the **submitted solution** (`0004-median-of-two-sorted-arrays.cpp`):

- **Time Complexity:** `O(m + n)`
  - `std::merge` visits every element of `nums1` and `nums2` exactly once.
- **Space Complexity:** `O(m + n)`
  - Vector `s` stores all `m + n` merged elements.

*(Note: A two-pointer scan without storing `s` reduces space to `O(1)` while staying `O(m + n)` time; binary search on partitions achieves the official target of `O(log(min(m, n)))` time and `O(1)` space.)*

## J. Key Learnings

- **Main DSA concept:** Merging sorted sequences (submitted code) vs. **binary search on partition cuts** (optimal solution).
- **Key observation:** In the optimal approach, you do not actually need the merged array — you only need to split the combined elements into a valid left half and right half.
- **Common mistakes:**
  - Integer division bug: writing `(s[n/2] + s[n/2-1]) / 2` instead of dividing by `2.0`.
  - Forgetting that one of `nums1` or `nums2` can be empty (`m = 0` or `n = 0`).
  - In binary search, forgetting to swap so you search the shorter array (which can make `j` go negative or out of bounds).
- **When to reuse this pattern:** Use `std::merge` when linear time is fast enough and simplicity is valued; use partition binary search when finding the k-th element or median across sorted arrays under logarithmic constraints.
- **Similar problems:**
  - [Median of a Row Wise Sorted Matrix](https://leetcode.com/problems/median-of-a-row-wise-sorted-matrix/) (Medium)
