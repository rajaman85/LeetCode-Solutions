/*
 * Problem: 3622. Check Divisibility by Digit Sum and Product
 * Difficulty: Easy
 * Primary Topic: Math
 * Approach: Compute digit sum and product and check divisibility
 * Time Complexity: O(log10 n)
 * Space Complexity: O(1)
 * Link: https://leetcode.com/problems/check-divisibility-by-digit-sum-and-product/
 */

class Solution {
public:
    bool checkDivisibility(int n) {
        int pdt=1;
        int sum=0;
        int org=n;

        while(n){
            int dig=n%10;
            sum+=dig;
            pdt*=dig;
            n/=10;
        }
        return org%(sum + pdt)==0;
    }
};
