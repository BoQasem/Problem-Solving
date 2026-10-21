# Highlight Words in a String

Interview exercise · JavaScript · String scanning

## Problem

Wrap every occurrence of a word in `<strong>` tags.

`'Ultimate JavaScript / FrontEnd Guide'` with `['Front', 'End', 'JavaScript']` gives
`'Ultimate <strong>JavaScript</strong> / <strong>FrontEnd</strong> Guide'`.

A word can match as a whole (`JavaScript`) or as two words stuck together (`Front` + `End`).

## Approach

1. Put the words in a `Set`. Lookup is O(1) and a repeated word cannot get highlighted twice.
2. Split the string on spaces.
3. For each token:
   - if the whole token is in the set, wrap it.
   - otherwise try every split point in the token. Check whether the part before the split and
     the part after it are words. Wrap both if they are, wrap only the first if only it is, wrap
     only the second if only it is.
4. Join the tokens back with spaces.

## Known limitation

The code only adds the matched parts to the output. When a word matches a prefix but the rest
does not match anything, the characters in between get dropped.

```
highlight('JavaScript', ['Ja', 'Script'])
// gives: '<strong>Ja</strong><strong>Script</strong>'   <- "va" is gone
// want:  '<strong>Ja</strong>va<strong>Script</strong>'
```

The example in the demo works because `FrontEnd` splits into two words that meet exactly at the
split point, and `Ultimate` and `Guide` match nothing, so they fall through to the branch that
keeps the original token.

The fix is to keep the unmatched text as well, or to do it in one regex pass:

```js
const pattern = new RegExp(`(${words.map(escape).join('|')})`, 'g');
return str.replace(pattern, '<strong>$1</strong>');
```

The words have to be escaped. A word with `.`, `*` or `(` in it changes the pattern instead of
matching literally.

## Cost

- Time: O(n * k), where n is the string length and k is the number of words. One scan per token,
  one set lookup per split point.
- Space: O(n) for the split array and the output.
