/*
 * Problem: 3345. Smallest Divisible Digit Product I
 * Difficulty: Easy
 * Primary Topic: Math
 * Language: Rust
 * Approach: Scan integers starting from n and compute digit product until divisible by t
 * Time Complexity: O(d * k)
 * Space Complexity: O(1)
 * Link: https://leetcode.com/problems/smallest-divisible-digit-product-i/
 */

impl Solution {
    pub fn smallest_number(n: i32, t: i32) -> i32 {
        for num in n..=n + 100 {
            let mut x = num;
            let mut product = 1;

            while x > 0 {
                product *= x % 10;
                x /= 10;
            }

            if product % t == 0 {
                return num;
            }
        }

        -1
    }
}
