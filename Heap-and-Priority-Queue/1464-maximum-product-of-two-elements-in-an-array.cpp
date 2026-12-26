/*
 * Problem: 1464. Maximum Product of Two Elements in an Array
 * Difficulty: Easy
 * Primary Topic: Heap and Priority Queue
 * Approach: Max-heap popping the two largest elements
 * Time Complexity: O(n)
 * Space Complexity: O(n)
 * Link: https://leetcode.com/problems/maximum-product-of-two-elements-in-an-array/
 */

class Solution {
public:
    int maxProduct(vector<int>& num) {
        priority_queue <int> pq(num.begin(),num.end());

        int a=pq.top()-1;pq.pop();
        int b=pq.top()-1;pq.pop();

        return a*b;
    }

};
