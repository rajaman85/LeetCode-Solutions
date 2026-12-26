/*
 * Problem: 1046. Last Stone Weight
 * Difficulty: Easy
 * Primary Topic: Heap and Priority Queue
 * Approach: Max-heap repeatedly smashing the two heaviest stones
 * Time Complexity: O(n log n)
 * Space Complexity: O(n)
 * Link: https://leetcode.com/problems/last-stone-weight/
 */

class Solution {
public:
    int lastStoneWeight(vector<int>& stones) {
        priority_queue<int> pq(stones.begin(),stones.end());

        while(pq.size()>1){
            int x=pq.top(); pq.pop();
            int y=pq.top(); pq.pop();

            if(x != y){
                pq.push(x-y);
            }
            else{
                pq.push(0);
            }
        }
        return pq.top();
    }
};
