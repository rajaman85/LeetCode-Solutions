# 4156. Number of Subarrays With Bitwise AND Equal to GCD II

## A. Problem Overview

- **Problem:** 4156. Number of Subarrays With Bitwise AND Equal to GCD II
- **Difficulty:** Hard
- **Topics / Patterns:** Bit Manipulation, Math (GCD), Fenwick Tree (BIT), Offline Range Queries
- **Language:** C++
- **LeetCode Link:** [https://leetcode.com/problems/number-of-subarrays-with-bitwise-and-equal-to-gcd-ii/](https://leetcode.com/problems/number-of-subarrays-with-bitwise-and-equal-to-gcd-ii/)
- **Solution File:** [4156-number-of-subarrays-with-bitwise-and-equal-to-gcd-ii.cpp](./4156-number-of-subarrays-with-bitwise-and-equal-to-gcd-ii.cpp)

## B. Understand the Problem

Given `nums` (`n <= 10^5`) and `queries` (`q <= 10^5`), for each query `[li, ri]` count how many subarrays contained **entirely inside `nums[li..ri]`** satisfy `bitwise_AND == GCD`.

## C. Examples

- **Example 1:** `nums = [2,6,3], queries = [[0,2],[1,2],[0,1]]` → **`[4, 2, 3]`**
  - Valid subarrays: `[0,0], [1,1], [2,2], [0,1]`.
- **Example 2:** `nums = [1,3,7], queries = [[0,2],[1,2]]` → **`[5, 2]`**
- **Example 3:** `nums = [4,4,4], queries = [[0,2],[1,1],[1,2]]` → **`[6, 1, 3]`**

## D. Brute Force Approach

Re-running Part I independently for each query takes `O(q * n log M)`, far too slow for `n, q = 10^5`.

## E. Optimized Approach

Combine **Part I's AND/GCD interval compression** with **offline sweep + dual Fenwick Tree (range-add, range-sum)**:
1. Bucket every query `[l, r]` into `byR[r]` (answer it when the right endpoint sweep reaches `r`).
2. As `r` sweeps from `0` to `n - 1`, maintain `prev` as contiguous start-index intervals `(a, g, lo, hi)` of all subarrays ending at `r - 1` sharing the same `(AND, GCD)` value.
3. For each interval `[lo, hi]` ending at `r` where `a == g`, add `+1` to every start index `s in [lo, hi]` via `rangeAdd(lo, hi, 1)`.
   - After step `r`, index `s` holds the count of valid subarrays starting at `s` and ending at `<= r`!
4. Each query `[l, r]` in `byR[r]` simply asks for `rangeSum(l, r)` — the total valid subarrays with `l <= start <= end <= r`.

*(Dual BIT trick uses `bitMul` and `bitAdd` so `prefixSum(x) = sum(bitMul, x+1)*(x+1) + sum(bitAdd, x+1)` supports both range-add and range-sum in `O(log n)`!)*

## F. Step-by-Step Dry Run

`nums = [2, 6, 3], queries = [[0,2], [1,2], [0,1]]`:

| Sweep `r` | `nums[r]` | Valid Intervals `[lo, hi]` (`a == g`) | Start Counts `[s=0, s=1, s=2]` | Queries Answered |
| :---: | :---: | :--- | :---: | :--- |
| `0` | `2` | `[0, 0]` | `[1, 0, 0]` | — |
| `1` | `6` | `[1, 1]`, `[0, 0]` | `[2, 1, 0]` | `[0,1] -> 2 + 1 = 3` |
| `2` | `3` | `[2, 2]` | `[2, 1, 1]` | `[0,2] -> 4`, `[1,2] -> 2` |

**Output:** `[4, 2, 3]`

## G. Visual Explanation

```mermaid
flowchart TD
    A["Bucket queries by right endpoint r into byR[r]"] --> B["Sweep r from 0 to n - 1"]
    B --> C["Update compressed (AND, GCD, lo, hi) intervals"]
    C --> D["For intervals with AND == GCD: BIT rangeAdd(lo, hi, 1)"]
    D --> E["Answer every [l, idx] in byR[r] via BIT rangeSum(l, r)"]
```

## H. C++ Solution

```cpp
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
```

- `long long` everywhere prevents overflow since up to `n * (n + 1) / 2 ≈ 5 * 10^9` subarrays can satisfy a query.
- Notice `get<2>(curr.back()) = lo;` cleanly extends the interval leftward because `prev` is iterated from highest index down to lowest.

## I. Complexity Analysis

- **Time Complexity:** `O((n log M + q) log n)` — up to `O(log M)` BIT range updates per right endpoint `r` plus `O(log n)` per query.
- **Space Complexity:** `O(n + q)` for the two Fenwick trees, `byR`, and `ans`.

## J. Key Learnings

- **Main Concept:** Offline right-endpoint sweep + monotonic run compression + **Dual Fenwick Tree** (range-add / range-sum).
- **Common Mistake:** Using `int` instead of `long long` for subarray counts (`n = 10^5` overflows 32-bit `int`).
- **Prerequisite:** [4155. Number of Subarrays With Bitwise AND Equal to GCD I](../4155-number-of-subarrays-with-bitwise-and-equal-to-gcd-i/README.md).
