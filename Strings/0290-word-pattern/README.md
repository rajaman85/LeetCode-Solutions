# 290. Word Pattern

## A. Problem Overview

- **Problem:** 290. Word Pattern
- **Difficulty:** Easy
- **Topics / Patterns:** Hash Table, String, Bijection
- **Language:** Rust
- **LeetCode Link:** [https://leetcode.com/problems/word-pattern/](https://leetcode.com/problems/word-pattern/)
- **Solution File:** [0290-word-pattern.rs](./0290-word-pattern.rs)

## B. Understand the Problem

Given a string `pattern` of lowercase letters and a space-separated string `s`, return `true` if there is a **one-to-one and onto bijection** between letters in `pattern` and words in `s`.

- Each letter must map to exactly one unique word.
- Each word must map to exactly one unique letter.

## C. Examples

- **Example 1:** `pattern = "abba"`, `s = "dog cat cat dog"` → **`true`** (`'a' <-> "dog"`, `'b' <-> "cat"`).
- **Example 2:** `pattern = "abba"`, `s = "dog cat cat fish"` → **`false`**.
- **Example 3:** `pattern = "aaaa"`, `s = "dog cat cat dog"` → **`false`**.

## D. Brute Force Approach

For every pair of indices `(i, j)`, check that `(pattern[i] == pattern[j]) == (words[i] == words[j])`.

- **Time Complexity:** `O(n^2)`.
- **Space Complexity:** `O(n)`.

## E. Optimized Approach

Split `s` into `words` and `pattern` into `chars`. First verify `chars.len() == words.len()`.

Maintain **two `HashMap`s** in Rust:
- `char_map`: maps `char -> &str`
- `word_map`: maps `&str -> char`

For each pair `(c, w)`: if `c` already maps to a different word **or** `w` already maps to a different char, return `false`. Otherwise insert both directions.

## F. Step-by-Step Dry Run

`pattern = "abba"`, `s = "dog cat cat fish"`:

| `i` | `c` | `w` | `char_map[c]` | `word_map[w]` | Valid? |
| :---: | :---: | :---: | :---: | :---: | :---: |
| 0 | `'a'` | `"dog"` | insert `"dog"` | insert `'a'` | Yes |
| 1 | `'b'` | `"cat"` | insert `"cat"` | insert `'b'` | Yes |
| 2 | `'b'` | `"cat"` | `"cat" == "cat"` | `'b' == 'b'` | Yes |
| 3 | `'a'` | `"fish"` | `"dog" != "fish"` | — | **No → `false`** |

## G. Visual Explanation

```mermaid
flowchart LR
    A["Split s into words and pattern into chars"] --> B{"chars.len() == words.len()?"}
    B -- No --> F["Return false"]
    B -- Yes --> C["For each (c, w): check char_map[c] and word_map[w]"]
    C --> D{"Any mismatch?"}
    D -- Yes --> F
    D -- No --> E["Insert both directions; continue -> true"]
```

## H. Rust Solution

```rust
use std::collections::HashMap;

impl Solution {
    pub fn word_pattern(pattern: String, s: String) -> bool {
        let words: Vec<&str> = s.split_whitespace().collect();
        let chars: Vec<char> = pattern.chars().collect();

        if chars.len() != words.len() {
            return false;
        }

        let mut char_map = HashMap::new();
        let mut word_map = HashMap::new();

        for (c, w) in chars.iter().zip(words.iter()) {
            if char_map.get(c).map_or(false, |v| v != w) ||
               word_map.get(w).map_or(false, |v| v != c) {
                return false;
            }

            char_map.insert(*c, *w);
            word_map.insert(*w, *c);
        }

        true
    }
}
```

- Storing `&str` slices avoids heap-allocating new `String` copies for every word.
- `map_or(false, |v| v != w)` cleanly checks conflicts only if the key already exists.

## I. Complexity Analysis

- **Time Complexity:** `O(n + m)` — linear in total lengths of `pattern` and `s`.
- **Space Complexity:** `O(n + m)` — stores word slices and both maps.

## J. Key Learnings

- **Main Concept:** Checking a bijection always requires verifying **both directions** (`char -> word` and `word -> char`).
- **Common Mistake:** Only checking `char -> word` (fails `"ab"` vs `"dog dog"`), or forgetting to check length equality upfront.
