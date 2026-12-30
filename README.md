# LeetCode Solutions & DSA Learning Guide (C++, Rust & Python3)

A beginner-friendly Data Structures and Algorithms learning resource built around **240 accepted LeetCode solutions** (`242` total solved on LeetCode: `232` C++, `5` Rust, `3` Python3, plus `2` Java/Bash-only problems). Every problem folder includes a structured 10-section walkthrough, verified dry runs, Mermaid visual diagrams, the original accepted solution, complexity analysis, and key takeaways — plus **49 self-contained interactive HTML visualizations** and **13 animated GIFs**.

## Links

- **LeetCode Profile:** [leetcode.com/u/rajaman_18](https://leetcode.com/u/rajaman_18/)
- **GitHub Repository:** [github.com/rajaman85/LeetCode-Solutions](https://github.com/rajaman85/LeetCode-Solutions)
- **GitHub Profile:** [github.com/rajaman85](https://github.com/rajaman85)
- **Documentation Tracker:** [Progress.md](./Progress.md)

## Statistics

### Overall LeetCode Profile Progress

| Difficulty | Problems Solved |
| :--- | :---: |
| Easy | 55 |
| Medium | 136 |
| Hard | 51 |
| **Total** | **242** |

- **Languages on Profile:** C++ (233), Rust (5), Python3 (4), Java (2), Bash (1) *(multiple languages solved on selected problems)*

### Documented Solutions in This Repository

| Difficulty | Documented Problems |
| :--- | :---: |
| Easy | 54 |
| Medium | 135 |
| Hard | 51 |
| **Total** | **240** |

- **Languages Exported:** C++ (`232`), Rust (`5`), Python3 (`3`)
- **Mermaid Diagrams:** 241
- **Interactive HTML Visualizations:** 49 *(zero external dependencies — download and open in any browser)*
- **Animated GIF Visualizations:** 13
- **Non-Exported Language-Only Problems on Profile:** [192. Word Frequency](https://leetcode.com/problems/word-frequency/) (Medium, Bash) and [231. Power of Two](https://leetcode.com/problems/power-of-two/) (Easy, Java)

## How to Navigate This Repository

Every problem lives in its own folder under its primary topic:

```text
LeetCode-Solutions/
├── README.md                                  # Master DSA learning guide & problem index
├── Progress.md                                # Batch-by-batch completion checklist
└── <Topic>/
    └── 0001-two-sum/
        ├── 0001-two-sum.cpp                   # Original accepted submission (.cpp / .rs / .py)
        ├── README.md                          # Complete 10-section beginner-friendly guide
        ├── visualization.html                 # Interactive stepper (selected flagship problems)
        └── visual.gif                         # Animated GIF walkthrough (selected problems)
```

Each problem `README.md` follows a consistent **10-section teaching format**:
1. **A. Problem Overview** — metadata, topics, patterns, and links
2. **B. Understand the Problem** — plain-English breakdown without jumping straight into code
3. **C. Examples** — official examples with clear walkthroughs
4. **D. Brute Force Approach** — straightforward baseline and why optimization matters
5. **E. Optimized Approach** — intuition, observations, and how the submitted algorithm works
6. **F. Step-by-Step Dry Run** — verified variable, pointer, stack, queue, or DP state tables
7. **G. Visual Explanation** — Mermaid diagrams (plus links to `visualization.html` / `visual.gif` when available)
8. **H. Solution** — original accepted C++, Rust, or Python3 code with key line-by-line explanations
9. **I. Complexity Analysis** — time and space complexity and *why* they occur
10. **J. Key Learnings** — core concepts, common mistakes, reuse cues, and similar problems

> **Tip for `visualization.html`:** GitHub previews HTML files as raw source code. To interact with a visualization, download the file (or clone the repo) and open it directly in any web browser — no internet connection or setup required. Use **Previous / Next / Play / Reset** buttons or `ArrowLeft`, `ArrowRight`, and `Space`.

## Topic Summary

| Topic | Easy | Medium | Hard | Documented | Interactive Viz |
| :--- | :---: | :---: | :---: | :---: | :---: |
| [Arrays](#arrays) | 9 | 14 | 6 | 29 | 5 |
| [Strings](#strings) | 8 | 7 | 3 | 18 | 2 |
| [Binary-Search](#binary-search) | 2 | 7 | 2 | 11 | 3 |
| [Linked-List](#linked-list) | 1 | 5 | 1 | 7 | 3 |
| [Stack-and-Queue](#stack-and-queue) | 4 | 6 | 1 | 11 | 3 |
| [Trees](#trees) | 9 | 6 | 1 | 16 | 5 |
| [Graphs](#graphs) | 2 | 16 | 5 | 23 | 5 |
| [Dynamic-Programming](#dynamic-programming) | 1 | 22 | 17 | 40 | 9 |
| [Greedy](#greedy) | 2 | 7 | 2 | 11 | 3 |
| [Backtracking](#backtracking) | 0 | 8 | 5 | 13 | 3 |
| [Sliding-Window](#sliding-window) | 1 | 5 | 4 | 10 | 3 |
| [Two-Pointers](#two-pointers) | 2 | 6 | 0 | 8 | 2 |
| [Heap-and-Priority-Queue](#heap-and-priority-queue) | 2 | 5 | 1 | 8 | 1 |
| [Bit-Manipulation](#bit-manipulation) | 1 | 6 | 1 | 8 | 1 |
| [Math](#math) | 10 | 11 | 2 | 23 | 0 |
| [Other](#other) | 0 | 4 | 0 | 4 | 1 |
| **Total** | **54** | **135** | **51** | **240** | **49** |

## Master Problem Index

### Arrays

| # | Problem | Difficulty | Docs | Visualization | Solution |
| :---: | :--- | :---: | :---: | :---: | :---: |
| 1 | Two Sum | Easy | [Guide](./Arrays/0001-two-sum/README.md) | Mermaid | [C++](./Arrays/0001-two-sum/0001-two-sum.cpp) |
| 4 | Median of Two Sorted Arrays | Hard | [Guide](./Arrays/0004-median-of-two-sorted-arrays/README.md) | Mermaid | [C++](./Arrays/0004-median-of-two-sorted-arrays/0004-median-of-two-sorted-arrays.cpp) |
| 31 | Next Permutation | Medium | [Guide](./Arrays/0031-next-permutation/README.md) | [Interactive](./Arrays/0031-next-permutation/visualization.html) | [C++](./Arrays/0031-next-permutation/0031-next-permutation.cpp) |
| 41 | First Missing Positive | Hard | [Guide](./Arrays/0041-first-missing-positive/README.md) | [Interactive](./Arrays/0041-first-missing-positive/visualization.html) | [C++](./Arrays/0041-first-missing-positive/0041-first-missing-positive.cpp) |
| 48 | Rotate Image | Medium | [Guide](./Arrays/0048-rotate-image/README.md) | [Interactive](./Arrays/0048-rotate-image/visualization.html) | [C++](./Arrays/0048-rotate-image/0048-rotate-image.cpp) |
| 164 | Maximum Gap | Medium | [Guide](./Arrays/0164-maximum-gap/README.md) | Mermaid | [C++](./Arrays/0164-maximum-gap/0164-maximum-gap.cpp) |
| 169 | Majority Element | Easy | [Guide](./Arrays/0169-majority-element/README.md) | [Interactive](./Arrays/0169-majority-element/visualization.html) | [C++](./Arrays/0169-majority-element/0169-majority-element.cpp) |
| 215 | Kth Largest Element in an Array | Medium | [Guide](./Arrays/0215-kth-largest-element-in-an-array/README.md) | Mermaid | [C++](./Arrays/0215-kth-largest-element-in-an-array/0215-kth-largest-element-in-an-array.cpp) |
| 217 | Contains Duplicate | Easy | [Guide](./Arrays/0217-contains-duplicate/README.md) | Mermaid | [C++](./Arrays/0217-contains-duplicate/0217-contains-duplicate.cpp) |
| 289 | Game of Life | Medium | [Guide](./Arrays/0289-game-of-life/README.md) | Mermaid | [C++](./Arrays/0289-game-of-life/0289-game-of-life.cpp) |
| 315 | Count of Smaller Numbers After Self | Hard | [Guide](./Arrays/0315-count-of-smaller-numbers-after-self/README.md) | [Interactive](./Arrays/0315-count-of-smaller-numbers-after-self/visualization.html) | [C++](./Arrays/0315-count-of-smaller-numbers-after-self/0315-count-of-smaller-numbers-after-self.cpp) |
| 327 | Count of Range Sum | Hard | [Guide](./Arrays/0327-count-of-range-sum/README.md) | Mermaid | [C++](./Arrays/0327-count-of-range-sum/0327-count-of-range-sum.cpp) |
| 493 | Reverse Pairs | Hard | [Guide](./Arrays/0493-reverse-pairs/README.md) | Mermaid | [C++](./Arrays/0493-reverse-pairs/0493-reverse-pairs.cpp) |
| 912 | Sort an Array | Medium | [Guide](./Arrays/0912-sort-an-array/README.md) | Mermaid | [C++](./Arrays/0912-sort-an-array/0912-sort-an-array.cpp) |
| 1267 | Count Servers that Communicate | Medium | [Guide](./Arrays/1267-count-servers-that-communicate/README.md) | Mermaid | [C++](./Arrays/1267-count-servers-that-communicate/1267-count-servers-that-communicate.cpp) |
| 1470 | Shuffle the Array | Easy | [Guide](./Arrays/1470-shuffle-the-array/README.md) | Mermaid | [C++](./Arrays/1470-shuffle-the-array/1470-shuffle-the-array.cpp) |
| 1929 | Concatenation of Array | Easy | [Guide](./Arrays/1929-concatenation-of-array/README.md) | Mermaid | [C++](./Arrays/1929-concatenation-of-array/1929-concatenation-of-array.cpp) |
| 1992 | Find All Groups of Farmland | Medium | [Guide](./Arrays/1992-find-all-groups-of-farmland/README.md) | Mermaid | [C++](./Arrays/1992-find-all-groups-of-farmland/1992-find-all-groups-of-farmland.cpp) |
| 2053 | Kth Distinct String in an Array | Easy | [Guide](./Arrays/2053-kth-distinct-string-in-an-array/README.md) | [GIF](./Arrays/2053-kth-distinct-string-in-an-array/visual.gif) | [Python3](./Arrays/2053-kth-distinct-string-in-an-array/2053-kth-distinct-string-in-an-array.py) |
| 2256 | Minimum Average Difference | Medium | [Guide](./Arrays/2256-minimum-average-difference/README.md) | Mermaid | [C++](./Arrays/2256-minimum-average-difference/2256-minimum-average-difference.cpp) |
| 2295 | Replace Elements in an Array | Medium | [Guide](./Arrays/2295-replace-elements-in-an-array/README.md) | Mermaid | [C++](./Arrays/2295-replace-elements-in-an-array/2295-replace-elements-in-an-array.cpp) |
| 2948 | Make Lexicographically Smallest Array by Swapping Elements | Medium | [Guide](./Arrays/2948-make-lexicographically-smallest-array-by-swapping-elements/README.md) | Mermaid | [C++](./Arrays/2948-make-lexicographically-smallest-array-by-swapping-elements/2948-make-lexicographically-smallest-array-by-swapping-elements.cpp) |
| 3525 | Find X Value of Array II | Hard | [Guide](./Arrays/3525-find-x-value-of-array-ii/README.md) | Mermaid | [C++](./Arrays/3525-find-x-value-of-array-ii/3525-find-x-value-of-array-ii.cpp) |
| 3731 | Find Missing Elements | Easy | [Guide](./Arrays/3731-find-missing-elements/README.md) | Mermaid | [Rust](./Arrays/3731-find-missing-elements/3731-find-missing-elements.rs) |
| 3842 | Toggle Light Bulbs | Easy | [Guide](./Arrays/3842-toggle-light-bulbs/README.md) | Mermaid | [C++](./Arrays/3842-toggle-light-bulbs/3842-toggle-light-bulbs.cpp) |
| 3872 | Longest Arithmetic Sequence After Changing At Most One Element | Medium | [Guide](./Arrays/3872-longest-arithmetic-sequence-after-changing-at-most-one-element/README.md) | Mermaid | [C++](./Arrays/3872-longest-arithmetic-sequence-after-changing-at-most-one-element/3872-longest-arithmetic-sequence-after-changing-at-most-one-element.cpp) |
| 3903 | Smallest Stable Index I | Easy | [Guide](./Arrays/3903-smallest-stable-index-i/README.md) | Mermaid | [Rust](./Arrays/3903-smallest-stable-index-i/3903-smallest-stable-index-i.rs) |
| 3904 | Smallest Stable Index II | Medium | [Guide](./Arrays/3904-smallest-stable-index-ii/README.md) | Mermaid | [C++](./Arrays/3904-smallest-stable-index-ii/3904-smallest-stable-index-ii.cpp) |
| 3964 | Minimum Lights to Illuminate a Road | Medium | [Guide](./Arrays/3964-minimum-lights-to-illuminate-a-road/README.md) | [GIF](./Arrays/3964-minimum-lights-to-illuminate-a-road/visual.gif) | [C++](./Arrays/3964-minimum-lights-to-illuminate-a-road/3964-minimum-lights-to-illuminate-a-road.cpp) |

### Strings

| # | Problem | Difficulty | Docs | Visualization | Solution |
| :---: | :--- | :---: | :---: | :---: | :---: |
| 5 | Longest Palindromic Substring | Medium | [Guide](./Strings/0005-longest-palindromic-substring/README.md) | [Interactive](./Strings/0005-longest-palindromic-substring/visualization.html) | [C++](./Strings/0005-longest-palindromic-substring/0005-longest-palindromic-substring.cpp) |
| 8 | String to Integer (atoi) | Medium | [Guide](./Strings/0008-string-to-integer-atoi/README.md) | Mermaid | [C++](./Strings/0008-string-to-integer-atoi/0008-string-to-integer-atoi.cpp) |
| 13 | Roman to Integer | Easy | [Guide](./Strings/0013-roman-to-integer/README.md) | Mermaid | [C++](./Strings/0013-roman-to-integer/0013-roman-to-integer.cpp) |
| 14 | Longest Common Prefix | Easy | [Guide](./Strings/0014-longest-common-prefix/README.md) | Mermaid | [C++](./Strings/0014-longest-common-prefix/0014-longest-common-prefix.cpp) |
| 28 | Find the Index of the First Occurrence in a String | Easy | [Guide](./Strings/0028-find-the-index-of-the-first-occurrence-in-a-string/README.md) | Mermaid | [C++](./Strings/0028-find-the-index-of-the-first-occurrence-in-a-string/0028-find-the-index-of-the-first-occurrence-in-a-string.cpp) |
| 38 | Count and Say | Medium | [Guide](./Strings/0038-count-and-say/README.md) | Mermaid | [C++](./Strings/0038-count-and-say/0038-count-and-say.cpp) |
| 49 | Group Anagrams | Medium | [Guide](./Strings/0049-group-anagrams/README.md) | Mermaid | [C++](./Strings/0049-group-anagrams/0049-group-anagrams.cpp) |
| 214 | Shortest Palindrome | Hard | [Guide](./Strings/0214-shortest-palindrome/README.md) | [Interactive](./Strings/0214-shortest-palindrome/visualization.html) | [C++](./Strings/0214-shortest-palindrome/0214-shortest-palindrome.cpp) |
| 242 | Valid Anagram | Easy | [Guide](./Strings/0242-valid-anagram/README.md) | Mermaid | [C++](./Strings/0242-valid-anagram/0242-valid-anagram.cpp) |
| 290 | Word Pattern | Easy | [Guide](./Strings/0290-word-pattern/README.md) | Mermaid | [Rust](./Strings/0290-word-pattern/0290-word-pattern.rs) |
| 459 | Repeated Substring Pattern | Easy | [Guide](./Strings/0459-repeated-substring-pattern/README.md) | Mermaid | [C++](./Strings/0459-repeated-substring-pattern/0459-repeated-substring-pattern.cpp) |
| 686 | Repeated String Match | Medium | [Guide](./Strings/0686-repeated-string-match/README.md) | Mermaid | [C++](./Strings/0686-repeated-string-match/0686-repeated-string-match.cpp) |
| 1844 | Replace All Digits with Characters | Easy | [Guide](./Strings/1844-replace-all-digits-with-characters/README.md) | Mermaid | [C++](./Strings/1844-replace-all-digits-with-characters/1844-replace-all-digits-with-characters.cpp) |
| 1961 | Check If String Is a Prefix of Array | Easy | [Guide](./Strings/1961-check-if-string-is-a-prefix-of-array/README.md) | Mermaid | [C++](./Strings/1961-check-if-string-is-a-prefix-of-array/1961-check-if-string-is-a-prefix-of-array.cpp) |
| 2301 | Match Substring After Replacement | Hard | [Guide](./Strings/2301-match-substring-after-replacement/README.md) | Mermaid | [C++](./Strings/2301-match-substring-after-replacement/2301-match-substring-after-replacement.cpp) |
| 3720 | Lexicographically Smallest Permutation Greater Than Target | Medium | [Guide](./Strings/3720-lexicographically-smallest-permutation-greater-than-target/README.md) | Mermaid | [C++](./Strings/3720-lexicographically-smallest-permutation-greater-than-target/3720-lexicographically-smallest-permutation-greater-than-target.cpp) |
| 3734 | Lexicographically Smallest Palindromic Permutation Greater Than Target | Hard | [Guide](./Strings/3734-lexicographically-smallest-palindromic-permutation-greater-than-target/README.md) | Mermaid | [C++](./Strings/3734-lexicographically-smallest-palindromic-permutation-greater-than-target/3734-lexicographically-smallest-palindromic-permutation-greater-than-target.cpp) |
| 4154 | Permutation Difference Between Two Strings II | Medium | [Guide](./Strings/4154-permutation-difference-between-two-strings-ii/README.md) | Mermaid | [Python3](./Strings/4154-permutation-difference-between-two-strings-ii/4154-permutation-difference-between-two-strings-ii.py) |

### Binary-Search

| # | Problem | Difficulty | Docs | Visualization | Solution |
| :---: | :--- | :---: | :---: | :---: | :---: |
| 33 | Search in Rotated Sorted Array | Medium | [Guide](./Binary-Search/0033-search-in-rotated-sorted-array/README.md) | [Interactive](./Binary-Search/0033-search-in-rotated-sorted-array/visualization.html) | [C++](./Binary-Search/0033-search-in-rotated-sorted-array/0033-search-in-rotated-sorted-array.cpp) |
| 34 | Find First and Last Position of Element in Sorted Array | Medium | [Guide](./Binary-Search/0034-find-first-and-last-position-of-element-in-sorted-array/README.md) | Mermaid | [C++](./Binary-Search/0034-find-first-and-last-position-of-element-in-sorted-array/0034-find-first-and-last-position-of-element-in-sorted-array.cpp) |
| 35 | Search Insert Position | Easy | [Guide](./Binary-Search/0035-search-insert-position/README.md) | Mermaid | [C++](./Binary-Search/0035-search-insert-position/0035-search-insert-position.cpp) |
| 153 | Find Minimum in Rotated Sorted Array | Medium | [Guide](./Binary-Search/0153-find-minimum-in-rotated-sorted-array/README.md) | Mermaid | [C++](./Binary-Search/0153-find-minimum-in-rotated-sorted-array/0153-find-minimum-in-rotated-sorted-array.cpp) |
| 154 | Find Minimum in Rotated Sorted Array II | Hard | [Guide](./Binary-Search/0154-find-minimum-in-rotated-sorted-array-ii/README.md) | Mermaid | [C++](./Binary-Search/0154-find-minimum-in-rotated-sorted-array-ii/0154-find-minimum-in-rotated-sorted-array-ii.cpp) |
| 162 | Find Peak Element | Medium | [Guide](./Binary-Search/0162-find-peak-element/README.md) | Mermaid | [C++](./Binary-Search/0162-find-peak-element/0162-find-peak-element.cpp) |
| 363 | Max Sum of Rectangle No Larger Than K | Hard | [Guide](./Binary-Search/0363-max-sum-of-rectangle-no-larger-than-k/README.md) | Mermaid | [C++](./Binary-Search/0363-max-sum-of-rectangle-no-larger-than-k/0363-max-sum-of-rectangle-no-larger-than-k.cpp) |
| 378 | Kth Smallest Element in a Sorted Matrix | Medium | [Guide](./Binary-Search/0378-kth-smallest-element-in-a-sorted-matrix/README.md) | Mermaid | [C++](./Binary-Search/0378-kth-smallest-element-in-a-sorted-matrix/0378-kth-smallest-element-in-a-sorted-matrix.cpp) |
| 704 | Binary Search | Easy | [Guide](./Binary-Search/0704-binary-search/README.md) | [Interactive](./Binary-Search/0704-binary-search/visualization.html) | [C++](./Binary-Search/0704-binary-search/0704-binary-search.cpp) |
| 1201 | Ugly Number III | Medium | [Guide](./Binary-Search/1201-ugly-number-iii/README.md) | [Interactive](./Binary-Search/1201-ugly-number-iii/visualization.html) | [C++](./Binary-Search/1201-ugly-number-iii/1201-ugly-number-iii.cpp) |
| 1268 | Search Suggestions System | Medium | [Guide](./Binary-Search/1268-search-suggestions-system/README.md) | Mermaid | [C++](./Binary-Search/1268-search-suggestions-system/1268-search-suggestions-system.cpp) |

### Linked-List

| # | Problem | Difficulty | Docs | Visualization | Solution |
| :---: | :--- | :---: | :---: | :---: | :---: |
| 2 | Add Two Numbers | Medium | [Guide](./Linked-List/0002-add-two-numbers/README.md) | [Interactive](./Linked-List/0002-add-two-numbers/visualization.html) | [C++](./Linked-List/0002-add-two-numbers/0002-add-two-numbers.cpp) |
| 23 | Merge k Sorted Lists | Hard | [Guide](./Linked-List/0023-merge-k-sorted-lists/README.md) | Mermaid | [C++](./Linked-List/0023-merge-k-sorted-lists/0023-merge-k-sorted-lists.cpp) |
| 24 | Swap Nodes in Pairs | Medium | [Guide](./Linked-List/0024-swap-nodes-in-pairs/README.md) | [Interactive](./Linked-List/0024-swap-nodes-in-pairs/visualization.html) | [C++](./Linked-List/0024-swap-nodes-in-pairs/0024-swap-nodes-in-pairs.cpp) |
| 141 | Linked List Cycle | Easy | [Guide](./Linked-List/0141-linked-list-cycle/README.md) | [Interactive](./Linked-List/0141-linked-list-cycle/visualization.html) | [C++](./Linked-List/0141-linked-list-cycle/0141-linked-list-cycle.cpp) |
| 148 | Sort List | Medium | [Guide](./Linked-List/0148-sort-list/README.md) | Mermaid | [C++](./Linked-List/0148-sort-list/0148-sort-list.cpp) |
| 328 | Odd Even Linked List | Medium | [Guide](./Linked-List/0328-odd-even-linked-list/README.md) | Mermaid | [C++](./Linked-List/0328-odd-even-linked-list/0328-odd-even-linked-list.cpp) |
| 2058 | Find the Minimum and Maximum Number of Nodes Between Critical Points | Medium | [Guide](./Linked-List/2058-find-the-minimum-and-maximum-number-of-nodes-between-critical-points/README.md) | Mermaid | [C++](./Linked-List/2058-find-the-minimum-and-maximum-number-of-nodes-between-critical-points/2058-find-the-minimum-and-maximum-number-of-nodes-between-critical-points.cpp) |

### Stack-and-Queue

| # | Problem | Difficulty | Docs | Visualization | Solution |
| :---: | :--- | :---: | :---: | :---: | :---: |
| 20 | Valid Parentheses | Easy | [Guide](./Stack-and-Queue/0020-valid-parentheses/README.md) | [Interactive](./Stack-and-Queue/0020-valid-parentheses/visualization.html) | [C++](./Stack-and-Queue/0020-valid-parentheses/0020-valid-parentheses.cpp) |
| 84 | Largest Rectangle in Histogram | Hard | [Guide](./Stack-and-Queue/0084-largest-rectangle-in-histogram/README.md) | [Interactive](./Stack-and-Queue/0084-largest-rectangle-in-histogram/visualization.html) | [C++](./Stack-and-Queue/0084-largest-rectangle-in-histogram/0084-largest-rectangle-in-histogram.cpp) |
| 155 | Min Stack | Medium | [Guide](./Stack-and-Queue/0155-min-stack/README.md) | Mermaid | [C++](./Stack-and-Queue/0155-min-stack/0155-min-stack.cpp) |
| 496 | Next Greater Element I | Easy | [Guide](./Stack-and-Queue/0496-next-greater-element-i/README.md) | Mermaid | [C++](./Stack-and-Queue/0496-next-greater-element-i/0496-next-greater-element-i.cpp) |
| 503 | Next Greater Element II | Medium | [Guide](./Stack-and-Queue/0503-next-greater-element-ii/README.md) | Mermaid | [C++](./Stack-and-Queue/0503-next-greater-element-ii/0503-next-greater-element-ii.cpp) |
| 739 | Daily Temperatures | Medium | [Guide](./Stack-and-Queue/0739-daily-temperatures/README.md) | [Interactive](./Stack-and-Queue/0739-daily-temperatures/visualization.html) · [GIF](./Stack-and-Queue/0739-daily-temperatures/visual.gif) | [C++](./Stack-and-Queue/0739-daily-temperatures/0739-daily-temperatures.cpp) |
| 907 | Sum of Subarray Minimums | Medium | [Guide](./Stack-and-Queue/0907-sum-of-subarray-minimums/README.md) | Mermaid | [C++](./Stack-and-Queue/0907-sum-of-subarray-minimums/0907-sum-of-subarray-minimums.cpp) |
| 1614 | Maximum Nesting Depth of the Parentheses | Easy | [Guide](./Stack-and-Queue/1614-maximum-nesting-depth-of-the-parentheses/README.md) | Mermaid | [C++](./Stack-and-Queue/1614-maximum-nesting-depth-of-the-parentheses/1614-maximum-nesting-depth-of-the-parentheses.cpp) |
| 2104 | Sum of Subarray Ranges | Medium | [Guide](./Stack-and-Queue/2104-sum-of-subarray-ranges/README.md) | Mermaid | [C++](./Stack-and-Queue/2104-sum-of-subarray-ranges/2104-sum-of-subarray-ranges.cpp) |
| 3174 | Clear Digits | Easy | [Guide](./Stack-and-Queue/3174-clear-digits/README.md) | Mermaid | [C++](./Stack-and-Queue/3174-clear-digits/3174-clear-digits.cpp) |
| 3561 | Resulting String After Adjacent Removals | Medium | [Guide](./Stack-and-Queue/3561-resulting-string-after-adjacent-removals/README.md) | Mermaid | [C++](./Stack-and-Queue/3561-resulting-string-after-adjacent-removals/3561-resulting-string-after-adjacent-removals.cpp) |

### Trees

| # | Problem | Difficulty | Docs | Visualization | Solution |
| :---: | :--- | :---: | :---: | :---: | :---: |
| 94 | Binary Tree Inorder Traversal | Easy | [Guide](./Trees/0094-binary-tree-inorder-traversal/README.md) | Mermaid | [C++](./Trees/0094-binary-tree-inorder-traversal/0094-binary-tree-inorder-traversal.cpp) |
| 98 | Validate Binary Search Tree | Medium | [Guide](./Trees/0098-validate-binary-search-tree/README.md) | [Interactive](./Trees/0098-validate-binary-search-tree/visualization.html) | [C++](./Trees/0098-validate-binary-search-tree/0098-validate-binary-search-tree.cpp) |
| 99 | Recover Binary Search Tree | Medium | [Guide](./Trees/0099-recover-binary-search-tree/README.md) | Mermaid | [C++](./Trees/0099-recover-binary-search-tree/0099-recover-binary-search-tree.cpp) |
| 100 | Same Tree | Easy | [Guide](./Trees/0100-same-tree/README.md) | Mermaid | [C++](./Trees/0100-same-tree/0100-same-tree.cpp) |
| 104 | Maximum Depth of Binary Tree | Easy | [Guide](./Trees/0104-maximum-depth-of-binary-tree/README.md) | Mermaid | [C++](./Trees/0104-maximum-depth-of-binary-tree/0104-maximum-depth-of-binary-tree.cpp) |
| 111 | Minimum Depth of Binary Tree | Easy | [Guide](./Trees/0111-minimum-depth-of-binary-tree/README.md) | Mermaid | [C++](./Trees/0111-minimum-depth-of-binary-tree/0111-minimum-depth-of-binary-tree.cpp) |
| 124 | Binary Tree Maximum Path Sum | Hard | [Guide](./Trees/0124-binary-tree-maximum-path-sum/README.md) | [Interactive](./Trees/0124-binary-tree-maximum-path-sum/visualization.html) | [C++](./Trees/0124-binary-tree-maximum-path-sum/0124-binary-tree-maximum-path-sum.cpp) |
| 144 | Binary Tree Preorder Traversal | Easy | [Guide](./Trees/0144-binary-tree-preorder-traversal/README.md) | Mermaid | [C++](./Trees/0144-binary-tree-preorder-traversal/0144-binary-tree-preorder-traversal.cpp) |
| 145 | Binary Tree Postorder Traversal | Easy | [Guide](./Trees/0145-binary-tree-postorder-traversal/README.md) | Mermaid | [C++](./Trees/0145-binary-tree-postorder-traversal/0145-binary-tree-postorder-traversal.cpp) |
| 226 | Invert Binary Tree | Easy | [Guide](./Trees/0226-invert-binary-tree/README.md) | [Interactive](./Trees/0226-invert-binary-tree/visualization.html) | [C++](./Trees/0226-invert-binary-tree/0226-invert-binary-tree.cpp) |
| 230 | Kth Smallest Element in a BST | Medium | [Guide](./Trees/0230-kth-smallest-element-in-a-bst/README.md) | Mermaid | [C++](./Trees/0230-kth-smallest-element-in-a-bst/0230-kth-smallest-element-in-a-bst.cpp) |
| 450 | Delete Node in a BST | Medium | [Guide](./Trees/0450-delete-node-in-a-bst/README.md) | [Interactive](./Trees/0450-delete-node-in-a-bst/visualization.html) | [C++](./Trees/0450-delete-node-in-a-bst/0450-delete-node-in-a-bst.cpp) |
| 543 | Diameter of Binary Tree | Easy | [Guide](./Trees/0543-diameter-of-binary-tree/README.md) | [Interactive](./Trees/0543-diameter-of-binary-tree/visualization.html) | [C++](./Trees/0543-diameter-of-binary-tree/0543-diameter-of-binary-tree.cpp) |
| 700 | Search in a Binary Search Tree | Easy | [Guide](./Trees/0700-search-in-a-binary-search-tree/README.md) | Mermaid | [C++](./Trees/0700-search-in-a-binary-search-tree/0700-search-in-a-binary-search-tree.cpp) |
| 701 | Insert into a Binary Search Tree | Medium | [Guide](./Trees/0701-insert-into-a-binary-search-tree/README.md) | Mermaid | [C++](./Trees/0701-insert-into-a-binary-search-tree/0701-insert-into-a-binary-search-tree.cpp) |
| 1382 | Balance a Binary Search Tree | Medium | [Guide](./Trees/1382-balance-a-binary-search-tree/README.md) | Mermaid | [C++](./Trees/1382-balance-a-binary-search-tree/1382-balance-a-binary-search-tree.cpp) |

### Graphs

| # | Problem | Difficulty | Docs | Visualization | Solution |
| :---: | :--- | :---: | :---: | :---: | :---: |
| 126 | Word Ladder II | Hard | [Guide](./Graphs/0126-word-ladder-ii/README.md) | Mermaid | [C++](./Graphs/0126-word-ladder-ii/0126-word-ladder-ii.cpp) |
| 127 | Word Ladder | Hard | [Guide](./Graphs/0127-word-ladder/README.md) | Mermaid | [C++](./Graphs/0127-word-ladder/0127-word-ladder.cpp) |
| 133 | Clone Graph | Medium | [Guide](./Graphs/0133-clone-graph/README.md) | Mermaid | [C++](./Graphs/0133-clone-graph/0133-clone-graph.cpp) |
| 200 | Number of Islands | Medium | [Guide](./Graphs/0200-number-of-islands/README.md) | [Interactive](./Graphs/0200-number-of-islands/visualization.html) · [GIF](./Graphs/0200-number-of-islands/visual.gif) | [C++](./Graphs/0200-number-of-islands/0200-number-of-islands.cpp) |
| 207 | Course Schedule | Medium | [Guide](./Graphs/0207-course-schedule/README.md) | [Interactive](./Graphs/0207-course-schedule/visualization.html) | [C++](./Graphs/0207-course-schedule/0207-course-schedule.cpp) |
| 210 | Course Schedule II | Medium | [Guide](./Graphs/0210-course-schedule-ii/README.md) | Mermaid | [C++](./Graphs/0210-course-schedule-ii/0210-course-schedule-ii.cpp) |
| 684 | Redundant Connection | Medium | [Guide](./Graphs/0684-redundant-connection/README.md) | [Interactive](./Graphs/0684-redundant-connection/visualization.html) | [C++](./Graphs/0684-redundant-connection/0684-redundant-connection.cpp) |
| 695 | Max Area of Island | Medium | [Guide](./Graphs/0695-max-area-of-island/README.md) | Mermaid | [C++](./Graphs/0695-max-area-of-island/0695-max-area-of-island.cpp) |
| 733 | Flood Fill | Easy | [Guide](./Graphs/0733-flood-fill/README.md) | Mermaid | [C++](./Graphs/0733-flood-fill/0733-flood-fill.cpp) |
| 743 | Network Delay Time | Medium | [Guide](./Graphs/0743-network-delay-time/README.md) | [Interactive](./Graphs/0743-network-delay-time/visualization.html) · [GIF](./Graphs/0743-network-delay-time/visual.gif) | [C++](./Graphs/0743-network-delay-time/0743-network-delay-time.cpp) |
| 787 | Cheapest Flights Within K Stops | Medium | [Guide](./Graphs/0787-cheapest-flights-within-k-stops/README.md) | Mermaid | [C++](./Graphs/0787-cheapest-flights-within-k-stops/0787-cheapest-flights-within-k-stops.cpp) |
| 802 | Find Eventual Safe States | Medium | [Guide](./Graphs/0802-find-eventual-safe-states/README.md) | Mermaid | [C++](./Graphs/0802-find-eventual-safe-states/0802-find-eventual-safe-states.cpp) |
| 994 | Rotting Oranges | Medium | [Guide](./Graphs/0994-rotting-oranges/README.md) | [Interactive](./Graphs/0994-rotting-oranges/visualization.html) · [GIF](./Graphs/0994-rotting-oranges/visual.gif) | [C++](./Graphs/0994-rotting-oranges/0994-rotting-oranges.cpp) |
| 1202 | Smallest String With Swaps | Medium | [Guide](./Graphs/1202-smallest-string-with-swaps/README.md) | Mermaid | [C++](./Graphs/1202-smallest-string-with-swaps/1202-smallest-string-with-swaps.cpp) |
| 1203 | Sort Items by Groups Respecting Dependencies | Hard | [Guide](./Graphs/1203-sort-items-by-groups-respecting-dependencies/README.md) | Mermaid | [C++](./Graphs/1203-sort-items-by-groups-respecting-dependencies/1203-sort-items-by-groups-respecting-dependencies.cpp) |
| 1584 | Min Cost to Connect All Points | Medium | [Guide](./Graphs/1584-min-cost-to-connect-all-points/README.md) | Mermaid | [C++](./Graphs/1584-min-cost-to-connect-all-points/1584-min-cost-to-connect-all-points.cpp) |
| 1631 | Path With Minimum Effort | Medium | [Guide](./Graphs/1631-path-with-minimum-effort/README.md) | Mermaid | [C++](./Graphs/1631-path-with-minimum-effort/1631-path-with-minimum-effort.cpp) |
| 1971 | Find if Path Exists in Graph | Easy | [Guide](./Graphs/1971-find-if-path-exists-in-graph/README.md) | Mermaid | [C++](./Graphs/1971-find-if-path-exists-in-graph/1971-find-if-path-exists-in-graph.cpp) |
| 2076 | Process Restricted Friend Requests | Hard | [Guide](./Graphs/2076-process-restricted-friend-requests/README.md) | Mermaid | [C++](./Graphs/2076-process-restricted-friend-requests/2076-process-restricted-friend-requests.cpp) |
| 2097 | Valid Arrangement of Pairs | Hard | [Guide](./Graphs/2097-valid-arrangement-of-pairs/README.md) | Mermaid | [C++](./Graphs/2097-valid-arrangement-of-pairs/2097-valid-arrangement-of-pairs.cpp) |
| 3310 | Remove Methods From Project | Medium | [Guide](./Graphs/3310-remove-methods-from-project/README.md) | Mermaid | [C++](./Graphs/3310-remove-methods-from-project/3310-remove-methods-from-project.cpp) |
| 3568 | Minimum Moves to Clean the Classroom | Medium | [Guide](./Graphs/3568-minimum-moves-to-clean-the-classroom/README.md) | Mermaid | [C++](./Graphs/3568-minimum-moves-to-clean-the-classroom/3568-minimum-moves-to-clean-the-classroom.cpp) |
| 3970 | Shortest Path With At Most K Consecutive Identical Characters | Medium | [Guide](./Graphs/3970-shortest-path-with-at-most-k-consecutive-identical-characters/README.md) | Mermaid | [C++](./Graphs/3970-shortest-path-with-at-most-k-consecutive-identical-characters/3970-shortest-path-with-at-most-k-consecutive-identical-characters.cpp) |

### Dynamic-Programming

| # | Problem | Difficulty | Docs | Visualization | Solution |
| :---: | :--- | :---: | :---: | :---: | :---: |
| 10 | Regular Expression Matching | Hard | [Guide](./Dynamic-Programming/0010-regular-expression-matching/README.md) | Mermaid | [C++](./Dynamic-Programming/0010-regular-expression-matching/0010-regular-expression-matching.cpp) |
| 53 | Maximum Subarray | Medium | [Guide](./Dynamic-Programming/0053-maximum-subarray/README.md) | [Interactive](./Dynamic-Programming/0053-maximum-subarray/visualization.html) | [C++](./Dynamic-Programming/0053-maximum-subarray/0053-maximum-subarray.cpp) |
| 62 | Unique Paths | Medium | [Guide](./Dynamic-Programming/0062-unique-paths/README.md) | [Interactive](./Dynamic-Programming/0062-unique-paths/visualization.html) | [C++](./Dynamic-Programming/0062-unique-paths/0062-unique-paths.cpp) |
| 64 | Minimum Path Sum | Medium | [Guide](./Dynamic-Programming/0064-minimum-path-sum/README.md) | [Interactive](./Dynamic-Programming/0064-minimum-path-sum/visualization.html) | [C++](./Dynamic-Programming/0064-minimum-path-sum/0064-minimum-path-sum.cpp) |
| 70 | Climbing Stairs | Easy | [Guide](./Dynamic-Programming/0070-climbing-stairs/README.md) | Mermaid | [C++](./Dynamic-Programming/0070-climbing-stairs/0070-climbing-stairs.cpp) |
| 72 | Edit Distance | Medium | [Guide](./Dynamic-Programming/0072-edit-distance/README.md) | [Interactive](./Dynamic-Programming/0072-edit-distance/visualization.html) | [C++](./Dynamic-Programming/0072-edit-distance/0072-edit-distance.cpp) |
| 96 | Unique Binary Search Trees | Medium | [Guide](./Dynamic-Programming/0096-unique-binary-search-trees/README.md) | Mermaid | [C++](./Dynamic-Programming/0096-unique-binary-search-trees/0096-unique-binary-search-trees.cpp) |
| 97 | Interleaving String | Medium | [Guide](./Dynamic-Programming/0097-interleaving-string/README.md) | Mermaid | [C++](./Dynamic-Programming/0097-interleaving-string/0097-interleaving-string.cpp) |
| 115 | Distinct Subsequences | Hard | [Guide](./Dynamic-Programming/0115-distinct-subsequences/README.md) | Mermaid | [C++](./Dynamic-Programming/0115-distinct-subsequences/0115-distinct-subsequences.cpp) |
| 123 | Best Time to Buy and Sell Stock III | Hard | [Guide](./Dynamic-Programming/0123-best-time-to-buy-and-sell-stock-iii/README.md) | Mermaid | [C++](./Dynamic-Programming/0123-best-time-to-buy-and-sell-stock-iii/0123-best-time-to-buy-and-sell-stock-iii.cpp) |
| 132 | Palindrome Partitioning II | Hard | [Guide](./Dynamic-Programming/0132-palindrome-partitioning-ii/README.md) | Mermaid | [C++](./Dynamic-Programming/0132-palindrome-partitioning-ii/0132-palindrome-partitioning-ii.cpp) |
| 139 | Word Break | Medium | [Guide](./Dynamic-Programming/0139-word-break/README.md) | Mermaid | [C++](./Dynamic-Programming/0139-word-break/0139-word-break.cpp) |
| 140 | Word Break II | Hard | [Guide](./Dynamic-Programming/0140-word-break-ii/README.md) | Mermaid | [C++](./Dynamic-Programming/0140-word-break-ii/0140-word-break-ii.cpp) |
| 174 | Dungeon Game | Hard | [Guide](./Dynamic-Programming/0174-dungeon-game/README.md) | Mermaid | [C++](./Dynamic-Programming/0174-dungeon-game/0174-dungeon-game.cpp) |
| 198 | House Robber | Medium | [Guide](./Dynamic-Programming/0198-house-robber/README.md) | [Interactive](./Dynamic-Programming/0198-house-robber/visualization.html) · [GIF](./Dynamic-Programming/0198-house-robber/visual.gif) | [C++](./Dynamic-Programming/0198-house-robber/0198-house-robber.cpp) |
| 213 | House Robber II | Medium | [Guide](./Dynamic-Programming/0213-house-robber-ii/README.md) | Mermaid | [C++](./Dynamic-Programming/0213-house-robber-ii/0213-house-robber-ii.cpp) |
| 300 | Longest Increasing Subsequence | Medium | [Guide](./Dynamic-Programming/0300-longest-increasing-subsequence/README.md) | [Interactive](./Dynamic-Programming/0300-longest-increasing-subsequence/visualization.html) · [GIF](./Dynamic-Programming/0300-longest-increasing-subsequence/visual.gif) | [C++](./Dynamic-Programming/0300-longest-increasing-subsequence/0300-longest-increasing-subsequence.cpp) |
| 312 | Burst Balloons | Hard | [Guide](./Dynamic-Programming/0312-burst-balloons/README.md) | Mermaid | [C++](./Dynamic-Programming/0312-burst-balloons/0312-burst-balloons.cpp) |
| 322 | Coin Change | Medium | [Guide](./Dynamic-Programming/0322-coin-change/README.md) | [Interactive](./Dynamic-Programming/0322-coin-change/visualization.html) | [C++](./Dynamic-Programming/0322-coin-change/0322-coin-change.cpp) |
| 329 | Longest Increasing Path in a Matrix | Hard | [Guide](./Dynamic-Programming/0329-longest-increasing-path-in-a-matrix/README.md) | Mermaid | [C++](./Dynamic-Programming/0329-longest-increasing-path-in-a-matrix/0329-longest-increasing-path-in-a-matrix.cpp) |
| 376 | Wiggle Subsequence | Medium | [Guide](./Dynamic-Programming/0376-wiggle-subsequence/README.md) | Mermaid | [C++](./Dynamic-Programming/0376-wiggle-subsequence/0376-wiggle-subsequence.cpp) |
| 416 | Partition Equal Subset Sum | Medium | [Guide](./Dynamic-Programming/0416-partition-equal-subset-sum/README.md) | [Interactive](./Dynamic-Programming/0416-partition-equal-subset-sum/visualization.html) | [C++](./Dynamic-Programming/0416-partition-equal-subset-sum/0416-partition-equal-subset-sum.cpp) |
| 472 | Concatenated Words | Hard | [Guide](./Dynamic-Programming/0472-concatenated-words/README.md) | Mermaid | [C++](./Dynamic-Programming/0472-concatenated-words/0472-concatenated-words.cpp) |
| 474 | Ones and Zeroes | Medium | [Guide](./Dynamic-Programming/0474-ones-and-zeroes/README.md) | Mermaid | [C++](./Dynamic-Programming/0474-ones-and-zeroes/0474-ones-and-zeroes.cpp) |
| 494 | Target Sum | Medium | [Guide](./Dynamic-Programming/0494-target-sum/README.md) | Mermaid | [C++](./Dynamic-Programming/0494-target-sum/0494-target-sum.cpp) |
| 516 | Longest Palindromic Subsequence | Medium | [Guide](./Dynamic-Programming/0516-longest-palindromic-subsequence/README.md) | Mermaid | [C++](./Dynamic-Programming/0516-longest-palindromic-subsequence/0516-longest-palindromic-subsequence.cpp) |
| 518 | Coin Change II | Medium | [Guide](./Dynamic-Programming/0518-coin-change-ii/README.md) | Mermaid | [C++](./Dynamic-Programming/0518-coin-change-ii/0518-coin-change-ii.cpp) |
| 546 | Remove Boxes | Hard | [Guide](./Dynamic-Programming/0546-remove-boxes/README.md) | Mermaid | [C++](./Dynamic-Programming/0546-remove-boxes/0546-remove-boxes.cpp) |
| 1143 | Longest Common Subsequence | Medium | [Guide](./Dynamic-Programming/1143-longest-common-subsequence/README.md) | [Interactive](./Dynamic-Programming/1143-longest-common-subsequence/visualization.html) · [GIF](./Dynamic-Programming/1143-longest-common-subsequence/visual.gif) | [C++](./Dynamic-Programming/1143-longest-common-subsequence/1143-longest-common-subsequence.cpp) |
| 1723 | Find Minimum Time to Finish All Jobs | Hard | [Guide](./Dynamic-Programming/1723-find-minimum-time-to-finish-all-jobs/README.md) | Mermaid | [C++](./Dynamic-Programming/1723-find-minimum-time-to-finish-all-jobs/1723-find-minimum-time-to-finish-all-jobs.cpp) |
| 1879 | Minimum XOR Sum of Two Arrays | Hard | [Guide](./Dynamic-Programming/1879-minimum-xor-sum-of-two-arrays/README.md) | Mermaid | [C++](./Dynamic-Programming/1879-minimum-xor-sum-of-two-arrays/1879-minimum-xor-sum-of-two-arrays.cpp) |
| 2060 | Check if an Original String Exists Given Two Encoded Strings | Hard | [Guide](./Dynamic-Programming/2060-check-if-an-original-string-exists-given-two-encoded-strings/README.md) | Mermaid | [C++](./Dynamic-Programming/2060-check-if-an-original-string-exists-given-two-encoded-strings/2060-check-if-an-original-string-exists-given-two-encoded-strings.cpp) |
| 2088 | Count Fertile Pyramids in a Land | Hard | [Guide](./Dynamic-Programming/2088-count-fertile-pyramids-in-a-land/README.md) | Mermaid | [C++](./Dynamic-Programming/2088-count-fertile-pyramids-in-a-land/2088-count-fertile-pyramids-in-a-land.cpp) |
| 2262 | Total Appeal of A String | Hard | [Guide](./Dynamic-Programming/2262-total-appeal-of-a-string/README.md) | Mermaid | [C++](./Dynamic-Programming/2262-total-appeal-of-a-string/2262-total-appeal-of-a-string.cpp) |
| 3500 | Minimum Cost to Divide Array Into Subarrays | Hard | [Guide](./Dynamic-Programming/3500-minimum-cost-to-divide-array-into-subarrays/README.md) | Mermaid | [C++](./Dynamic-Programming/3500-minimum-cost-to-divide-array-into-subarrays/3500-minimum-cost-to-divide-array-into-subarrays.cpp) |
| 3524 | Find X Value of Array I | Medium | [Guide](./Dynamic-Programming/3524-find-x-value-of-array-i/README.md) | Mermaid | [C++](./Dynamic-Programming/3524-find-x-value-of-array-i/3524-find-x-value-of-array-i.cpp) |
| 3530 | Maximum Profit from Valid Topological Order in DAG | Hard | [Guide](./Dynamic-Programming/3530-maximum-profit-from-valid-topological-order-in-dag/README.md) | [GIF](./Dynamic-Programming/3530-maximum-profit-from-valid-topological-order-in-dag/visual.gif) | [C++](./Dynamic-Programming/3530-maximum-profit-from-valid-topological-order-in-dag/3530-maximum-profit-from-valid-topological-order-in-dag.cpp) |
| 3665 | Twisted Mirror Path Count | Medium | [Guide](./Dynamic-Programming/3665-twisted-mirror-path-count/README.md) | Mermaid | [C++](./Dynamic-Programming/3665-twisted-mirror-path-count/3665-twisted-mirror-path-count.cpp) |
| 3693 | Climbing Stairs II | Medium | [Guide](./Dynamic-Programming/3693-climbing-stairs-ii/README.md) | Mermaid | [C++](./Dynamic-Programming/3693-climbing-stairs-ii/3693-climbing-stairs-ii.cpp) |
| 3738 | Longest Non-Decreasing Subarray After Replacing at Most One Element | Medium | [Guide](./Dynamic-Programming/3738-longest-non-decreasing-subarray-after-replacing-at-most-one-element/README.md) | Mermaid | [C++](./Dynamic-Programming/3738-longest-non-decreasing-subarray-after-replacing-at-most-one-element/3738-longest-non-decreasing-subarray-after-replacing-at-most-one-element.cpp) |

### Greedy

| # | Problem | Difficulty | Docs | Visualization | Solution |
| :---: | :--- | :---: | :---: | :---: | :---: |
| 45 | Jump Game II | Medium | [Guide](./Greedy/0045-jump-game-ii/README.md) | [Interactive](./Greedy/0045-jump-game-ii/visualization.html) · [GIF](./Greedy/0045-jump-game-ii/visual.gif) | [C++](./Greedy/0045-jump-game-ii/0045-jump-game-ii.cpp) |
| 55 | Jump Game | Medium | [Guide](./Greedy/0055-jump-game/README.md) | Mermaid | [C++](./Greedy/0055-jump-game/0055-jump-game.cpp) |
| 135 | Candy | Hard | [Guide](./Greedy/0135-candy/README.md) | [Interactive](./Greedy/0135-candy/visualization.html) | [C++](./Greedy/0135-candy/0135-candy.cpp) |
| 330 | Patching Array | Hard | [Guide](./Greedy/0330-patching-array/README.md) | Mermaid | [C++](./Greedy/0330-patching-array/0330-patching-array.cpp) |
| 435 | Non-overlapping Intervals | Medium | [Guide](./Greedy/0435-non-overlapping-intervals/README.md) | [Interactive](./Greedy/0435-non-overlapping-intervals/visualization.html) | [C++](./Greedy/0435-non-overlapping-intervals/0435-non-overlapping-intervals.cpp) |
| 452 | Minimum Number of Arrows to Burst Balloons | Medium | [Guide](./Greedy/0452-minimum-number-of-arrows-to-burst-balloons/README.md) | Mermaid | [C++](./Greedy/0452-minimum-number-of-arrows-to-burst-balloons/0452-minimum-number-of-arrows-to-burst-balloons.cpp) |
| 561 | Array Partition | Easy | [Guide](./Greedy/0561-array-partition/README.md) | Mermaid | [C++](./Greedy/0561-array-partition/0561-array-partition.cpp) |
| 2086 | Minimum Number of Food Buckets to Feed the Hamsters | Medium | [Guide](./Greedy/2086-minimum-number-of-food-buckets-to-feed-the-hamsters/README.md) | Mermaid | [C++](./Greedy/2086-minimum-number-of-food-buckets-to-feed-the-hamsters/2086-minimum-number-of-food-buckets-to-feed-the-hamsters.cpp) |
| 2091 | Removing Minimum and Maximum From Array | Medium | [Guide](./Greedy/2091-removing-minimum-and-maximum-from-array/README.md) | Mermaid | [C++](./Greedy/2091-removing-minimum-and-maximum-from-array/2091-removing-minimum-and-maximum-from-array.cpp) |
| 3545 | Minimum Deletions for At Most K Distinct Characters | Easy | [Guide](./Greedy/3545-minimum-deletions-for-at-most-k-distinct-characters/README.md) | Mermaid | [C++](./Greedy/3545-minimum-deletions-for-at-most-k-distinct-characters/3545-minimum-deletions-for-at-most-k-distinct-characters.cpp) |
| 3732 | Maximum Product of Three Elements After One Replacement | Medium | [Guide](./Greedy/3732-maximum-product-of-three-elements-after-one-replacement/README.md) | Mermaid | [C++](./Greedy/3732-maximum-product-of-three-elements-after-one-replacement/3732-maximum-product-of-three-elements-after-one-replacement.cpp) |

### Backtracking

| # | Problem | Difficulty | Docs | Visualization | Solution |
| :---: | :--- | :---: | :---: | :---: | :---: |
| 37 | Sudoku Solver | Hard | [Guide](./Backtracking/0037-sudoku-solver/README.md) | [Interactive](./Backtracking/0037-sudoku-solver/visualization.html) | [C++](./Backtracking/0037-sudoku-solver/0037-sudoku-solver.cpp) |
| 39 | Combination Sum | Medium | [Guide](./Backtracking/0039-combination-sum/README.md) | Mermaid | [C++](./Backtracking/0039-combination-sum/0039-combination-sum.cpp) |
| 40 | Combination Sum II | Medium | [Guide](./Backtracking/0040-combination-sum-ii/README.md) | Mermaid | [C++](./Backtracking/0040-combination-sum-ii/0040-combination-sum-ii.cpp) |
| 46 | Permutations | Medium | [Guide](./Backtracking/0046-permutations/README.md) | Mermaid | [C++](./Backtracking/0046-permutations/0046-permutations.cpp) |
| 47 | Permutations II | Medium | [Guide](./Backtracking/0047-permutations-ii/README.md) | Mermaid | [C++](./Backtracking/0047-permutations-ii/0047-permutations-ii.cpp) |
| 51 | N-Queens | Hard | [Guide](./Backtracking/0051-n-queens/README.md) | [Interactive](./Backtracking/0051-n-queens/visualization.html) | [C++](./Backtracking/0051-n-queens/0051-n-queens.cpp) |
| 52 | N-Queens II | Hard | [Guide](./Backtracking/0052-n-queens-ii/README.md) | Mermaid | [C++](./Backtracking/0052-n-queens-ii/0052-n-queens-ii.cpp) |
| 78 | Subsets | Medium | [Guide](./Backtracking/0078-subsets/README.md) | [Interactive](./Backtracking/0078-subsets/visualization.html) | [C++](./Backtracking/0078-subsets/0078-subsets.cpp) |
| 212 | Word Search II | Hard | [Guide](./Backtracking/0212-word-search-ii/README.md) | Mermaid | [C++](./Backtracking/0212-word-search-ii/0212-word-search-ii.cpp) |
| 473 | Matchsticks to Square | Medium | [Guide](./Backtracking/0473-matchsticks-to-square/README.md) | Mermaid | [C++](./Backtracking/0473-matchsticks-to-square/0473-matchsticks-to-square.cpp) |
| 698 | Partition to K Equal Sum Subsets | Medium | [Guide](./Backtracking/0698-partition-to-k-equal-sum-subsets/README.md) | Mermaid | [C++](./Backtracking/0698-partition-to-k-equal-sum-subsets/0698-partition-to-k-equal-sum-subsets.cpp) |
| 1096 | Brace Expansion II | Hard | [Guide](./Backtracking/1096-brace-expansion-ii/README.md) | Mermaid | [C++](./Backtracking/1096-brace-expansion-ii/1096-brace-expansion-ii.cpp) |
| 1947 | Maximum Compatibility Score Sum | Medium | [Guide](./Backtracking/1947-maximum-compatibility-score-sum/README.md) | Mermaid | [C++](./Backtracking/1947-maximum-compatibility-score-sum/1947-maximum-compatibility-score-sum.cpp) |

### Sliding-Window

| # | Problem | Difficulty | Docs | Visualization | Solution |
| :---: | :--- | :---: | :---: | :---: | :---: |
| 3 | Longest Substring Without Repeating Characters | Medium | [Guide](./Sliding-Window/0003-longest-substring-without-repeating-characters/README.md) | [Interactive](./Sliding-Window/0003-longest-substring-without-repeating-characters/visualization.html) | [C++](./Sliding-Window/0003-longest-substring-without-repeating-characters/0003-longest-substring-without-repeating-characters.cpp) |
| 30 | Substring with Concatenation of All Words | Hard | [Guide](./Sliding-Window/0030-substring-with-concatenation-of-all-words/README.md) | Mermaid | [C++](./Sliding-Window/0030-substring-with-concatenation-of-all-words/0030-substring-with-concatenation-of-all-words.cpp) |
| 76 | Minimum Window Substring | Hard | [Guide](./Sliding-Window/0076-minimum-window-substring/README.md) | [Interactive](./Sliding-Window/0076-minimum-window-substring/visualization.html) | [C++](./Sliding-Window/0076-minimum-window-substring/0076-minimum-window-substring.cpp) |
| 187 | Repeated DNA Sequences | Medium | [Guide](./Sliding-Window/0187-repeated-dna-sequences/README.md) | Mermaid | [C++](./Sliding-Window/0187-repeated-dna-sequences/0187-repeated-dna-sequences.cpp) |
| 239 | Sliding Window Maximum | Hard | [Guide](./Sliding-Window/0239-sliding-window-maximum/README.md) | [Interactive](./Sliding-Window/0239-sliding-window-maximum/visualization.html) | [C++](./Sliding-Window/0239-sliding-window-maximum/0239-sliding-window-maximum.cpp) |
| 438 | Find All Anagrams in a String | Medium | [Guide](./Sliding-Window/0438-find-all-anagrams-in-a-string/README.md) | Mermaid | [C++](./Sliding-Window/0438-find-all-anagrams-in-a-string/0438-find-all-anagrams-in-a-string.cpp) |
| 2747 | Count Zero Request Servers | Medium | [Guide](./Sliding-Window/2747-count-zero-request-servers/README.md) | Mermaid | [C++](./Sliding-Window/2747-count-zero-request-servers/2747-count-zero-request-servers.cpp) |
| 2904 | Shortest and Lexicographically Smallest Beautiful String | Medium | [Guide](./Sliding-Window/2904-shortest-and-lexicographically-smallest-beautiful-string/README.md) | Mermaid | [C++](./Sliding-Window/2904-shortest-and-lexicographically-smallest-beautiful-string/2904-shortest-and-lexicographically-smallest-beautiful-string.cpp) |
| 3090 | Maximum Length Substring With Two Occurrences | Easy | [Guide](./Sliding-Window/3090-maximum-length-substring-with-two-occurrences/README.md) | Mermaid | [C++](./Sliding-Window/3090-maximum-length-substring-with-two-occurrences/3090-maximum-length-substring-with-two-occurrences.cpp) |
| 3420 | Count Non-Decreasing Subarrays After K Operations | Hard | [Guide](./Sliding-Window/3420-count-non-decreasing-subarrays-after-k-operations/README.md) | Mermaid | [C++](./Sliding-Window/3420-count-non-decreasing-subarrays-after-k-operations/3420-count-non-decreasing-subarrays-after-k-operations.cpp) |

### Two-Pointers

| # | Problem | Difficulty | Docs | Visualization | Solution |
| :---: | :--- | :---: | :---: | :---: | :---: |
| 11 | Container With Most Water | Medium | [Guide](./Two-Pointers/0011-container-with-most-water/README.md) | [Interactive](./Two-Pointers/0011-container-with-most-water/visualization.html) | [C++](./Two-Pointers/0011-container-with-most-water/0011-container-with-most-water.cpp) |
| 18 | 4Sum | Medium | [Guide](./Two-Pointers/0018-4sum/README.md) | Mermaid | [C++](./Two-Pointers/0018-4sum/0018-4sum.cpp) |
| 26 | Remove Duplicates from Sorted Array | Easy | [Guide](./Two-Pointers/0026-remove-duplicates-from-sorted-array/README.md) | Mermaid | [C++](./Two-Pointers/0026-remove-duplicates-from-sorted-array/0026-remove-duplicates-from-sorted-array.cpp) |
| 75 | Sort Colors | Medium | [Guide](./Two-Pointers/0075-sort-colors/README.md) | [Interactive](./Two-Pointers/0075-sort-colors/visualization.html) | [C++](./Two-Pointers/0075-sort-colors/0075-sort-colors.cpp) |
| 88 | Merge Sorted Array | Easy | [Guide](./Two-Pointers/0088-merge-sorted-array/README.md) | Mermaid | [C++](./Two-Pointers/0088-merge-sorted-array/0088-merge-sorted-array.cpp) |
| 167 | Two Sum II - Input Array Is Sorted | Medium | [Guide](./Two-Pointers/0167-two-sum-ii-input-array-is-sorted/README.md) | Mermaid | [C++](./Two-Pointers/0167-two-sum-ii-input-array-is-sorted/0167-two-sum-ii-input-array-is-sorted.cpp) |
| 532 | K-diff Pairs in an Array | Medium | [Guide](./Two-Pointers/0532-k-diff-pairs-in-an-array/README.md) | Mermaid | [C++](./Two-Pointers/0532-k-diff-pairs-in-an-array/0532-k-diff-pairs-in-an-array.cpp) |
| 3983 | Subsequence After One Replacement | Medium | [Guide](./Two-Pointers/3983-subsequence-after-one-replacement/README.md) | Mermaid | [C++](./Two-Pointers/3983-subsequence-after-one-replacement/3983-subsequence-after-one-replacement.cpp) |

### Heap-and-Priority-Queue

| # | Problem | Difficulty | Docs | Visualization | Solution |
| :---: | :--- | :---: | :---: | :---: | :---: |
| 347 | Top K Frequent Elements | Medium | [Guide](./Heap-and-Priority-Queue/0347-top-k-frequent-elements/README.md) | [Interactive](./Heap-and-Priority-Queue/0347-top-k-frequent-elements/visualization.html) | [C++](./Heap-and-Priority-Queue/0347-top-k-frequent-elements/0347-top-k-frequent-elements.cpp) |
| 451 | Sort Characters By Frequency | Medium | [Guide](./Heap-and-Priority-Queue/0451-sort-characters-by-frequency/README.md) | Mermaid | [C++](./Heap-and-Priority-Queue/0451-sort-characters-by-frequency/0451-sort-characters-by-frequency.cpp) |
| 767 | Reorganize String | Medium | [Guide](./Heap-and-Priority-Queue/0767-reorganize-string/README.md) | Mermaid | [C++](./Heap-and-Priority-Queue/0767-reorganize-string/0767-reorganize-string.cpp) |
| 973 | K Closest Points to Origin | Medium | [Guide](./Heap-and-Priority-Queue/0973-k-closest-points-to-origin/README.md) | Mermaid | [C++](./Heap-and-Priority-Queue/0973-k-closest-points-to-origin/0973-k-closest-points-to-origin.cpp) |
| 1046 | Last Stone Weight | Easy | [Guide](./Heap-and-Priority-Queue/1046-last-stone-weight/README.md) | Mermaid | [C++](./Heap-and-Priority-Queue/1046-last-stone-weight/1046-last-stone-weight.cpp) |
| 1464 | Maximum Product of Two Elements in an Array | Easy | [Guide](./Heap-and-Priority-Queue/1464-maximum-product-of-two-elements-in-an-array/README.md) | Mermaid | [C++](./Heap-and-Priority-Queue/1464-maximum-product-of-two-elements-in-an-array/1464-maximum-product-of-two-elements-in-an-array.cpp) |
| 1606 | Find Servers That Handled Most Number of Requests | Hard | [Guide](./Heap-and-Priority-Queue/1606-find-servers-that-handled-most-number-of-requests/README.md) | Mermaid | [C++](./Heap-and-Priority-Queue/1606-find-servers-that-handled-most-number-of-requests/1606-find-servers-that-handled-most-number-of-requests.cpp) |
| 1882 | Process Tasks Using Servers | Medium | [Guide](./Heap-and-Priority-Queue/1882-process-tasks-using-servers/README.md) | Mermaid | [C++](./Heap-and-Priority-Queue/1882-process-tasks-using-servers/1882-process-tasks-using-servers.cpp) |

### Bit-Manipulation

| # | Problem | Difficulty | Docs | Visualization | Solution |
| :---: | :--- | :---: | :---: | :---: | :---: |
| 89 | Gray Code | Medium | [Guide](./Bit-Manipulation/0089-gray-code/README.md) | Mermaid | [C++](./Bit-Manipulation/0089-gray-code/0089-gray-code.cpp) |
| 136 | Single Number | Easy | [Guide](./Bit-Manipulation/0136-single-number/README.md) | Mermaid | [C++](./Bit-Manipulation/0136-single-number/0136-single-number.cpp) |
| 137 | Single Number II | Medium | [Guide](./Bit-Manipulation/0137-single-number-ii/README.md) | [Interactive](./Bit-Manipulation/0137-single-number-ii/visualization.html) | [C++](./Bit-Manipulation/0137-single-number-ii/0137-single-number-ii.cpp) |
| 371 | Sum of Two Integers | Medium | [Guide](./Bit-Manipulation/0371-sum-of-two-integers/README.md) | Mermaid | [C++](./Bit-Manipulation/0371-sum-of-two-integers/0371-sum-of-two-integers.cpp) |
| 672 | Bulb Switcher II | Medium | [Guide](./Bit-Manipulation/0672-bulb-switcher-ii/README.md) | Mermaid | [C++](./Bit-Manipulation/0672-bulb-switcher-ii/0672-bulb-switcher-ii.cpp) |
| 3702 | Longest Subsequence With Non-Zero Bitwise XOR | Medium | [Guide](./Bit-Manipulation/3702-longest-subsequence-with-non-zero-bitwise-xor/README.md) | Mermaid | [C++](./Bit-Manipulation/3702-longest-subsequence-with-non-zero-bitwise-xor/3702-longest-subsequence-with-non-zero-bitwise-xor.cpp) |
| 4155 | Number of Subarrays With Bitwise AND Equal to GCD I | Medium | [Guide](./Bit-Manipulation/4155-number-of-subarrays-with-bitwise-and-equal-to-gcd-i/README.md) | Mermaid | [Python3](./Bit-Manipulation/4155-number-of-subarrays-with-bitwise-and-equal-to-gcd-i/4155-number-of-subarrays-with-bitwise-and-equal-to-gcd-i.py) |
| 4156 | Number of Subarrays With Bitwise AND Equal to GCD II | Hard | [Guide](./Bit-Manipulation/4156-number-of-subarrays-with-bitwise-and-equal-to-gcd-ii/README.md) | Mermaid | [C++](./Bit-Manipulation/4156-number-of-subarrays-with-bitwise-and-equal-to-gcd-ii/4156-number-of-subarrays-with-bitwise-and-equal-to-gcd-ii.cpp) |

### Math

| # | Problem | Difficulty | Docs | Visualization | Solution |
| :---: | :--- | :---: | :---: | :---: | :---: |
| 7 | Reverse Integer | Medium | [Guide](./Math/0007-reverse-integer/README.md) | Mermaid | [C++](./Math/0007-reverse-integer/0007-reverse-integer.cpp) |
| 9 | Palindrome Number | Easy | [Guide](./Math/0009-palindrome-number/README.md) | Mermaid | [Rust](./Math/0009-palindrome-number/0009-palindrome-number.rs) |
| 43 | Multiply Strings | Medium | [Guide](./Math/0043-multiply-strings/README.md) | Mermaid | [C++](./Math/0043-multiply-strings/0043-multiply-strings.cpp) |
| 50 | Pow(x, n) | Medium | [Guide](./Math/0050-powx-n/README.md) | Mermaid | [C++](./Math/0050-powx-n/0050-powx-n.cpp) |
| 149 | Max Points on a Line | Hard | [Guide](./Math/0149-max-points-on-a-line/README.md) | Mermaid | [C++](./Math/0149-max-points-on-a-line/0149-max-points-on-a-line.cpp) |
| 292 | Nim Game | Easy | [Guide](./Math/0292-nim-game/README.md) | Mermaid | [C++](./Math/0292-nim-game/0292-nim-game.cpp) |
| 319 | Bulb Switcher | Medium | [Guide](./Math/0319-bulb-switcher/README.md) | Mermaid | [C++](./Math/0319-bulb-switcher/0319-bulb-switcher.cpp) |
| 343 | Integer Break | Medium | [Guide](./Math/0343-integer-break/README.md) | Mermaid | [C++](./Math/0343-integer-break/0343-integer-break.cpp) |
| 372 | Super Pow | Medium | [Guide](./Math/0372-super-pow/README.md) | Mermaid | [C++](./Math/0372-super-pow/0372-super-pow.cpp) |
| 507 | Perfect Number | Easy | [Guide](./Math/0507-perfect-number/README.md) | Mermaid | [C++](./Math/0507-perfect-number/0507-perfect-number.cpp) |
| 509 | Fibonacci Number | Easy | [Guide](./Math/0509-fibonacci-number/README.md) | Mermaid | [C++](./Math/0509-fibonacci-number/0509-fibonacci-number.cpp) |
| 587 | Erect the Fence | Hard | [Guide](./Math/0587-erect-the-fence/README.md) | Mermaid | [C++](./Math/0587-erect-the-fence/0587-erect-the-fence.cpp) |
| 877 | Stone Game | Medium | [Guide](./Math/0877-stone-game/README.md) | Mermaid | [C++](./Math/0877-stone-game/0877-stone-game.cpp) |
| 1823 | Find the Winner of the Circular Game | Medium | [Guide](./Math/1823-find-the-winner-of-the-circular-game/README.md) | Mermaid | [C++](./Math/1823-find-the-winner-of-the-circular-game/1823-find-the-winner-of-the-circular-game.cpp) |
| 2029 | Stone Game IX | Medium | [Guide](./Math/2029-stone-game-ix/README.md) | Mermaid | [C++](./Math/2029-stone-game-ix/2029-stone-game-ix.cpp) |
| 3227 | Vowels Game in a String | Medium | [Guide](./Math/3227-vowels-game-in-a-string/README.md) | Mermaid | [C++](./Math/3227-vowels-game-in-a-string/3227-vowels-game-in-a-string.cpp) |
| 3345 | Smallest Divisible Digit Product I | Easy | [Guide](./Math/3345-smallest-divisible-digit-product-i/README.md) | Mermaid | [Rust](./Math/3345-smallest-divisible-digit-product-i/3345-smallest-divisible-digit-product-i.rs) |
| 3432 | Count Partitions with Even Sum Difference | Easy | [Guide](./Math/3432-count-partitions-with-even-sum-difference/README.md) | Mermaid | [C++](./Math/3432-count-partitions-with-even-sum-difference/3432-count-partitions-with-even-sum-difference.cpp) |
| 3622 | Check Divisibility by Digit Sum and Product | Easy | [Guide](./Math/3622-check-divisibility-by-digit-sum-and-product/README.md) | Mermaid | [C++](./Math/3622-check-divisibility-by-digit-sum-and-product/3622-check-divisibility-by-digit-sum-and-product.cpp) |
| 3875 | Construct Uniform Parity Array I | Easy | [Guide](./Math/3875-construct-uniform-parity-array-i/README.md) | Mermaid | [C++](./Math/3875-construct-uniform-parity-array-i/3875-construct-uniform-parity-array-i.cpp) |
| 3876 | Construct Uniform Parity Array II | Medium | [Guide](./Math/3876-construct-uniform-parity-array-ii/README.md) | Mermaid | [C++](./Math/3876-construct-uniform-parity-array-ii/3876-construct-uniform-parity-array-ii.cpp) |
| 3894 | Traffic Signal Color | Easy | [Guide](./Math/3894-traffic-signal-color/README.md) | [GIF](./Math/3894-traffic-signal-color/visual.gif) | [C++](./Math/3894-traffic-signal-color/3894-traffic-signal-color.cpp) |
| 4153 | Maximum Reachable Level | Easy | [Guide](./Math/4153-maximum-reachable-level/README.md) | Mermaid | [C++](./Math/4153-maximum-reachable-level/4153-maximum-reachable-level.cpp) |

### Other

| # | Problem | Difficulty | Docs | Visualization | Solution |
| :---: | :--- | :---: | :---: | :---: | :---: |
| 208 | Implement Trie (Prefix Tree) | Medium | [Guide](./Other/0208-implement-trie-prefix-tree/README.md) | [Interactive](./Other/0208-implement-trie-prefix-tree/visualization.html) · [GIF](./Other/0208-implement-trie-prefix-tree/visual.gif) | [C++](./Other/0208-implement-trie-prefix-tree/0208-implement-trie-prefix-tree.cpp) |
| 211 | Design Add and Search Words Data Structure | Medium | [Guide](./Other/0211-design-add-and-search-words-data-structure/README.md) | Mermaid | [C++](./Other/0211-design-add-and-search-words-data-structure/0211-design-add-and-search-words-data-structure.cpp) |
| 648 | Replace Words | Medium | [Guide](./Other/0648-replace-words/README.md) | Mermaid | [C++](./Other/0648-replace-words/0648-replace-words.cpp) |
| 1357 | Apply Discount Every n Orders | Medium | [Guide](./Other/1357-apply-discount-every-n-orders/README.md) | Mermaid | [C++](./Other/1357-apply-discount-every-n-orders/1357-apply-discount-every-n-orders.cpp) |
## Learning Resources

- **Practice Platform:** [LeetCode](https://leetcode.com/)
- **Visual Algorithm Reference:** [VisuAlgo](https://visualgo.net/)
- **C++ Reference:** [cppreference.com](https://en.cppreference.com/)
- **DSA Patterns & Notes:** [CP-Algorithms](https://cp-algorithms.com/) and [NeetCode Roadmap](https://neetcode.io/roadmap)
- **Progress Tracking:** See [Progress.md](./Progress.md) for the complete batch checklist.

## Suggested Study Order for Beginners

1. **Foundations:** [Arrays](#arrays), [Strings](#strings), [Two-Pointers](#two-pointers), and [Sliding-Window](#sliding-window)
2. **Core Linear Structures:** [Binary-Search](#binary-search), [Linked-List](#linked-list), and [Stack-and-Queue](#stack-and-queue)
3. **Trees & Heaps:** [Trees](#trees), [Heap-and-Priority-Queue](#heap-and-priority-queue), and [Other](#other) (Tries & Design)
4. **Search & Decisions:** [Backtracking](#backtracking) and [Greedy](#greedy)
5. **Advanced Patterns:** [Graphs](#graphs), [Dynamic-Programming](#dynamic-programming), [Bit-Manipulation](#bit-manipulation), and [Math](#math)
