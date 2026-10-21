# Combination Sum II

[LeetCode 40](https://leetcode.com/problems/combinations-sum-ii/) · C++ · Backtracking

## Problem

Find every unique set of numbers from `candidates` that adds up to `target`. Each candidate can
be used once, but the same number can appear more than once in the input and can be picked more
than once.

`[10, 1, 2, 7, 6, 1, 5]` with target `8` gives `[1,1,6]`, `[1,2,5]`, `[1,7]`, `[2,6]`.

## Approach

Sort the array, then backtrack. The `start` index makes sure each element is used at most once.

1. Sort. After sorting the duplicates sit next to each other, which is what makes the skip check
   cheap.
2. Recurse on `(start, remain)`. When `remain` hits 0, save the current combination.
3. Loop from `start`. Stop when `candidates[i] > remain`, the rest of the array is bigger too.
4. Take `candidates[i]`, recurse with `i + 1` and `remain - candidates[i]`, then pop it.

## The part that breaks

Skipping duplicates has to happen at the same level of recursion, not everywhere:

```cpp
if (i > start && candidates[i] == candidates[i - 1]) continue;
```

`i > start` means this value was already tried as the first pick of this branch. If you write
`i > 0` you throw away answers that need the repeat, so `[1,1,6]` and `[1,1,3,3]` disappear.

The other way to get it wrong is calling yourself with `i` instead of `i + 1`. That lets you
reuse the same element and turns this into Combination Sum I.

## Cost

- Time: O(2^n) in the worst case, since every subset gets explored. The `break` and the
  duplicate skip cut that down a lot in practice.
- Space: O(n) for the recursion stack and the current combination.
