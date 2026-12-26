/*
 * Problem: 767. Reorganize String
 * Difficulty: Medium
 * Primary Topic: Heap and Priority Queue
 * Approach: Max-heap greedily interleaving top two frequent characters
 * Time Complexity: O(n)
 * Space Complexity: O(1)
 * Link: https://leetcode.com/problems/reorganize-string/
 */

class Solution {
public:
    string reorganizeString(string s) {
        int freq[26]={0};

        for(auto i : s){
            freq[i-'a']++;
        }

        priority_queue<pair<int,char>> pq;

        for(int i=0; i<26; i++){
            if(freq[i]!=0){
                pq.push({freq[i],(char)(i+'a')});
            }
        }
        string ans = "";
        while(pq.size()>=2){
            auto e1 = pq.top();
            pq.pop();
            auto e2 = pq.top();
            pq.pop();
            ans += e1.second;
            ans +=e2.second;

            e1.first--;
            e2.first--;

            if(e1.first >0) pq.push(e1);
            if(e2.first >0) pq.push(e2);

        }
        if (!pq.empty()){
            auto l = pq.top();
            pq.pop();

            if(l.first>1) return "";
            ans+=l.second;
        }
        return ans;

    }
};
