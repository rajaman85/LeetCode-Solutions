/*
 * Problem: 43. Multiply Strings
 * Difficulty: Medium
 * Primary Topic: Math
 * Approach: Grade-school digit multiplication into a result vector
 * Time Complexity: O(n * m)
 * Space Complexity: O(n + m)
 * Link: https://leetcode.com/problems/multiply-strings/
 */

class Solution {
public:
    string multiply(string num1, string num2) {
        if (num1 == "0" || num2 == "0")
            return "0";

        int n = num1.size(), m = num2.size();
        vector<int> res(n + m, 0);

        for (int i = n - 1; i >= 0; i--) {
            for (int j = m - 1; j >= 0; j--) {
                int mul = (num1[i] - '0') * (num2[j] - '0');
                int sum = mul + res[i + j + 1];

                res[i + j + 1] = sum % 10;
                res[i + j] += sum / 10;
            }
        }

        string ans;
        int i = 0;

        while (i < res.size() && res[i] == 0)
            i++;

        while (i < res.size())
            ans += to_string(res[i++]);

        return ans;
    }
};
