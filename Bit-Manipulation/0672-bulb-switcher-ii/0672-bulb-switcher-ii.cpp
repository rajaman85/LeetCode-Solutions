/*
 * Problem: 672. Bulb Switcher II
 * Difficulty: Medium
 * Primary Topic: Bit Manipulation
 * Approach: Enumerate all 16 switch-press bitmasks matching parity
 * Time Complexity: O(n)
 * Space Complexity: O(n)
 * Link: https://leetcode.com/problems/bulb-switcher-ii/
 */

class Solution {
public:
    int flipLights(int n, int presses) {
        unordered_set<string> states;

        for (int mask = 0; mask < 16; mask++) {
            int cnt = __builtin_popcount(mask);

            if (cnt > presses || (presses - cnt) % 2 != 0)
                continue;

            string bulbs(n, '1');

            for (int i = 0; i < n; i++) {
                if (mask & 1)
                    bulbs[i] = bulbs[i] == '1' ? '0' : '1';

                if ((mask & 2) && (i + 1) % 2 == 0)
                    bulbs[i] = bulbs[i] == '1' ? '0' : '1';

                if ((mask & 4) && (i + 1) % 2 == 1)
                    bulbs[i] = bulbs[i] == '1' ? '0' : '1';

                if ((mask & 8) && i % 3 == 0)
                    bulbs[i] = bulbs[i] == '1' ? '0' : '1';
            }

            states.insert(bulbs);
        }

        return states.size();
    }
};
