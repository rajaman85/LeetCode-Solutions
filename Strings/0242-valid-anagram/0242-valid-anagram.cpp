/*
 * Problem: 242. Valid Anagram
 * Difficulty: Easy
 * Primary Topic: Strings
 * Approach: Compare 26-letter frequency arrays
 * Time Complexity: O(n)
 * Space Complexity: O(1)
 * Link: https://leetcode.com/problems/valid-anagram/
 */

class Solution {
public:
    bool isAnagram(string s, string t) {
        int freq1[26]={0};
        int freq2[26]={0};

        for(char ch:s){
            freq1[ch - 'a']++;
        }
        for(char ch:t){
            freq2[ch - 'a']++;
        }

        for(int i=0;i<26;i++)
        {
            if(freq1[i]!=freq2[i]) return false;
        }

        return true;

    }
};
