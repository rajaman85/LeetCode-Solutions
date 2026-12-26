/*
 * Problem: 509. Fibonacci Number
 * Difficulty: Easy
 * Primary Topic: Math
 * Approach: Direct recursion computing fib(n - 1) + fib(n - 2)
 * Time Complexity: O(2^n)
 * Space Complexity: O(n)
 * Link: https://leetcode.com/problems/fibonacci-number/
 */

class Solution {
public:
    int fib(int n) {
        if(n==1) return 1;
        if(n==0) return 0;

        return fib(n-1)+fib(n-2);
    }
};
