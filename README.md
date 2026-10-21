# Problem-Solving

Solutions to DSA problems and interview exercises.

C++ for Codeforces and LeetCode. JavaScript for the frontend style ones.

## Profiles

- Codeforces: https://codeforces.com/profile/Mohammed_Qasem
- LeetCode: https://leetcode.com/u/Bo_Qasem/
- GitHub: https://github.com/BoQasem

## Folders

```
cpp/               C++ solutions
javascript/        JavaScript exercises
sql/               SQL notes
system-design/     Backend topics
```

Every problem has two files next to each other. The solution, and a short note that explains
the approach, the time and space cost, and the mistake that is easy to make on that problem.

## Problems

| Problem | Topic | Cost | Code | Note |
|---|---|---|---|---|
| Combination Sum II | Backtracking | O(2^n) time, O(n) space | [cpp](cpp/combination-sum-ii.cpp) | [note](cpp/combination-sum-ii.md) |
| Zigzag Conversion | Simulation | O(n) time, O(n) space | [cpp](cpp/zigzag-conversion.cpp) | [note](cpp/zigzag-conversion.md) |
| Split Array into Four Parts with Equal Sum | Prefix sums, hash set | O(n²) time, O(n) space | [cpp](cpp/split-array-into-four-parts-with-equal-sum.cpp) | [note](cpp/split-array-into-four-parts-with-equal-sum.md) |
| Highlight Words in a String | String scanning | O(n*k) time | [js](javascript/highlight-words-string.js) | [note](javascript/highlight-words-string.md) |
| Get Object Value from a String Path | Path parsing | O(p) time | [js](javascript/implement-get-object-from-path.js) | [note](javascript/implement-get-object-from-path.md) |
| Implement fetch with timeout | Promises, AbortController | O(1) overhead | [js](javascript/implement-fetch-with-timeout/) | [note](javascript/implement-fetch-with-timeout/README.md) |

## Running a solution

Each C++ file has a main that checks its own cases, so it prints `1` for every case that passes.

```bash
g++ -std=c++17 cpp/zigzag-conversion.cpp -o zigzag
./zigzag
```

The JavaScript files run with node.

```bash
node javascript/implement-get-object-from-path.js
```
