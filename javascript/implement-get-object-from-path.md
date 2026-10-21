# Get Object Value from a String Path

Interview exercise · JavaScript · Path parsing

## Problem

Read a value out of a nested object using a path. The path is either a string with dots and
brackets, or an array of keys.

```js
get(obj, 'a.b.c')         // the array at a.b.c
get(obj, 'a.b.c[1]')      // the element at index 1
get(obj, ['a', 'b', 'c']) // same as 'a.b.c'
```

A path that does not exist returns `undefined`. It must never throw.

## Approach

1. Turn the path into a list of keys.
   - An array path is used as is, with each element turned into a string.
   - A string path has its bracket indexes rewritten to dots (`a.b[1].c` becomes `a.b.1.c`),
     then it is split on `.` and the empty parts are dropped.
2. Walk the keys one by one. If the current value is null, undefined, or not an object, stop and
   return `undefined`.
3. Return the final value as it is. `0`, `''`, `false` and `null` are real answers and must not
   be turned into `undefined`.

## The part that breaks

Three ways the obvious version breaks:

**Parsing one character at a time.** Pushing `path[i]` per character and dropping `.`, `[` and
`]` only works when every key is a single letter. `multi.key` turns into
`['m','u','l','t','i','k','e','y']`, the walk hits `undefined` on the second key, and the
function throws.

**Using reduce with no guard.** `arr.reduce((acc, k) => acc[k], obj)` walks into `undefined` and
throws `TypeError: Cannot read properties of undefined`. A missing key has to end the walk, not
crash it.

**Writing `value ? value : undefined`.** This turns every falsy answer into `undefined`, so
`get(obj, 'count')` returns `undefined` when `count` is `0`.

## Note on prototype pollution

The implementation blocks `__proto__`, `constructor` and `prototype` as path keys. Reading them
is harmless. Writing through a path that comes from a user can pollute `Object.prototype` for
the whole process, so blocking them on the read path is cheap insurance.

## Cost

- Time: O(p) where p is the length of the path. Parsing plus one lookup per key.
- Space: O(p) for the list of keys.
