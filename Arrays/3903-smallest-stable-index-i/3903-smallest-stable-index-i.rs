/*
 * Problem: 3903. Smallest Stable Index I
 * Difficulty: Easy
 * Primary Topic: Arrays
 * Language: Rust
 * Approach: Precompute suffix minimums, scan left-to-right maintaining prefix maximum until prefix_max - suffix_min <= k
 * Time Complexity: O(n)
 * Space Complexity: O(n)
 * Link: https://leetcode.com/problems/smallest-stable-index-i/
 */

impl Solution {
    pub fn first_stable_index(nums: Vec<i32>, k: i32) -> i32 {
        let n = nums.len();
        let mut suffix_min = vec![0; n];

        suffix_min[n - 1] = nums[n - 1];

        for i in (0..n - 1).rev() {
            suffix_min[i] = suffix_min[i + 1].min(nums[i]);
        }

        let mut prefix_max = 0;

        for i in 0..n {
            prefix_max = prefix_max.max(nums[i]);

            if prefix_max - suffix_min[i] <= k {
                return i as i32;
            }
        }

        -1
    }
}
