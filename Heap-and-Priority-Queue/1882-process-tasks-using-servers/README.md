# 1882. Process Tasks Using Servers

## A. Problem Overview

- **Problem:** 1882. Process Tasks Using Servers
- **Difficulty:** Medium
- **Topics / Patterns:** Heap (Priority Queue), Simulation
- **Language:** C++
- **LeetCode Link:** [https://leetcode.com/problems/process-tasks-using-servers/](https://leetcode.com/problems/process-tasks-using-servers/)
- **Solution File:** [1882-process-tasks-using-servers.cpp](./1882-process-tasks-using-servers.cpp)

## B. Understand the Problem

- `n` servers have weights `servers[j]`. Task `i` arrives at second `i` and runs for `tasks[i]` seconds.
- Assign each task to the free server with the **smallest weight** (tie-break: smallest index). If no server is free at time `t`, wait until the earliest busy server finishes!
- Return `ans[i]`, the server assigned to task `i`.

## C. Examples

- **Example 1:** `servers = [3,3,2], tasks = [1,2,3,2,1,2]` → `[2,2,0,2,1,2]`.
- **Example 2:** `servers = [5,1,4,3,2], tasks = [2,1,2,4,5,2,1]` → `[1,4,1,4,1,3,2]`.

## D. Brute Force Approach

Scanning all `n` servers per task takes `O(n * m)` (`n, m <= 2 * 10^5` — times out).

## E. Optimized Approach

Maintain two min-heaps:
- `available`: `(weight, server_id)`
- `busy`: `(free_time, server_id)` (using `long long` because finish times exceed `int`!)

For each task `i`: advance `time = max(time, (long long)i)`, free all servers with `free_time <= time`, and if `available` is still empty jump `time = busy.top().first` and free all servers finishing at that time!

## F. Step-by-Step Dry Run

`servers = [3,3,2], tasks = [1,2,3,2,1,2]`:

| Task `i` | `time` | Assigned `(w, id)` | Finishes At |
| :---: | :---: | :---: | :---: |
| 0 | 0 | `(2, 2)` | 1 |
| 1 | 1 | `(2, 2)` *(just freed!)* | 3 |
| 2 | 2 | `(3, 0)` | 5 |
| 3 | 3 | `(2, 2)` *(just freed!)* | 5 |
| 4 | 4 | `(3, 1)` | 5 |
| 5 | 5 | `(2, 2)` *(all 3 freed at 5)* | 7 |

## G. Visual Explanation

```mermaid
flowchart TD
    A["Task i arrives: time = max(time, i)"] --> B["Release busy servers with freeTime <= time"]
    B --> C{"available empty?"}
    C -- Yes --> D["Jump time = busy.top().first and release all at time"]
    C -- No --> E["Pop smallest (weight, id) from available"]
    D --> E
    E --> F["ans.push_back(id); push (time + tasks[i], id) to busy"]
```

## H. C++ Solution

```cpp
class Solution {
public:
    vector<int> assignTasks(vector<int>& servers, vector<int>& tasks) {
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> available;

        priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<pair<long long, int>>> busy;

        int n = servers.size();
        vector<int> ans;

        for (int i = 0; i < n; i++) {
            available.push({servers[i], i});
        }

        long long time = 0;

        for (int i = 0; i < tasks.size(); i++) {
            time = max(time, (long long)i);

            while (!busy.empty() && busy.top().first <= time) {
                int id = busy.top().second;
                busy.pop();
                available.push({servers[id], id});
            }

            if (available.empty()) {
                time = busy.top().first;

                while (!busy.empty() && busy.top().first <= time) {
                    int id = busy.top().second;
                    busy.pop();
                    available.push({servers[id], id});
                }
            }

            auto [weight, id] = available.top();
            available.pop();

            ans.push_back(id);
            busy.push({time + tasks[i], id});
        }

        return ans;
    }
};
```

## I. Complexity Analysis

- **Time Complexity:** `O((n + m) log n)`.
- **Space Complexity:** `O(n)` for the two heaps (plus output `ans`).

## J. Key Learnings

- **Main Concept:** **Dual-heap event simulation** with `time` jumping cleanly when all servers are busy.
- **Common Mistake:** Using `int` for `time` / `busy` keys — cumulative durations up to `2 * 10^5 * 2 * 10^5` overflow 32-bit `int`!
