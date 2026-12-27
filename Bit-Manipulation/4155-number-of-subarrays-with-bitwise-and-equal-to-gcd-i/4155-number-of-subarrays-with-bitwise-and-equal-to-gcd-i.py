"""
Problem: 4155. Number of Subarrays With Bitwise AND Equal to GCD I
Difficulty: Medium
Primary Topic: Bit Manipulation
Language: Python3
Approach: Compress distinct (bitwise AND, GCD) suffix states ending at each index
Time Complexity: O(n log M)
Space Complexity: O(log M)
Link: https://leetcode.com/problems/number-of-subarrays-with-bitwise-and-equal-to-gcd-i/
"""

class Solution:
    def countSubarrays(self, nums: list[int]) -> int:
        ans=0;
        prev=[]

        for x in nums:
            curr=[(x,x,1)]
            for a,g,cnt in prev:
                na= a&x
                ng=gcd(g,x)
                if curr[-1][0]== na and curr[-1][1]==ng:
                    curr[-1]=(na,ng,curr[-1][2]+cnt)
                else:
                    curr.append((na,ng,cnt))

            for a,g,cnt in curr:
                if a==g:
                    ans+=cnt
            prev=curr
        return ans
