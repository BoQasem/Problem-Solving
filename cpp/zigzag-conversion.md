# Zigzag Conversion

[LeetCode 6](https://leetcode.com/problems/zigzag-conversion/) · C++ · Simulation

## Problem

Write the string in a zigzag pattern over `numRows` rows. Row 0 goes left to right, row 1 goes
right to left, row 2 left to right, and so on. Then read the rows from top to bottom.

`"PAYPALISHIRING"` with 3 rows gives `"PAHNAPLSIIGYIR"`.

## Approach

Keep a vector of strings for the rows and walk the input once, tracking the current row and a
direction of `+1` or `-1`.

```
row = 0, dir = +1
for each character c:
    rows[row] += c
    if row == 0           -> dir = +1
    if row == numRows - 1 -> dir = -1
    row += dir
```

Then join the rows.

Two details matter:

- The direction changes after the character is written, so a character on a boundary belongs to
  the row it landed on.
- `numRows == 1` (or a string of length 2 or less) comes back untouched. Otherwise the
  direction flips on every character and they all land in the same row.

## The part that breaks

Changing the direction before writing the character, or running the row checks in the same
iteration, shifts everything by one row. The result still looks like a zigzag, so it is easy to
miss. Compare against `"PAHNAPLSIIGYIR"` exactly.

## Cost

- Time: O(n). One pass over the string, one pass to join the rows.
- Space: O(n) for the rows and the result.
