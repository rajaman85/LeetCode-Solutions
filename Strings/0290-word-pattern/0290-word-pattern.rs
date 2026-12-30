/*
 * Problem: 290. Word Pattern
 * Difficulty: Easy
 * Primary Topic: Strings
 * Language: Rust
 * Approach: Two-way HashMap bijection checking char->word and word->char simultaneously
 * Time Complexity: O(n + m)
 * Space Complexity: O(n + m)
 * Link: https://leetcode.com/problems/word-pattern/
 */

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
