# 1606. Find Servers That Handled Most Number of Requests

## A. Problem Overview

- **Problem:** 1606. Find Servers That Handled Most Number of Requests
- **Difficulty:** Hard
- **Topics / Patterns:** Heap (Priority Queue), Ordered Set, Simulation
- **Language:** C++
- **LeetCode Link:** [https://leetcode.com/problems/find-servers-that-handled-most-number-of-requests/](https://leetcode.com/problems/find-servers-that-handled-most-number-of-requests/)
- **Solution File:** [1606-find-servers-that-handled-most-number-of-requests.cpp](./1606-find-servers-that-handled-most-number-of-requests.cpp)

## B. Understand the Problem

- `k` servers (`0..k-1`) handle requests arriving at strictly increasing `arrival[i]` with duration `load[i]`.
- Request `i` prefers server `i % k`, otherwise the next free server circularly (`(i+1)%k, ...`). If all servers are busy, drop it.
- Return **all** server IDs that handled the maximum number of requests.

## C. Examples

- **Example 1:** `k = 3, arrival = [1,2,3,4,5], load = [5,2,3,3,3]` → `[1]` (server `1` handles `2` requests: #1 and #4).
- **Example 2:** `k = 3, arrival = [1,2,3,4], load = [1,2,1,2]` → `[0]` (server `0` handles #0 and #3).
- **Example 3:** `k = 3, arrival = [1,2,3], load = [10,12,11]` → `[0,1,2]` (all tied at `1`).

## D. Brute Force Approach

Scanning up to `k` servers linearly for each request gives `O(n * k)` (times out for `10^5`).

## E. Optimized Approach

- Keep `set<int> available` for `O(log k)` circular next-free lookup (`lower_bound(i % k)`, wrapping to `begin()` if `end()`).
- Keep min-heap `busy` of `(finish_time, server_id)` so freeing all servers finished by `arrival[i]` takes amortized `O(log k)` per request!

## F. Step-by-Step Dry Run

`k = 3, arrival = [1,2,3,4,5], load = [5,2,3,3,3]`:

| Req `i` | `time` | Freed | `i%3` | Assigned Server | `busy` After | `count` |
| :---: | :---: | :---: | :---: | :---: | :--- | :---: |
| 0 | 1 | — | 0 | `0` (end `6`) | `[(6,0)]` | `[1,0,0]` |
| 1 | 2 | — | 1 | `1` (end `4`) | `[(4,1),(6,0)]` | `[1,1,0]` |
| 2 | 3 | — | 2 | `2` (end `6`) | `[(4,1),(6,0),(6,2)]` | `[1,1,1]` |
| 3 | 4 | `1` | 0 | `1` (wrap/lb) (end `7`) | `[(6,0),(6,2),(7,1)]` | `[1,2,1]` |
| 4 | 5 | — | 1 | dropped | unchanged | `[1,2,1]` |

## G. Visual Explanation

```mermaid
flowchart TD
    A["Request i arrives at time"] --> B["Pop all busy servers with finish <= time into available set"]
    B --> C{"available empty?"}
    C -- Yes --> D["Drop request"]
    C -- No --> E["it = available.lower_bound(i % k); wrap to begin() if end()"]
    E --> F["Assign server = *it, erase from available, count[server]++"]
    F --> G["Push (time + load[i], server) to busy min-heap"]
```

## H. C++ Solution

```cpp
class Solution {
public:
    vector<int> busiestServers(int k, vector<int>& arrival, vector<int>& load) {
        set<int> available;

        for (int i = 0; i < k; i++) {
            available.insert(i);
        }

        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> busy;

        vector<int> count(k, 0);

        for (int i = 0; i < arrival.size(); i++) {
            int time = arrival[i];

            while (!busy.empty() && busy.top().first <= time) {
                available.insert(busy.top().second);
                busy.pop();
            }

            if (available.empty()) continue;

            int start = i % k;

            auto it = available.lower_bound(start);

            if (it == available.end()) {
                it = available.begin();
            }

            int server = *it;

            available.erase(it);
            count[server]++;

            busy.push({time + load[i], server});
        }

        int mx = *max_element(count.begin(), count.end());

        vector<int> ans;

        for (int i = 0; i < k; i++) {
            if (count[i] == mx) {
                ans.push_back(i);
            }
        }

        return ans;
    }
};
```

## I. Complexity Analysis

- **Time Complexity:** `O((n + k) log k)` — each request is pushed/popped from `busy` and `available` at most once.
- **Space Complexity:** `O(k)` — `available`, `busy`, and `count` hold at most `k` servers.

## J. Key Learnings

- **Main Concept:** Pairing a **min-heap** (for time-ordered releases) with an **ordered `std::set`** (for circular `lower_bound` allocation).
- **Common Mistake:** Forgetting to wrap `if (it == available.end()) it = available.begin();`.
