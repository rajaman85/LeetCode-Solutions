/*
 * Problem: 3731. Find Missing Elements
 * Difficulty: Easy
 * Primary Topic: Arrays
 * Language: Rust
 * Approach: Collect elements in a HashSet and filter missing values across [min, max]
 * Time Complexity: O(n + (max - min))
 * Space Complexity: O(n)
 * Link: https://leetcode.com/problems/find-missing-elements/
 */

use std::collections::HashSet;

impl Solution {
    pub fn find_missing_elements(nums: Vec<i32>) -> Vec<i32> {
        let min_val = *nums.iter().min().unwrap();
        let max_val = *nums.iter().max().unwrap();

        let seen: HashSet<i32> = nums.into_iter().collect();

        (min_val..=max_val)
            .filter(|x| !seen.contains(x))
            .collect()
    }
}
