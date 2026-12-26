# 217. Contains Duplicate

## A. Problem Overview

| Field | Value |
| :--- | :--- |
| **Problem Number** | 217 |
| **Title** | Contains Duplicate |
| **Difficulty** | Easy |
| **Topics & Patterns** | Array, Hash Table, Sorting |
| **LeetCode URL** | https://leetcode.com/problems/contains-duplicate/ |
| **C++ Solution** | [`0217-contains-duplicate.cpp`](./0217-contains-duplicate.cpp) |

## B. Understand the Problem

- **What is given?** An integer array `nums`.
- **What do we need to find?** Whether **any** value appears **at least twice** in `nums`.
- **Conditions:**
  - Return `true` as soon as a repeated element exists.
  - Return `false` if every element is strictly distinct.
- **Expected output:** A boolean (`true` or `false`).

## C. Examples

**Example 1:**
```text
Input: nums = [1,2,3,1]
Output: true
Explanation:
The element 1 occurs at the indices 0 and 3.
```

**Example 2:**
```text
Input: nums = [1,2,3,4]
Output: false
Explanation:
All elements are distinct.
```

**Example 3:**
```text
Input: nums = [1,1,1,3,3,4,3,2,4,2]
Output: true
```

**Constraints:**
- `1 <= nums.length <= 10^(5)`
- `-10^(9) <= nums[i] <= 10^(9)`

## D. Brute Force Approach

Compare every pair `(i, j)` with `i < j`:

1. Loop `i` from `0` to `n - 2`.
2. Loop `j` from `i + 1` to `n - 1`.
3. If `nums[i] == nums[j]`, return `true`.
4. Return `false` after all pairs are checked.

*(Sorting first reduces this to `O(n log n)` time by checking only adjacent neighbors `nums[i] == nums[i - 1]`, at the cost of mutating `nums`.)*

- **Time Complexity:** `O(n^2)` (nested loop) or `O(n log n)` (sorting).
- **Space Complexity:** `O(1)`.
- **Why optimization is needed:** For `n = 10^5`, `O(n^2)` performs up to `~5 * 10^9` comparisons and will Time Limit Exceed (TLE).

## E. Optimized Approach

- **Main observation:** We only need fast membership queries ("have I seen this exact number before?") as we scan left to right.
- **Data structure:** `unordered_set<int> s` stores every distinct element seen so far.
- **Why it works:** For each `num` in `nums`:
  - Check `s.count(num)`. If present, we found a duplicate — return `true` immediately (early exit).
  - Otherwise, insert `num` into `s`.
  - If the loop completes without hitting a match, all elements are distinct — return `false`.
- **Beginner intuition:** Think of checking guests into an event by keeping a clipboard of names already inside. The moment someone gives a name already on the clipboard, you immediately catch the duplicate without finishing the line.
- **Tradeoff:** Trades `O(n)` extra memory for `O(n)` average runtime without modifying the input array.

## F. Step-by-Step Dry Run

Tracing **Example 1**: `nums = [1, 2, 3, 1]`:

| Step | `num` | `s` Before | `s.count(num)` | Action | `s` After |
| :---: | :---: | :--- | :---: | :--- | :--- |
| 1 | `1` | `{}` | `0` | Insert `1` | `{1}` |
| 2 | `2` | `{1}` | `0` | Insert `2` | `{1, 2}` |
| 3 | `3` | `{1, 2}` | `0` | Insert `3` | `{1, 2, 3}` |
| 4 | `1` | `{1, 2, 3}` | `1` | Duplicate found! Return **`true`** | — |

On **Example 2** (`nums = [1, 2, 3, 4]`): none of the four lookups find a match, so after inserting all four elements the function returns **`false`**.

## G. Visual Explanation

```mermaid
flowchart TD
    A["Start: empty unordered_set s"] --> B["Next num in nums"]
    B --> C{"s.count(num) > 0?"}
    C -- Yes --> D["Return true (duplicate found)"]
    C -- No --> E["s.insert(num)"]
    E --> F{"More elements?"}
    F -- Yes --> B
    F -- No --> G["Return false (all distinct)"]
```

The early exit returns `true` on the very first repeat instead of scanning the entire array unnecessarily.

## H. C++ Solution

```cpp
/*
 * Problem: 217. Contains Duplicate
 * Difficulty: Easy
 * Primary Topic: Arrays
 * Approach: Track seen elements using unordered_set
 * Time Complexity: O(n)
 * Space Complexity: O(n)
 * Link: https://leetcode.com/problems/contains-duplicate/
 */

class Solution {
public:
    bool containsDuplicate(vector<int>& nums) {
        unordered_set<int> s;

        for (int num : nums) {
            if (s.count(num))
                return true;

            s.insert(num);
        }

        return false;
    }
};
```

**Line-by-line walkthrough:**
- `unordered_set<int> s;` creates a hash set for `O(1)` average lookup and insertion.
- `for (int num : nums)` iterates over every element in a single pass.
- `if (s.count(num)) return true;` checks membership before inserting and exits early on the first duplicate.
- `s.insert(num);` records `num` as seen. *(Minor optimization: `if (!s.insert(num).second) return true;` avoids hashing `num` twice!)*
- `return false;` runs only if every element was unique.

## I. Complexity Analysis

- **Time Complexity:** `O(n)` average
  - Each of the `n` iterations does one hash lookup and at most one hash insertion, both `O(1)` on average.
  - *(Worst-case caveat: `std::unordered_set` can degrade to `O(n^2)` under adversarial hash collisions, though it is `O(n)` on typical inputs. Sorting avoids worst-case quadratic behavior in `O(n log n)` guaranteed time.)*
- **Space Complexity:** `O(n)`
  - When all elements are distinct, `s` stores all `n` elements.

## J. Key Learnings

- **Main DSA concept:** **Hash Set** for `O(1)` average-time seen-element tracking and early exit.
- **Key observation:** Inserting the whole array into a set and comparing `s.size() < nums.size()` also works, **but** checking inside the loop exits early on the first duplicate and saves both time and memory.
- **Common mistakes:**
  - Using `std::set` instead of `std::unordered_set`, unintentionally raising average time to `O(n log n)`.
  - Checking for duplicates with a nested loop and hitting TLE on `n = 10^5`.
- **When to reuse this pattern:** Whenever you need to detect repeats, cycles, or previously visited states in linear average time.
- **Similar problems:**
  - [Contains Duplicate II](https://leetcode.com/problems/contains-duplicate-ii/) (Easy)
  - [Contains Duplicate III](https://leetcode.com/problems/contains-duplicate-iii/) (Hard)
  - [Make Array Zero by Subtracting Equal Amounts](https://leetcode.com/problems/make-array-zero-by-subtracting-equal-amounts/) (Easy)
  - [Find Valid Pair of Adjacent Digits in String](https://leetcode.com/problems/find-valid-pair-of-adjacent-digits-in-string/) (Easy)
