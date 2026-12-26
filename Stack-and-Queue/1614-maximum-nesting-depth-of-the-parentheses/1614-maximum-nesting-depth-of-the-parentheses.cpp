/*
 * Problem: 1614. Maximum Nesting Depth of the Parentheses
 * Difficulty: Easy
 * Primary Topic: Stack and Queue
 * Approach: Track running parenthesis nesting depth with a counter
 * Time Complexity: O(n)
 * Space Complexity: O(1)
 * Link: https://leetcode.com/problems/maximum-nesting-depth-of-the-parentheses/
 */

class Solution {
public:
    int maxDepth(string s) {
        int count=0;
        int max_num=0;

        for(char c : s){
            if(c=='('){
                count++;
                if(max_num<count){
                    max_num=count;
                }

            }
            else if(c==')'){
                count--;
            }

        }
        return max_num;
    }
};
