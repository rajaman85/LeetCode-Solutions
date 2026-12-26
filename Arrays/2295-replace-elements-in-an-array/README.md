## A. Problem Overview

- **Problem:** 2295. Replace Elements in an Array
- **Difficulty:** Medium
- **Topics & Patterns:** Array, Hash Table, Simulation
- **LeetCode URL:** [Replace Elements in an Array](https://leetcode.com/problems/replace-elements-in-an-array/)
- **Solution File:** [2295-replace-elements-in-an-array.cpp](./2295-replace-elements-in-an-array.cpp)

## B. Understand the Problem

- **What is given?**
  - A 0-indexed array `nums` containing `n` **distinct** positive integers.
  - A list of `m` operations, where `operations[i] = [oldVal, newVal]` means "find `oldVal` in `nums` and replace it with `newVal`."
- **What do we need to find?** The final state of `nums` after applying all `m` operations in order.
- **Conditions:**
  - During every operation, `operations[i][0]` is guaranteed to currently exist in `nums`.
  - During every operation, `operations[i][1]` is guaranteed **not** to currently exist in `nums`.
  - Therefore, all elements in `nums` remain distinct after every single step!
- **Expected output:** The modified `vector<int>` after all operations complete.

## C. Examples

### Example 1

```
Input: nums = [1,2,4,6], operations = [[1,3],[4,7],[6,1]]
Output: [3,2,7,1]
Explanation: We perform the following operations on nums:
- Replace the number 1 with 3. nums becomes [3,2,4,6].
- Replace the number 4 with 7. nums becomes [3,2,7,6].
- Replace the number 6 with 1. nums becomes [3,2,7,1].
We return the final array [3,2,7,1].
```

### Example 2

```
Input: nums = [1,2], operations = [[1,3],[2,1],[3,2]]
Output: [2,1]
Explanation: We perform the following operations to nums:
- Replace the number 1 with 3. nums becomes [3,2].
- Replace the number 2 with 1. nums becomes [3,1].
- Replace the number 3 with 2. nums becomes [2,1].
We return the array [2,1].
```

### Constraints

- `n == nums.length`
- `m == operations.length`
- `1 <= n, m <= 10^(5)`
- All the values of `nums` are distinct.
- `operations[i].length == 2`
- `1 <= nums[i], operations[i][0], operations[i][1] <= 10^(6)`
- `operations[i][0]` will exist in `nums` when applying the `i^(th)` operation.
- `operations[i][1]` will not exist in `nums` when applying the `i^(th)` operation.

## D. Brute Force Approach

For each operation `[oldVal, newVal]`, linearly scan `nums` to locate `oldVal`, then overwrite that element with `newVal`.

- **Time Complexity:** `O(n * m)` — up to `10^{10}` iterations for `n = m = 10^5`, which times out.
- **Space Complexity:** `O(1)`.
- **Why optimize?** Almost all work is spent searching for where `oldVal` lives. A direct value-to-index lookup turns each search from `O(n)` into `O(1)` average time.

## E. Optimized Approach

- **Main observation:** Because every element in `nums` is guaranteed to remain **distinct** at every moment, each value maps to **exactly one** index.
- **Data structure:** An `unordered_map<int, int> mp` mapping `value -> index in nums`.
- **Algorithm:**
  1. Populate `mp[nums[i]] = i` for all initial elements.
  2. For each operation `[oldVal, newVal]`:
     - Look up `idx = mp[oldVal]`.
     - Update `nums[idx] = newVal`.
     - Erase `oldVal` from `mp` and insert `mp[newVal] = idx`.
  3. Return `nums`.
- **Why it works:** Even if a previously removed value is re-inserted later (like `1` in Example 1 and Example 2), erasing `oldVal` and setting `mp[newVal] = idx` keeps the map 100% consistent with `nums`.
- **Beginner intuition:** Maintain an up-to-date "phonebook" that immediately tells you which slot holds any number, and update the phonebook entry whenever a number gets renamed.
- **Alternative:** Since all values lie in `[1, 10^6]`, a flat `vector<int> pos(1000001, -1)` avoids hashing overhead and guarantees strict worst-case `O(n + m)` query time (at the cost of ~4 MB fixed memory).

## F. Step-by-Step Dry Run

Input: `nums = [1, 2]`, `operations = [[1, 3], [2, 1], [3, 2]]`

Initial map: `mp = {1: 0, 2: 1}`

| Operation `[oldVal, newVal]` | Lookup `idx = mp[oldVal]` | Update `nums[idx]` | Updated `mp` | `nums` state |
| --- | --- | --- | --- | --- |
| `[1, 3]` | `0` | `nums[0] = 3` | `{2: 1, 3: 0}` | `[3, 2]` |
| `[2, 1]` | `1` | `nums[1] = 1` | `{3: 0, 1: 1}` | `[3, 1]` |
| `[3, 2]` | `0` | `nums[0] = 2` | `{1: 1, 2: 0}` | `[2, 1]` |

Notice how `1` is removed in step 1 and safely re-added at index `1` in step 2, and `2` is removed in step 2 and re-added at index `0` in step 3.

Final result: **`[2, 1]`**.

## G. Visual Explanation

```mermaid
flowchart LR
    A["Build mp[nums[i]] = i"] --> B["Next op: (oldVal, newVal)"]
    B --> C["idx = mp[oldVal]"]
    C --> D["nums[idx] = newVal"]
    D --> E["mp.erase(oldVal), mp[newVal] = idx"]
    E --> F{"More operations?"}
    F -- Yes --> B
    F -- No --> G["Return nums"]
```

The hash map acts as an inverse array: instead of scanning `nums` to find `oldVal`, we jump straight to `idx`, update `nums[idx]`, and re-key the map entry from `oldVal` to `newVal`.

## H. C++ Solution

```cpp
/*
 * Problem: 2295. Replace Elements in an Array
 * Difficulty: Medium
 * Primary Topic: Arrays
 * Approach: Maintain value-to-index map while applying operations
 * Time Complexity: O(n + q)
 * Space Complexity: O(n)
 * Link: https://leetcode.com/problems/replace-elements-in-an-array/
 */

class Solution {
public:
    vector<int> arrayChange(vector<int>& nums, vector<vector<int>>& operations) {
        unordered_map<int, int> mp;

        for (int i = 0; i < nums.size(); i++) {
            mp[nums[i]] = i;
        }

        for (auto &op : operations) {
            int oldVal = op[0];
            int newVal = op[1];

            int idx = mp[oldVal];

            nums[idx] = newVal;

            mp.erase(oldVal);
            mp[newVal] = idx;
        }

        return nums;
    }
};
```

### Key Code Breakdown

- **Initial index map:** Stores every unique value's position once in `O(n)` average time.
- **In-place simulation:** Uses `auto &op` to avoid copying each 2-element operation vector. Erasing `oldVal` keeps the map bounded at exactly `n` entries instead of growing to `n + m` stale keys!
- **Caveats to note:**
  - `unordered_map` gives `O(1)` *average* lookup/insert/erase, though adversarial hash collisions can degrade worst-case performance in C++.
  - `nums` is modified in place (standard on LeetCode).

## I. Complexity Analysis

- **Time Complexity:** `O(n + m)` average case (where `m = operations.size()`, written as `q` in the file header).
  - Building `mp` takes `O(n)` average time.
  - Each of the `m` operations performs one lookup, one erase, and one insert in `O(1)` average time.
  - *Worst-case caveat:* `unordered_map` can theoretically degrade under hash collisions; a direct lookup array of size `10^6 + 1` avoids that if strict worst-case bounds are required.
- **Space Complexity:** `O(n)`
  - Because `oldVal` is erased every time `newVal` is inserted, `mp` always holds exactly `n` active entries.

## J. Key Learnings

- **Main DSA concept:** Hash Table as a dynamic value-to-index inverse mapping.
- **Key observation:** The "distinct elements" guarantee lets a simple 1-to-1 map replace repeated linear searches — and deleting old keys keeps memory strictly `O(n)`.
- **Common mistakes:**
  - Forgetting to update `mp[newVal] = idx` (breaks chained replacements like `1 -> 3 -> 2` in Example 2).
  - Leaving stale keys in `mp` (not strictly wrong here since `newVal` isn't currently present, *but* it wastes extra memory up to `O(n + m)`).
  - Trying to apply operations in reverse without tracking chains.
- **When to reuse this pattern:** Supporting dynamic value lookups, renames, or swaps on an array of distinct elements.
- **Similar problems:**
  - [448. Find All Numbers Disappeared in an Array](https://leetcode.com/problems/find-all-numbers-disappeared-in-an-array/) (Easy)
  - [2554. Maximum Number of Integers to Choose From a Range I](https://leetcode.com/problems/maximum-number-of-integers-to-choose-from-a-range-i/) (Medium)
  - [2557. Maximum Number of Integers to Choose From a Range II](https://leetcode.com/problems/maximum-number-of-integers-to-choose-from-a-range-ii/) (Medium)
