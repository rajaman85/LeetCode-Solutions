# 2747. Count Zero Request Servers

## A. Problem Overview

- **Problem:** 2747. Count Zero Request Servers
- **Difficulty:** Medium
- **Topics / Patterns:** Sliding Window, Sorting, Hash Table / Frequency Array
- **Language:** C++
- **LeetCode Link:** [https://leetcode.com/problems/count-zero-request-servers/](https://leetcode.com/problems/count-zero-request-servers/)
- **Solution File:** [2747-count-zero-request-servers.cpp](./2747-count-zero-request-servers.cpp)

## B. Understand the Problem

Given `n` servers (`1..n`), request logs `[server_id, time]`, window width `x`, and `queries`, return for each query time `q` how many servers received **zero** requests during the inclusive interval `[q - x, q]`.

## C. Examples

- **Example 1:** `n = 3, logs = [[1,3],[2,6],[1,5]], x = 5, queries = [10,11]` → `[1, 2]`.
- **Example 2:** `n = 3, logs = [[2,4],[2,1],[1,2],[3,1]], x = 2, queries = [3,4]` → `[0, 1]`.

## D. Brute Force Approach

Scanning all logs per query takes `O(q * L)`, which times out when `q, L = 10^5`.

## E. Optimized Approach

**Offline Sliding Window:**
1. Sort `logs` by timestamp ascending.
2. Pair each query with its original index `(query_time, idx)` and sort ascending.
3. Slide `[left, right)` over `logs` to keep exactly the logs in `[time - x, time]`, maintaining `freq[id]` and `active` (count of distinct servers with `freq[id] > 0`).
4. Answer `ans[index] = n - active`.

## F. Step-by-Step Dry Run

`n = 3, logs = [[1,3],[1,5],[2,6]], x = 5, queries = [10,11]`:

| Query `time` | Window `[t-5, t]` | Logs Inside | `active` | `n - active` |
| :---: | :---: | :--- | :---: | :---: |
| `10` | `[5, 10]` | `(1,5), (2,6)` | `2` | **`1`** |
| `11` | `[6, 11]` | `(2,6)` | `1` | **`2`** |

## G. Visual Explanation

```mermaid
flowchart LR
    A["Sort logs by time & queries with original index"] --> B["Expand right while log.time <= time"]
    B --> C["Shrink left while log.time < time - x"]
    C --> D["ans[index] = n - active"]
```

## H. C++ Solution

```cpp
class Solution {
public:
    vector<int> countServers(int n, vector<vector<int>>& logs, int x, vector<int>& queries) {
        sort(logs.begin(), logs.end(), [](auto& a, auto& b) {
            return a[1] < b[1];
        });

        int m = queries.size();
        vector<pair<int, int>> q;

        for (int i = 0; i < m; i++) {
            q.push_back({queries[i], i});
        }

        sort(q.begin(), q.end());

        vector<int> freq(n + 1, 0);
        vector<int> ans(m);

        int left = 0, right = 0, active = 0;

        for (auto [time, index] : q) {
            int start = time - x;

            while (right < logs.size() && logs[right][1] <= time) {
                int id = logs[right][0];

                if (freq[id] == 0) active++;

                freq[id]++;
                right++;
            }

            while (left < right && logs[left][1] < start) {
                int id = logs[left][0];

                freq[id]--;

                if (freq[id] == 0) active--;

                left++;
            }

            ans[index] = n - active;
        }

        return ans;
    }
};
```

## I. Complexity Analysis

- **Time Complexity:** `O(L log L + q log q)` for sorting; the sliding window itself moves `left` and `right` at most `L` times each (`O(L + q)`).
- **Space Complexity:** `O(n + q)` for `freq`, sorted queries `q`, and `ans`.

## J. Key Learnings

- **Main Concept:** Offline query sorting unlocks a simple `O(L)` monotonic sliding window!
- **Common Mistake:** Forgetting `left < right` in the shrink loop (avoids decrementing logs that haven't entered yet).
