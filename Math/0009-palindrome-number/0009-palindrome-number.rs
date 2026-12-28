/*
 * Problem: 9. Palindrome Number
 * Difficulty: Easy
 * Primary Topic: Math
 * Language: Rust
 * Approach: Negative guard plus string forward/reverse character equality check
 * Time Complexity: O(d)
 * Space Complexity: O(d)
 * Link: https://leetcode.com/problems/palindrome-number/
 */

impl Solution {
    pub fn is_palindrome(x: i32) -> bool {
        if x < 0 {
            return false;
        }

        let s = x.to_string();
        s.chars().eq(s.chars().rev())
    }
}
