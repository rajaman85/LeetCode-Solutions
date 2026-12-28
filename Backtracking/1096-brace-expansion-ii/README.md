# 1096. Brace Expansion II

## A. Problem Overview

- **Problem:** 1096. Brace Expansion II
- **Difficulty:** Hard
- **Topics / Patterns:** Backtracking, String, Stack, Sorting
- **Language:** C++
- **LeetCode Link:** [https://leetcode.com/problems/brace-expansion-ii/](https://leetcode.com/problems/brace-expansion-ii/)
- **Solution File:** [1096-brace-expansion-ii.cpp](./1096-brace-expansion-ii.cpp)

## B. Understand the Problem

Given a grammar-like string `expression` with lowercase letters, `{...}` braces, and `,` commas representing unions (`,`) and concatenations (adjacent expressions), return all distinct expanded words in **sorted** order.

## C. Examples

- **Example 1:** `"{a,b}{c,{d,e}}"` → `["ac","ad","ae","bc","bd","be"]`.
- **Example 2:** `"{{a,z},a{b,c},{ab,z}}"` → `["a","ab","ac","z"]` (duplicates removed, sorted).

## D. Brute Force Approach

Full recursive-descent parsing builds intermediate sets at every grammar level. Expanding innermost braces directly with DFS is simpler to write and avoids building a full AST.

## E. Optimized Approach

1. Find the **first closing brace** `j = s.find('}')`.
2. If none exists, `s` is fully expanded — insert into `std::set<string> st` (handles both deduplication and sorting!).
3. Otherwise, find its matching opening brace via `i = s.rfind('{', j)` — this guarantees `s[i+1..j-1]` contains **no nested braces**.
4. Split `inside` by `','`, and recurse on `prefix + part + suffix` for every option.

## F. Step-by-Step Dry Run

`"{a,b}{c,{d,e}}"`:
- First `}` closes `{a,b}` → branches `"a{c,{d,e}}"` and `"b{c,{d,e}}"`.
- Inside `"a{c,{d,e}}"`, first `}` closes `{d,e}` → `"a{c,d}"`, `"a{c,e}"` → `"ac", "ad", "ae"`.
- Similarly `"bc", "bd", "be"`.
- Sorted set `st` → `["ac","ad","ae","bc","bd","be"]`.

## G. Visual Explanation

```mermaid
flowchart TD
    A["dfs(s): j = s.find('}')"] --> B{"j == npos?"}
    B -- Yes --> C["st.insert(s)"]
    B -- No --> D["i = s.rfind('{', j)"]
    D --> E["Split s[i+1..j-1] on ','"]
    E --> F["Recurse dfs(prefix + part + suffix)"]
```

## H. C++ Solution

```cpp
class Solution {
public:
    set<string> st;

    void dfs(string s) {
        int j = s.find('}');

        if (j == string::npos) {
            st.insert(s);
            return;
        }

        int i = s.rfind('{', j);

        string prefix = s.substr(0, i);
        string suffix = s.substr(j + 1);
        string inside = s.substr(i + 1, j - i - 1);

        stringstream ss(inside);
        string part;

        while (getline(ss, part, ',')) {
            dfs(prefix + part + suffix);
        }
    }

    vector<string> braceExpansionII(string expression) {
        dfs(expression);
        return vector<string>(st.begin(), st.end());
    }
};
```

*(Note: `st` is a class member not cleared at entry — safe on LeetCode's per-test instances.)*

## I. Complexity Analysis

- **Time Complexity:** `O(S * L log S)` where `S` is the number of expanded strings (including duplicates explored) and `L` is max string length.
- **Space Complexity:** `O(S * L)` for `std::set` and recursion strings.

## J. Key Learnings

- **Main Concept:** **Innermost-brace reduction** (`find('}')` + `rfind('{', j)`) neatly eliminates explicit parser stacks!
- **Common Mistake:** Searching for the first `'{'` instead of matching the first `'}'` backward with `rfind`.
