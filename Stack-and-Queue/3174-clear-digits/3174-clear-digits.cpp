/*
 * Problem: 3174. Clear Digits
 * Difficulty: Easy
 * Primary Topic: Stack and Queue
 * Approach: Use string as a stack popping on each digit
 * Time Complexity: O(n)
 * Space Complexity: O(n)
 * Link: https://leetcode.com/problems/clear-digits/
 */

class Solution {
public:
    string clearDigits(string s) {
        string st;
        for(char c: s){
            if(isdigit(c)){
                if(! st.empty()){
                    st.pop_back();
                }
            }
            else{
                st.push_back(c);
            }

        }
        return st;
    }
};
