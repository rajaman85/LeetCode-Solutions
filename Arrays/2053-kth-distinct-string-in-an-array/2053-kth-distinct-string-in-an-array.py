# Problem: 2053. Kth Distinct String in an Array
# Difficulty: Easy
# Primary Topic: Arrays
# Language: Python3
# Approach: Two-pass frequency dictionary preserving original array order with early exit when k == 0
# Time Complexity: O(n * L)
# Space Complexity: O(n * L)
# Link: https://leetcode.com/problems/kth-distinct-string-in-an-array/

class Solution:
    def kthDistinct(self, arr: List[str], k: int) -> str:
        freq = {}

        for s in arr:
            freq[s] = freq.get(s, 0) + 1

        for s in arr:
            if freq[s] == 1:
                k -= 1
                if k == 0:
                    return s

        return ""
