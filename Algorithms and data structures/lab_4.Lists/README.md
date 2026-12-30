# Algorithms and Data Structures · Lab 4

## Linked Lists and Binary Search

[ITMO · Sort Me · 2026/27](https://sort-me.org/contest/684/0)

## A. Message Queue

2000 ms · 128 MB

After an emergency restart, a message broker lost its queue but retained the operation log. Damaged system buffers rule out standard recovery structures. Rebuild the queue using **your own singly linked list** so that insertion and removal remain reliable through repeated failures.

The queue starts empty. Replay two kinds of operations.

- `+ x` appends x to the back.
- `-` removes the front element and prints its value.

**Input**

The first line contains the operation count n (1 ≤ n ≤ 10⁶). Each of the next n lines contains `+ x` with integer x (|x| ≤ 10⁹), or `-`.

**Output**

For each `-` operation, print the removed value on a separate line in execution order.

### Example 1

Input

```text
4
+ 1
+ 10
-
-
```

Output

```text
1
10
```

## B. MaxKey

1000 ms · 256 MB

A series of network failures has put a transaction verification service into emergency mode. The service stores operation identifiers as a long key made of digits from 1 to 9. A replication error corrupted the metadata and left extra fragments in the key.

To restart the service, recover the largest possible key of exactly k digits. Delete any digits while preserving the relative order of those that remain. Equivalently, select the lexicographically greatest subsequence of length k.

The validator requires an **O(n)** algorithm independent of the numeral system’s base so that it can adapt to different identifier formats.

**Input**

The first line contains the integer k (k > 1), the required key length. The second contains the original key of length n (k ≤ n ≤ 200,000).

**Output**

Print the k-digit key obtained by removing n − k digits.

### Example 1

Input

```text
1
57975
```

Output

```text
9
```

### Example 2

Input

```text
2
57975
```

Output

```text
97
```

### Example 3

Input

```text
3
198765
```

Output

```text
987
```

### Example 4

Input

```text
2
3131
```

Output

```text
33
```

### Example 5

Input

```text
4
12321
```

Output

```text
2321
```

### Notes

The original statement specifies `k > 1`, but the first published example uses `k = 1`.

## C. Bidirectional State Transformer

4000 ms · 256 MB

An analytics module processes streams from two directions. It inserts and removes elements at either end of a buffer. A crash erased the buffer and automatic recovery failed because standard containers could not meet the integrity requirements. Reproduce the module using **a deque implemented by hand with a doubly linked list** so that links can be restored after repeated failures.

Initially the buffer holds `a₁, …, aₙ` from left to right. At the start of each cycle, let x be the leftmost value and y the rightmost.

- If `x < y`, remove x from the left and append `(x + y) mod 2³⁰` on the right.
- If `x ≥ y`, remove y from the right and prepend `(y − x) mod 2³⁰` on the left.

Determine the buffer contents after exactly k cycles.

**Input**

The first line contains n and k (1 ≤ n ≤ 30,000, 1 ≤ k ≤ 10⁸). The second contains n integers `aᵢ` (0 ≤ aᵢ < 10⁹) from left to right.

**Output**

Print the final contents on one line from left to right.

### Example 1

Input

```text
4 1
1 2 3 4
```

Output

```text
2 3 4 5
```

### Example 2

Input

```text
4 1000
1 2 3 4
```

Output

```text
1062488873 1072033429 1060433235 57573251
```

### Example 3

Input

```text
4 1
4 3 2 1
```

Output

```text
1073741821 4 3 2
```

### Example 4

Input

```text
4 2
4 3 2 1
```

Output

```text
5 1073741821 4 3
```

## D. Garland

1000 ms · 128 MB

A garland consists of n bulbs on a single wire. One end is fixed at height A millimeters, so `h₁ = A`. Gravity makes the wire sag. Each interior bulb hangs 1 mm below the average height of its two immediate neighbors.

$$h_i = \frac{h_{i-1}+h_{i+1}}{2}-1, \qquad 1 < i < n.$$

Find the minimum height `B = hₙ` of the other end such that every bulb stays strictly above the ground, with `hᵢ > 0` for all i from 1 to n.

**Input**

The only line contains an integer n (3 ≤ n ≤ 1,000) and a real number A (10 ≤ A ≤ 1,000).

**Output**

Print B with two digits after the decimal point.

### Example 1

Input

```text
8 15
```

Output

```text
9.75
```

### Example 2

Input

```text
692 532.81
```

Output

```text
446113.34
```
