/*
 * Problem: 2058. Find the Minimum and Maximum Number of Nodes Between Critical Points
 * Difficulty: Medium
 * Primary Topic: Linked List
 * Language: C++
 * Approach: Single-pass linked list scan tracking first and previous critical point indices
 * Time Complexity: O(n)
 * Space Complexity: O(1)
 * Link: https://leetcode.com/problems/find-the-minimum-and-maximum-number-of-nodes-between-critical-points/
 */

/**
 * Definition for singly-linked list.
 * struct ListNode {
 *     int val;
 *     ListNode *next;
 *     ListNode() : val(0), next(nullptr) {}
 *     ListNode(int x) : val(x), next(nullptr) {}
 *     ListNode(int x, ListNode *next) : val(x), next(next) {}
 * };
 */
class Solution {
public:
    vector<int> nodesBetweenCriticalPoints(ListNode* head) {
        vector<int> ans = {-1, -1};

        int first = -1, prev = -1;
        int minDist = INT_MAX;
        int index = 1;

        ListNode* a = head;
        ListNode* b = head->next;

        while (b && b->next) {
            if ((b->val > a->val && b->val > b->next->val) ||
                (b->val < a->val && b->val < b->next->val)) {

                if (first == -1) {
                    first = index;
                } else {
                    minDist = min(minDist, index - prev);
                    ans[1] = index - first;
                }

                prev = index;
            }

            a = b;
            b = b->next;
            index++;
        }

        if (ans[1] == -1)
            return ans;

        ans[0] = minDist;
        return ans;
    }
};
