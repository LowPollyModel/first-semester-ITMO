# Algorithms and Data Structures · Lab 3

## Dynamic Programming

[ITMO · Sort Me · 2026/27](https://sort-me.org/contest/682/0)

## B. [1-2] Bypass the Swamps

1000 ms · 256 MB

**01:12** On the night shift, some production nodes are bogged down and others give a useful green signal. **01:13** A courier must jump from node 1 to node n and collect as much green as possible. **01:14** If no route exists, the process fails.

A path has n cells numbered from 1 to n. Start at cell 1 and finish at cell n. From cell i you may jump only to `i + 1`, `i + 3` or `i + 5`.

- `w` marks a swamp. Landing here is forbidden.
- `"` marks grass. Landing here earns one point.
- `.` marks an empty cell.

The first and last cells are always empty. Maximize the number of grass cells visited on a valid route.

**Input**

The first line contains an integer n (2 ≤ n ≤ 1,000). The second contains a string of n characters drawn from `.`, `w` and `"`.

**Output**

Print the maximum number of grass cells visited, or `-1` if cell n is unreachable.

### Example 1

Input

```text
4
."".
```

Output

```text
2
```

### Example 2

Input

```text
5
.w"..
```

Output

```text
0
```

### Example 3

Input

```text
9
.www.www.
```

Output

```text
-1
```

## C. Log Sync

1000 ms · 256 MB

**01:35** A series of restarts leaves two event logs from different services. **01:36** Rollback requires the logs to agree on key operations. **01:37** Use the longest common subsequence length as a basic synchronization check.

Given two integer sequences, find the length of their longest common subsequence. A subsequence is obtained by deleting zero or more elements without changing the order of the remaining elements.

**Input**

Line 1 contains n (1 ≤ n ≤ 1,000). Line 2 contains the n integers of the first sequence. Line 3 contains m (1 ≤ m ≤ 1,000). Line 4 contains the m integers of the second sequence. Every element has absolute value at most 10⁴.

**Output**

Print the length of the longest common subsequence as one integer.

### Example 1

Input

```text
3
1 2 3
4
2 1 3 5
```

Output

```text
2
```

## E. [1-2] Ban One Dependency

1000 ms · 256 MB

**03:05** A noisy component could be disabled at any moment. **03:06** Prepare an emergency kit for each possible single-component outage.

There are n items with positive integer weights `wᵢ` and positive real values `vᵢ`. The knapsack has capacity W. For each j from 1 to n, independently find the maximum total value of a subset that excludes item j and weighs at most W.

**Input**

The first line contains integers n and W (2 ≤ n ≤ 2,000, 1 ≤ W ≤ 1,000). Each of the next n lines contains an integer weight `wᵢ` (1 ≤ wᵢ ≤ 10³) and a real value `vᵢ` (0 < vᵢ ≤ 10³).

**Output**

Print n values with nine digits after the decimal point. The j-th value is the optimum when item j is forbidden.

### Example 1

Input

```text
4 10
5 5.5
4 7
1 2
2 4.1
```

Output

```text
13.100000000
11.600000000
12.500000000
14.500000000
```

### Notes

Compute the dynamic programming tables eagerly. Make two passes over the items in opposite directions. The statement calls this meet-in-the-middle. For each excluded item, examine the corresponding layers of the two tables to find the answer.

## F. Longest Stable Uplink

1000 ms · 128 MB

**03:25** Signal quality fluctuates from packet to packet. **03:26** Find the longest strictly improving subsequence to stabilize the link and route traffic.

Given n integer measurements in time order, find the length of the longest strictly increasing subsequence (LIS). Find the largest k for which there are indices satisfying both conditions.

$$1 \le i_1 < i_2 < \dots < i_k \le n, \qquad a_{i_1} < a_{i_2} < \dots < a_{i_k}.$$

**Input**

The first line contains n (1 ≤ n ≤ 10⁶). The second contains n integers `aᵢ` (|aᵢ| ≤ 10¹²).

**Output**

Print one integer k, the length of the longest strictly increasing subsequence.

### Example 1

Input

```text
5
1 3 5 5 2
```

Output

```text
3
```

### Example 2

Input

```text
6
1 2 5 3 4 1
```

Output

```text
4
```

## H. [1-2] Rack Tiling

1000 ms · 256 MB

**03:45** The server room is getting new racks. Some panels need long modules. **03:46** The layout is an n × m grid and each module measures 3 × 1. **03:47** Count the ways to cover the entire area without overlaps or protruding pieces.

Tile the rectangle with long dominoes. Each domino must lie entirely inside the rectangle and may be placed vertically (3 × 1) or horizontally (1 × 3). Cover each cell exactly once.

**Input**

Two integers n and m (1 ≤ n ≤ 9, 1 ≤ m ≤ 30).

**Output**

Print one integer, the number of tilings of the n × m rectangle.

### Example 1

Input

```text
3 3
```

Output

```text
2
```

### Example 2

Input

```text
3 10
```

Output

```text
28
```
