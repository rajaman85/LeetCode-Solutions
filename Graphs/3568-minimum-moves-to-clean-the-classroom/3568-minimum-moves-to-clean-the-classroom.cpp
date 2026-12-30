/*
 * Problem: 3568. Minimum Moves to Clean the Classroom
 * Difficulty: Medium
 * Primary Topic: Graphs
 * Language: C++
 * Approach: BFS over flattened state (mask, row, col, energy) with reset tiles R and litter bitmask L
 * Time Complexity: O(m * n * E * 2^k)
 * Space Complexity: O(m * n * E * 2^k)
 * Link: https://leetcode.com/problems/minimum-moves-to-clean-the-classroom/
 */

class Solution {
public:
    int minMoves(vector<string>& classroom, int energy) {
        int m = classroom.size(), n = classroom[0].size();

        int sr = 0, sc = 0, k = 0;
        vector<vector<int>> id(m, vector<int>(n, -1));

        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if (classroom[i][j] == 'S') {
                    sr = i;
                    sc = j;
                } else if (classroom[i][j] == 'L') {
                    id[i][j] = k++;
                }
            }
        }

        if (k == 0) return 0;

        int masks = 1 << k;
        int full = masks - 1;
        int E = energy + 1;

        int total = m * n * masks * E;
        vector<char> vis(total, 0);

        auto encode = [&](int r, int c, int e, int mask) {
            return (((mask * m + r) * n + c) * E + e);
        };

        queue<int> q;

        int start = encode(sr, sc, energy, 0);
        q.push(start);
        vis[start] = 1;

        int dr[] = {-1, 1, 0, 0};
        int dc[] = {0, 0, -1, 1};
        int moves = 0;

        while (!q.empty()) {
            int sz = q.size();

            while (sz--) {
                int state = q.front();
                q.pop();

                int e = state % E;
                state /= E;

                int c = state % n;
                state /= n;

                int r = state % m;
                int mask = state / m;

                if (mask == full)
                    return moves;

                if (e == 0)
                    continue;

                for (int d = 0; d < 4; d++) {
                    int nr = r + dr[d];
                    int nc = c + dc[d];

                    if (nr < 0 || nr >= m || nc < 0 || nc >= n)
                        continue;

                    char cell = classroom[nr][nc];

                    if (cell == 'X')
                        continue;

                    int ne = e - 1;

                    if (cell == 'R')
                        ne = energy;

                    int nm = mask;

                    if (id[nr][nc] != -1)
                        nm |= (1 << id[nr][nc]);

                    int next = encode(nr, nc, ne, nm);

                    if (vis[next])
                        continue;

                    vis[next] = 1;
                    q.push(next);
                }
            }

            moves++;
        }

        return -1;
    }
};
