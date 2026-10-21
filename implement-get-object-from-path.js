const get = (obj, path) => {
  if (obj === null || obj === undefined || path === null || path === undefined) {
    return undefined;
  }

  // Accept both ['a', 'b', 'c'] and 'a.b.c' / 'a.b[0].c'
  const keys = Array.isArray(path)
    ? path.map(String)
    : String(path)
        .replace(/\[(\d+)\]/g, '.$1')
        .split('.')
        .filter((key) => key !== '');

  if (keys.length === 0) return undefined;

  const blocked = new Set(['__proto__', 'constructor', 'prototype']);

  let current = obj;
  for (const key of keys) {
    if (blocked.has(key)) return undefined;
    if (current === null || current === undefined) return undefined;
    if (typeof current !== 'object' && typeof current !== 'function') return undefined;
    current = current[key];
  }

  // Return the value as-is: 0, '', false and null are valid results, not "missing"
  return current;
};

// Input:
const obj = {
  a: {
    b: {
      c: [1, 2, 3],
    },
  },
  count: 0,
  name: '',
  active: false,
};

console.log(get(obj, 'a.b.c')); // [1, 2, 3]
console.log(get(obj, 'a.b.c.0')); // 1
console.log(get(obj, 'a.b.c[1]')); // 2
console.log(get(obj, ['a', 'b', 'c', '2'])); // 3
console.log(get(obj, 'a.b.c[3]')); // undefined
console.log(get(obj, 'a.c')); // undefined
console.log(get(obj, 'count')); // 0
console.log(get(obj, 'name')); // ''
console.log(get(obj, 'active')); // false
console.log(get(obj, 'a.b.c.zz.yy')); // undefined (no crash on a missing parent)
console.log(get(obj, '')); // undefined
console.log(get(obj, [])); // undefined
