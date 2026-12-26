/*
 * Problem: 155. Min Stack
 * Difficulty: Medium
 * Primary Topic: Stack and Queue
 * Approach: Auxiliary min-stack tracking running minimums
 * Time Complexity: O(1) per op
 * Space Complexity: O(n)
 * Link: https://leetcode.com/problems/min-stack/
 */

class MinStack {
public:
    stack<int> st;
    stack<int> minSt;

    MinStack() {
    }

    void push(int val) {
        st.push(val);

        if (minSt.empty() || val <= minSt.top()) {
            minSt.push(val);
        }
    }

    void pop() {
        if (st.top() == minSt.top()) {
            minSt.pop();
        }

        st.pop();
    }

    int top() {
        return st.top();
    }

    int getMin() {
        return minSt.top();
    }
};
