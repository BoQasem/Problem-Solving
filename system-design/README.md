# System design notes

Notes on the backend topics that come up in interviews. The goal is not to memorise diagrams. The
goal is to be able to say what I would build, why, and what breaks first.

## Topics

- HTTP semantics: methods, status codes, idempotency, `HEAD` vs `GET`, content negotiation
- REST vs RPC: resources vs actions, and when each one fits better
- Authentication vs authorisation: session vs JWT, refresh tokens, where the token is kept
- Caching: cache-aside, write-through, TTL vs explicit invalidation, what happens on a miss
- Databases: SQL vs NoSQL, normalisation vs denormalisation, read replicas
- Indexing: what an index costs on write, and when it stops being used
- Consistency: eventual vs strong, and where staleness is fine
- Reliability: timeouts, retries with backoff and jitter, circuit breakers, idempotency keys
- Rate limiting: token bucket vs leaky bucket, per user vs per IP, `429` and `Retry-After`
- Scalability: vertical vs horizontal, stateless services, load balancing, connection pooling
- Pagination: offset vs keyset, and why offset breaks on big tables
- Observability: structured logs, metrics, traces
- CAP theorem, and why it is really a latency vs consistency trade-off

## Notes

### Timeouts, retries and backoff

Every network call needs a timeout. Without one, a single slow dependency eats every worker in
the pool. Every retry needs a cap. Without one, a struggling dependency turns into a retry
storm.

```js
async function withRetry(fn, { attempts = 3, baseDelay = 100 } = {}) {
  for (let attempt = 1; attempt <= attempts; attempt++) {
    try {
      return await fn();
    } catch (error) {
      if (attempt === attempts || !isRetryable(error)) throw error;

      // exponential backoff with jitter so retries do not sync up
      const delay = baseDelay * 2 ** (attempt - 1) + Math.random() * baseDelay;
      await new Promise((resolve) => setTimeout(resolve, delay));
    }
  }
}
```

Two things that get asked a lot:

- Only retry what is safe to retry. A timeout on a `POST` can duplicate the write unless the
  request carries an idempotency key.
- Jitter matters. Without it every client that failed at the same moment retries at the same
  moment, and the service that just came back up gets knocked over again.

### Idempotency keys

```
POST /payments
Idempotency-Key: 5c8e1f2a-...
```

The server stores the key together with the result. A retry with the same key returns the stored
result instead of doing the action again. This is what makes client side retries safe, and it is
how payment APIs are usually built.

### Offset vs keyset pagination

```sql
-- offset: simple, O(offset), and it breaks when rows are inserted mid page
SELECT * FROM articles ORDER BY published_at DESC LIMIT 20 OFFSET 100000;

-- keyset: O(log n) through the index, stable under inserts
SELECT * FROM articles
WHERE (published_at, id) < (?, ?)
ORDER BY published_at DESC, id DESC
LIMIT 20;
```

The tiebreaker matters. `published_at` alone is not unique, so without `id` rows can get skipped
or repeated between pages.

### Cache-aside

```
1. read the cache
2. hit, return it
3. miss, read the database
4. write the cache with a TTL
5. return the value
```

The hard part is the write. When the data changes the cache has to be updated or allowed to
expire. A TTL on its own is fine for data that never has to be exactly fresh. If it does, you
need to invalidate on write.

The failure mode to know about is a cache stampede. A hot key expires and every request hits the
database at the same moment. Short locks, serving a stale copy while it refreshes, and jittered
TTLs all fix it.
