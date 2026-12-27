"""
Problem: 4154. Permutation Difference Between Two Strings II
Difficulty: Medium
Primary Topic: Strings
Language: Python3
Approach: Group indices per character for s and t and sum absolute differences in matching order
Time Complexity: O(n)
Space Complexity: O(n)
Link: https://leetcode.com/problems/permutation-difference-between-two-strings-ii/
"""

class Solution:
    def findPermutationDifference(self, s: str, t: str) -> int:
        pss=[[] for _ in range(26)]
        pst=[[] for _ in range(26)]

        for i,(chs, cht) in enumerate(zip(s,t)):
            pss[ord(chs)-97].append(i)
            pst[ord(cht)-97].append(i)

        ans=0
        for c in range(26):
            for i,j in zip(pss[c],pst[c]):
                ans+=abs(i-j)
        return ans
