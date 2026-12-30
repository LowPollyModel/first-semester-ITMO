# Algorithms and Data Structures · Lab 2

## Heaps and Priority Queues

[ITMO · Sort Me · 2026/27](https://sort-me.org/contest/677/0)

## A. Core Invariant

1000 ms · 128 MB

**02:47** The nightly build stops. **02:48** The scheduler enters emergency mode. **02:49** The team decides to restore the core manually.

At the heart of NIGHTBUILD is a priority queue implemented as a min-heap. A single violation can stall the pipeline until morning. Given the array a at the time of the crash, decide whether it is safe to restart or the scheduler needs manual reconfiguration.

For every index i from 1 through n, both conditions must hold.

- If `2i ≤ n`, then `a[i] ≤ a[2i]`.
- If `2i + 1 ≤ n`, then `a[i] ≤ a[2i + 1]`.

**Input**

The first line contains `n` (1 ≤ n ≤ 10⁵). The second contains n integer process priorities `aᵢ` (|aᵢ| ≤ 2 × 10⁹).

**Output**

Print `YES` if the array satisfies the heap invariant, or `NO` otherwise.

### Example 1

Input

```text
5
1 0 1 2 0
```

Output

```text
NO
```

## B. Wakeup Queue

1000 ms · 128 MB

**03:12** The scheduler remains in emergency mode. **03:14** The automatic wakeup queue fails to initialize. **03:15** The system is waiting for manual priority recovery.

After checking the NIGHTBUILD core invariant, restore the order in which processes wake up. Normally their priorities determine this order automatically, but the crash left the queue unordered. Sort the n integer process priorities in nondecreasing order. NIGHTBUILD requires **heapsort**.

**Input**

The first line contains `n` (1 ≤ n ≤ 10⁶). The second contains n integers `aᵢ` (|aᵢ| ≤ 10⁹).

**Output**

Print the n array elements in nondecreasing order.

### Example 1

Input

```text
10
1 8 2 1 4 7 3 2 3 6
```

Output

```text
1 1 2 2 3 3 4 6 7 8
```

## C. Priority Dispatcher

1000 ms · 256 MB

**03:42** The scheduler is partially restored. **03:45** The empty dispatcher queue prevents process assignment. **03:47** Priority selection must be restored immediately.

The dispatcher selects processes for immediate execution and deferred operations. Implement a priority queue that processes three commands.

- `Insert(x)` adds a process with priority x.
- `GetMin` removes and prints the smallest priority.
- `GetMax` removes and prints the largest priority.

An extraction is never requested when the queue is empty.

**Input**

The first line contains the operation count `q` (1 ≤ q ≤ 100,000). Each of the next q lines contains one command. Priorities satisfy |x| ≤ 2 × 10⁹.

**Output**

For every `GetMin` or `GetMax`, print the extracted value on a separate line.

### Example 1

Input

```text
10
Insert(100)
Insert(99)
Insert(1)
Insert(2)
GetMin
GetMax
Insert(1)
GetMin
GetMin
GetMax
```

Output

```text
1
100
1
2
99
```

## D. CPU Allocator

1000 ms · 128 MB

**04:10** The scheduler wakes up with core allocation disabled. **04:12** The free CPU queue is empty and busy cores never return to it. **04:14** Restore the module that assigns jobs at the lowest available rate.

Each NIGHTBUILD core has a distinct rate `aᵢ` in rubles per minute. Job j arrives at time `tⱼ` and runs for `fⱼ` minutes.

- Immediately assign each arriving job to the free core with the lowest rate.
- Discard the job if all cores are busy when it arrives.
- A core is busy during `[tⱼ, tⱼ + fⱼ)` and becomes available exactly at `tⱼ + fⱼ`.

For every assigned job, multiply the chosen rate by the running time. Find the sum of these costs.

**Input**

The first line contains the number of cores n and jobs m (1 ≤ n, m ≤ 3 × 10⁵). The second contains n distinct integer rates. Each of the next m lines contains two integers `tⱼ fⱼ` (1 ≤ tⱼ ≤ 10⁹, 1 ≤ fⱼ ≤ 10⁶). Arrival times are distinct and given in increasing order.

**Output**

Print one integer, the total cost of all assigned jobs.

### Example 1

Input

```text
4 7
3 2 6 4
1 3
2 5
3 7
4 10
5 5
6 100
9 2
```

Output

```text
105
```

## E. Memory Manager

1000 ms · 256 MB

**04:45** The job queue stabilizes. **04:46** Monitoring reports memory leaks. **04:48** The memory manager stops responding.

NIGHTBUILD numbers memory blocks from 1 to N. Allocate the free block with the smallest number. An occupied block is automatically released L minutes after its last access. Handle two kinds of events.

- `<Time> +` requests a new block at time `Time`.
- `<Time> . <BlockNo>` accesses the specified block. If occupied, the access succeeds and resets the release time to L minutes after this access. Accessing a free block is an error.

Events arrive in chronological order. Process simultaneous events in input order. There is enough memory for every allocation.

**Input**

Each line contains one request in the format above. Time ranges from 0 to 65,000. Block numbers range from 1 to 30,000. The holding time L is 10 minutes. There are at most 80,000 requests.

**Output**

For each allocation, print the assigned block number. For each access, print `+` if successful or `-` if the block is free. Print one result per line.

### Example 1

Input

```text
1 +
1 +
1 +
2 . 2
2 . 3
3 . 30000
601 . 1
601 . 2
602 . 3
602 +
602 +
1202 . 2
```

Output

```text
1
2
3
+
+
-
-
+
-
1
3
-
```
