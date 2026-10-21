# SQL

Notes on the SQL that comes up in backend interviews.

The point is not to memorise syntax. The point is to look at a schema, guess what the query plan
will look like, and know which index makes it fast.

## Topics

- [x] Joins: inner, left, and the left join that quietly drops rows
- [x] `GROUP BY` and `HAVING`, and filtering in `WHERE` instead
- [x] Window functions: `ROW_NUMBER` vs `RANK` vs `DENSE_RANK`
- [x] Subqueries and CTEs, and when a CTE is only there to make the query readable
- [x] `EXPLAIN` and `EXPLAIN ANALYZE`: reading the plan, spotting the Seq Scan
- [x] Indexes: B-tree vs hash, and the leftmost prefix rule for composite indexes
- [x] Transactions and isolation levels
- [ ] Window functions for running totals and gaps
- [ ] `NULL` semantics: `COUNT(*)` vs `COUNT(column)`, three valued logic

## Notes

### The N+1 query

The most common backend performance bug. The database is not slow, the query count is.

```sql
-- one query for the articles
SELECT * FROM articles WHERE category_id = 3;
-- then one query per article, because the ORM lazy loads the author
SELECT * FROM authors WHERE id = ?;
```

A page of articles turns into 21 queries. Three ways out, best first:

1. Join and aggregate. One query, the join happens in the database.
2. Eager load with `JOIN authors ON authors.id = articles.author_id`, then map the rows in code.
3. Batch the second query with `WHERE id IN (?, ?, ?, ...)` and index the ids in a map.

In the logs it shows up as the query count growing with the row count while every query stays
fast.

### Index leftmost prefix

A composite index on `(category_id, published_at)` can serve:

- `WHERE category_id = ?`, yes, the leading column
- `WHERE category_id = ? AND published_at > ?`, yes, both columns
- `WHERE published_at > ?`, no. The leading column is missing, so the index is unusable and the
  planner falls back to a sequential scan

The rule: a composite index only helps a predicate that constrains a prefix of its columns, in
order.

### `COUNT(*)` vs `COUNT(column)`

`COUNT(*)` counts rows. `COUNT(column)` skips rows where the column is `NULL`. They differ
exactly when the column is nullable, and that difference usually shows up as a bug report about
missing rows.

### `ROW_NUMBER` vs `RANK`

```sql
SELECT score,
       ROW_NUMBER() OVER (ORDER BY score DESC) AS rn,   -- 1,2,2,4  always unique
       RANK()       OVER (ORDER BY score DESC) AS rk,   -- 1,2,2,4  gaps after a tie
       DENSE_RANK() OVER (ORDER BY score DESC) AS drk    -- 1,2,2,3  no gaps
FROM results;
```

Use `ROW_NUMBER` when the ordering has to be unique, for example for pagination. Use `RANK` when
a tie should share a position and the next position has to be skipped.
