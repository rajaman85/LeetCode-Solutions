/*
 * Problem: 4. Median of Two Sorted Arrays
 * Difficulty: Hard
 * Primary Topic: Arrays
 * Approach: Merge both sorted arrays with std::merge and pick the median
 * Time Complexity: O(m + n)
 * Space Complexity: O(m + n)
 * Link: https://leetcode.com/problems/median-of-two-sorted-arrays/
 */

class Solution {
public:
    double findMedianSortedArrays(vector<int>& nums1, vector<int>& nums2) {
        vector<int> s;
        s.reserve(nums1.size()+nums2.size());
        merge(nums1.begin(),nums1.end(),nums2.begin(),nums2.end(),back_inserter(s));
        double x;
        int n=s.size();

        if(n%2==1){
            x=s[n/2];
            return x;
        }
        else{
            x=double(s[n/2]+s[n/2-1])/double(2);
            return x;
        }
    }
};
