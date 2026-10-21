# Implement fetch with timeout

Interview exercise · JavaScript · Promises and AbortController

## Problem

Wrap `fetch` so the promise rejects when the request takes longer than the given number of
milliseconds. A slow request has to be aborted, not just ignored.

## Approach

`AbortController` is what cancels a fetch.

1. Create a controller and take its `signal`.
2. Start `fetch(url, { signal })`.
3. Start a `setTimeout` that calls `controller.abort()` when it fires.
4. `clearTimeout` as soon as the body is read, so the timer never fires on a request that
   already finished.
5. The abort makes `fetch` reject with an `AbortError`, which flows to the caller.

## Known gaps

The timeout works, but three things are missing. Each one is worth being able to talk about.

**No check on `response.ok`.** A 404 or 500 is still a successful fetch. The code goes straight to
`res.json()`, so an HTML error page gives `SyntaxError: Unexpected token '<'` instead of a clear
"not found". Throw before reading the body:

```js
if (!res.ok) throw new Error(`HTTP ${res.status} ${res.statusText}`);
```

**The timer is only cleared on success.** `clearTimeout` sits in the `then` branch, so if
`res.json()` rejects the timer survives and later aborts a request that already settled.
Moving the clear into `finally` fixes it.

**A timeout looks the same as a manual abort.** Both come back as `AbortError`, so the caller
cannot tell "the server was too slow" from "the user left the page". Pass a reason to `abort()`:

```js
controller.abort(new DOMException('Request timed out', 'TimeoutError'));
```

Or throw a custom `TimeoutError` when the timer fires.

## Cost

- Time: O(1) on top of the request itself.
- Space: O(1). One controller and one timer id.
