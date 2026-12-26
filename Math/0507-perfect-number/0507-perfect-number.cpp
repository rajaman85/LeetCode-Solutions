/*
 * Problem: 507. Perfect Number
 * Difficulty: Easy
 * Primary Topic: Math
 * Approach: Sum divisor pairs iteratively up to sqrt(num)
 * Time Complexity: O(sqrt(n))
 * Space Complexity: O(1)
 * Link: https://leetcode.com/problems/perfect-number/
 */

class Solution {
public:
    bool checkPerfectNumber(int num) {
        if(num<=1) return false;

        int sum=1;
        for(int i=2; i*i<=num;i++){
            if(num%i==0) {
                sum+=i;
                sum+=num/i;
            }



        }


        return sum==num;
    }

};
