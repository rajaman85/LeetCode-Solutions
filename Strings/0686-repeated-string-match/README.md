# 686. Repeated String Match

## A. Problem Overview

- **Problem Number:** 686
- **Title:** Repeated String Match
- **Difficulty:** Medium
- **Topics & Patterns:** String, String Matching (KMP / Z-Algorithm / Boyer-Moore alternative)
- **LeetCode Link:** [Repeated String Match](https://leetcode.com/problems/repeated-string-match/)
- **C++ Solution:** [0686-repeated-string-match.cpp](./0686-repeated-string-match.cpp)

## B. Understand the Problem

- **What is given?** Two non-empty lowercase English strings `a` (length `n`) and `b` (length `m`), each between `1` and `10^4`.
- **What do we need to find?** The **minimum** number of times string `a` must be repeated (concatenated with itself) so that `b` appears as a contiguous substring inside the repeated string.
- **Important conditions:**
  - `a` repeated `1` time is `a`, `2` times is `a + a`, `3` times is `a + a + a`, etc.
  - Because `1 <= b.length`, repeating `0` times (`""`) can never contain `b`.
  - If no number of repetitions can ever contain `b` (for example, `b` contains a character absent from `a`, or orderings mismatch), return `-1`.
- **Expected output:** Return the minimum integer repeat count, or `-1` if impossible.

## C. Examples

### Example 1

```text
Input: a = "abcd", b = "cdabcdab"
Output: 3
Explanation: We return 3 because by repeating a three times "abcdabcdabcd", b is a substring of it.
```

### Example 2

```text
Input: a = "a", b = "aa"
Output: 2
```

### Constraints

- `1 <= a.length, b.length <= 10^4`
- `a` and `b` consist of lowercase English letters.

## D. Brute Force Approach

Repeatedly append `a` to a string `temp` and check `temp.find(b)` on every iteration. The tricky question is: **when do you stop and return `-1`?** Without a mathematical upper bound, you wouldn't know when to give up (or might append far more copies than necessary, wasting time and memory).

## E. Optimized Approach

- **Main observation (Tight Upper Bound):**
  - Let `k = ceil(|b| / |a|)` be the smallest number of copies of `a` such that `|temp| = k * |a| >= |b|`.
  - Clearly, fewer than `k` copies are too short to contain `b`.
  - Suppose `b` *can* appear inside some infinitely repeated string `a + a + a + ...`. Pick its starting index `start`. By periodicity, shifting `start` modulo `|a|` keeps the exact same substring! So there exists a match starting within the **first copy** of `a` (`0 <= start < |a|`).
  - That match ends at index `start + |b| <= (|a| - 1) + |b| <= (|a| - 1) + k * |a| < (k + 1) * |a|`.
  - Therefore, **`b` must appear within either `k` copies or `k + 1` copies of `a`**. Checking `k + 2` or more copies can **never** uncover a new match!
- **Algorithm:**
  1. Start with `temp = a`, `count = 1`.
  2. While `temp.size() < b.size()`, append `a` and increment `count` (reaches `k` copies).
  3. Check `temp.find(b) != string::npos`; if found, return `count`.
  4. Append one more `a`, increment `count` (now `k + 1` copies), and check again.
  5. If still not found, return `-1`.
- **Linear-time alternative:** The submitted code uses `std::string::find()` (simple and fast in practice, though potentially `O(n * m)` worst case depending on standard library implementation). Replacing `find()` with **KMP** or **Rabin-Karp** guarantees `O(n + m)` worst-case time.

## F. Step-by-Step Dry Run

Trace on **Example 1:** `a = "abcd"` (`n = 4`), `b = "cdabcdab"` (`m = 8`).

| Step | Action | `count` | `temp` | `temp.size()` | Comparison |
| --- | --- | --- | --- | --- | --- |
| 1 | Init | 1 | `"abcd"` | 4 | `4 < 8` -> keep appending |
| 2 | Append `a` | 2 | `"abcdabcd"` | 8 | `8 < 8` is false -> exit `while` |
| 3 | Check `find(b)` | 2 | `"abcdabcd"` | 8 | `"cdabcdab"` not found |
| 4 | Append 1 extra `a` | 3 | `"abcdabcdabcd"` | 12 | `temp.size() >= b.size() + a.size() - 1` |
| 5 | Check `find(b)` | 3 | `"abcdabcdabcd"` | 12 | Found at index `2` (`ab[cdabcdab]cd`) -> return **`3`** |

Why step 4 worked: `b` started at index `2` inside the first copy of `"abcd"`, spilling 2 characters into the 3rd copy!

## G. Visual Explanation

```mermaid
flowchart TD
    A["temp = a, count = 1"] --> B{"temp.size() < b.size()?"}
    B -- "Yes" --> C["temp += a, count++"]
    C --> B
    B -- "No" --> D{"temp.find(b) != string::npos?"}
    D -- "Yes" --> E["Return count"]
    D -- "No" --> F["temp += a, count++"]
    F --> G{"temp.find(b) != string::npos?"}
    G -- "Yes" --> H["Return count"]
    G -- "No" --> I["Return -1"]
```

You never need to test beyond `k + 1` copies because any match starting inside the first copy finishes before the end of copy `k + 1`.

## H. C++ Solution

```cpp
/*
 * Problem: 686. Repeated String Match
 * Difficulty: Medium
 * Primary Topic: Strings
 * Approach: Repeat string until length >= b and check find() up to +1 repeat
 * Time Complexity: O(n * m)
 * Space Complexity: O(n + m)
 * Link: https://leetcode.com/problems/repeated-string-match/
 */

class Solution {
public:
    int repeatedStringMatch(string a, string b) {
        string temp = a;
        int count = 1;

        while (temp.size() < b.size()) {
            temp += a;
            count++;
        }

        if (temp.find(b) != string::npos)
            return count;

        temp += a;
        count++;

        if (temp.find(b) != string::npos)
            return count;

        return -1;
    }
};
```

### Code Walkthrough

- **Initial `while` loop:** Repeats `a` the exact minimum number of times `k` so `temp.size() >= b.size()`.
- **First `find(b)` check:** Handles cases where `b` fits cleanly inside `k` copies (e.g., `a = "a"`, `b = "aa"`).
- **One extra append (`k + 1` copies):** Handles wrap-around matches where `b` begins in the middle of the first `a` and spills over the end of the `k`-th copy (e.g., Example 1).
- **`return -1;`:** Mathematically guaranteed impossible beyond `k + 1` repetitions.

## I. Complexity Analysis

- **Time Complexity:** `O(n * m)` worst case (where `n = a.size()`, `m = b.size()`).
  - `temp` reaches length at most `m + 2n - 1` (`k` copies is `< m + n`, plus one more copy gives `< m + 2n`).
  - Calling `std::string::find(b)` runs in `O((m + n) * m)` worst case in naive implementations (faster on average; `O(n + m)` if replaced with KMP).
- **Space Complexity:** `O(n + m)`
  - `temp` holds at most `m + 2n - 1` characters.

## J. Key Learnings

- **Main DSA concept:** Periodicity upper bound + substring matching.
- **Key observation:** Any occurrence of `b` in an infinite repetition of `a` can be shifted to start inside the first copy of `a`, so checking only `k = ceil(|b| / |a|)` and `k + 1` copies is both necessary and sufficient.
- **Common mistakes:**
  - Checking only `k` copies and forgetting the `+1` wrap-around copy (fails Example 1).
  - Adding an arbitrary loop limit like `100` repetitions instead of proving `k + 1` is exact.
  - Using `temp.size() <= b.size()` instead of `<` (appending one extra copy unnecessarily when lengths are already equal).
- **When to reuse this pattern:** Circular/repeating buffer searches and bounding infinite periodic extensions.
- **Similar problems:**
  - [Repeated Substring Pattern](https://leetcode.com/problems/repeated-substring-pattern/) (Easy)
  - [Repeated String Match II](https://leetcode.com/problems/repeated-string-match-ii/) (Hard)
