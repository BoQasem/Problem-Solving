# Split Array into Four Parts with Equal Sum

[LeetCode 549](https://leetcode.com/problems/split-array-into-four-parts-with-equal-sum/) · C++ · Prefix sums and hash set

## Problem

Split the array into four parts, in order, that all have the same sum. Every part has to be non
empty. Return whether it is possible.

`[1,2,1,2,1,2,1]` gives `true`, split as `1,2 | 1 | 2 | 1`.

## Approach

Three cuts at `i < j < k` make the four parts. With `prefix[t]` holding the sum of the array up
to index `t`:

```
part1 = prefix[i]
part2 = prefix[j]   - prefix[i + 1]
part3 = prefix[k]   - prefix[j + 1]
part4 = prefix[n-1] - prefix[k]
```

The answer is yes when all four are equal.

Fix the middle cut `j`. For every `i < j`, if `part1 == part2` put that sum in a hash set. Then
for every `k > j`, if `part3 == part4` and that sum is in the set, all four match. Return true.

## The part that breaks

The cuts cannot be next to each other, or one of the parts ends up empty.

- `i` goes from `1` to `j - 1`. The first and second parts both need an element.
- `k` starts at `j + 2` for the same reason.
- `k` stops at `n - 1`. The fourth part needs an element.

`n < 7` can never work, since four non empty parts need at least 7 elements. Missing that check
is the most common off by one here.

The hash set is built again for every `j`, because the valid `part1` values depend on `j`.
Moving the set outside the loop is wrong.

## Cost

- Time: O(n²). n middle cuts times an O(n) scan.
- Space: O(n) for the prefix sums and the hash set.
