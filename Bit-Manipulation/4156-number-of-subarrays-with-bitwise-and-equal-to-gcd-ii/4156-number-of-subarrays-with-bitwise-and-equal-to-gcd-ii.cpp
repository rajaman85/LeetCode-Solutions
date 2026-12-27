/*
 * Problem: 4156. Number of Subarrays With Bitwise AND Equal to GCD II
 * Difficulty: Hard
 * Primary Topic: Bit Manipulation
 * Approach: Offline queries sorted by right endpoint with AND/GCD run compression and dual Fenwick trees
 * Time Complexity: O((n log M + q) log n)
 * Space Complexity: O(n + q)
 * Link: https://leetcode.com/problems/number-of-subarrays-with-bitwise-and-equal-to-gcd-ii/
 */

class Solution {
public:
    vector<long long> countSubarrays(vector<int>& nums, vector<vector<int>>& queries) {
        int n= nums.size();
        int q=queries.size();
        vector <vector<pair<int,int>>> byR(n);
        for(int i=0; i<q; ++i){
            byR[queries[i][1]].push_back({queries[i][0],i});
        }

        vector<long long> bitAdd(n+2,0),bitMul(n+2,0);

        auto add= [&](vector<long long>& bit,int i, long long delta){
            for(; i<=n+1;i+=i& -i){
                bit[i]+=delta;
            }
        };

        auto sum= [&](const vector<long long>& bit, int i){
            long long res=0;
            for(; i>0; i-=i&-i){
                res+=bit[i];
            }
            return res;
        };

        auto rangeAdd= [&](int l, int r, long long val){
            if(l>r) return;
            add(bitMul, l+1, val);
            add(bitMul, r+2, -val);
            add(bitAdd, l+1, -val*l);
            add(bitAdd, r+2, val*(r+1));
        };

        auto prefixSum =[&](int x){
            return sum(bitMul, x+1)*(x+1)+sum(bitAdd,x+1);
        };

        auto rangeSum=[&](int l,int r){
            return prefixSum(r)- (l>0 ? prefixSum(l-1):0);
        };

        vector<long long> ans(q,0);
        vector<tuple<int,int,int,int>> prev;

        for(int r=0; r<n; ++r){
            int x=nums[r];
            vector<tuple<int,int,int,int>> curr;
            curr.push_back({x, x, r, r});

            for(auto&[a,g, lo,hi]: prev){
                int na =a&x;
                int ng= gcd(g,x);
                if(get<0>(curr.back())== na && get<1>(curr.back())==ng){
                    get<2>(curr.back())=lo;
                }else{
                    curr.push_back({na,ng,lo,hi});
                }
            }

            for(auto & [a,g,lo,hi]: curr){
                if(a==g){
                    rangeAdd(lo,hi,1);
                }
            }
            for(auto& [l,idx]: byR[r]){
                ans[idx]=rangeSum(l,r);
            }
            prev=std::move(curr);
        }
    return ans;
}
};
