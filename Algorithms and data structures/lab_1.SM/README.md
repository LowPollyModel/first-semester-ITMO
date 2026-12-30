# Algorithms and Data Structures · Lab 1

## Sorting and Ranking

[ITMO · Sort Me · 2026/27](https://sort-me.org/contest/674/0)

## A. [3-5] First Tracks

1000 ms · 256 MB

Your music streaming service has just launched. The first 100 tracks are already in the system, including garage rock from the developer’s friends, synthwave from retro enthusiasts and eight remixes of a system notification sound.

To build the first recommendation playlist, rank tracks by likes using **insertion sort**. Compare each track with those already ranked, one at a time. The developers want to know how slow this is. Count the comparisons between track values.

**Input**

The first line contains the number of tracks `n` (1 ≤ n ≤ 100). The second contains n integers from 1 to 100, the like counts.

**Output**

Print one integer, the number of comparisons made by insertion sort.

### Example 1

Input

```text
5
2 2 1 1 2
```

Output

```text
7
```

### Example 2

Input

```text
1
3
```

Output

```text
0
```

### Example 3

Input

```text
8
8 8 7 1 1 2 8 2
```

Output

```text
20
```

### Notes

For each element, search linearly for its insertion position. The first example proceeds as follows.

| Insert | Before | After | Comparisons |
|---|---|---|---:|
| 2 | `[]` | `[2]` | 0 |
| 2 | `[2]` | `[2, 2]` | 1 |
| 1 | `[2, 2]` | `[1, 2, 2]` | 2 |
| 1 | `[1, 2, 2]` | `[1, 1, 2, 2]` | 3 |
| 2 | `[1, 1, 2, 2]` | `[1, 1, 2, 2, 2]` | 1 |

The total is 0 + 1 + 2 + 3 + 1 = 7 comparisons.

## B. Chart Crash

1000 ms · 64 MB

After a quiet launch, your streaming service suddenly made the recommendations page. Overnight, 100,000 new tracks arrived. The servers sound like an old fan in a coworking space. The product manager keeps muttering about retention, and marketing has promised an updated chart at noon sharp.

The chart is a jumble of beats, covers and Latin pop. Implement **QuickSort** to sort tracks by play count before users decide the platform has frozen.

**Input**

The first line contains the number of tracks `n` (1 ≤ n ≤ 100,000). The second contains n integer play counts, each with absolute value at most 10⁹.

**Output**

Print the n play counts in nondecreasing order.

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

## C. Pop vs. Hip-Hop

1000 ms · 256 MB

The play-count chart in problem B made the platform take off. Pop fans want five new singles a week, hip-hop fans want the old feed back, and the product manager wants to know why yesterday’s hits have sunk to the bottom while filler tracks lead the chart.

The analysts now measure **popularity** by current plays and **stability** by the number of days a track stays at the top without slipping. Rebuild the feed using these rules.

1. Put the least popular tracks first.
2. For equal popularity, put the less stable track first.
3. When both metrics match, preserve the original order.

**Input**

The first line contains `n` (1 ≤ n ≤ 10⁵). Each of the next n lines contains two integers `aᵢ bᵢ` (1 ≤ aᵢ, bᵢ ≤ 10⁹), the popularity and stability of one track.

**Output**

Print the n original track numbers in sorted order. Number tracks starting at 1.

### Example 1

Input

```text
9
3 2
1 1
2 1
2 2
3 2
1 2
1 2
3 2
2 3
```

Output

```text
2 6 7 3 4 9 1 5 8
```

## D. Playlist Chaos

1000 ms · 256 MB

After building the chart in B and ranking tracks by popularity and stability in C, the team launched personalized playlists. The plan was to blend the chart with each listener’s tastes. Instead, a new hit follows an archive track, lo-fi slips between two hits and a random remix outranks the listener’s favorite.

Before tuning the algorithm, measure how far the playlist has drifted from the reference order. Treat track IDs as ranking keys in playback order. The disorder index is the number of **inversions**, pairs of indices `(i, j)` with `i < j` and `arr[i] > arr[j]`.

**Hint.** With up to a million tracks, checking every pair in O(n²) is too slow. Use an O(n log n) algorithm from the lectures.

**Input**

The first line contains `n m` (1 ≤ n ≤ 10⁶, 1 ≤ m ≤ 2²⁴). The second contains `a b` (1 ≤ a, b ≤ 10⁹). Generate the array from these parameters as shown below.

**Output**

Print the number of inversions as a single integer. Use a 64-bit counter.

### Example 1

Input

```text
20 5
19 18
```

Output

```text
63
```

### Notes

Generate the values in order, starting with `cur = 0`.

```cpp
#include <cstdint>
using namespace std;

uint32_t cur = 0;

uint32_t nextRand24(uint32_t a, uint32_t b) {
    cur = cur * a + b;  // Unsigned arithmetic modulo 2^32
    return cur >> 8;    // Keep the high 24 bits
}

const int MAXN = 1'000'000;
uint32_t arr[MAXN];

void generate(uint32_t n, uint32_t m, uint32_t a, uint32_t b) {
    for (uint32_t i = 0; i < n; ++i)
        arr[i] = nextRand24(a, b) % m;
}
```

The sample produces `01142210424031343330` when written without separators.

## F. [1-2] One Server to Rule Them All

1000 ms · 256 MB

After the chart-slicing feature launched, users started hosting synchronized listening parties. From Vladivostok to Kaliningrad, people plug in their speakers and shout that the chart has updated. The cluster is overheating and latency jumps like the BPM of a DJ on energy drinks.

At an emergency meeting the product manager proposes one giant server, equally inconvenient for everyone but as fair as possible. Generate the listener coordinates on a line and choose a point X that minimizes the total distance to all listeners.

$$S = \min_X \sum_{i=1}^{n} |x_i-X|$$

Trying every X would take too long. Adapt an algorithm from the lectures to this problem.

**Input**

The first line contains the number of listeners `n` (1 ≤ n ≤ 10⁷). The second contains generator parameters `a b` (1 ≤ a, b ≤ 10⁹). Generate the coordinates as shown below.

**Output**

Print the minimum total distance S. Use 64-bit arithmetic for the sum.

### Example 1

Input

```text
6
239 13
```

Output

```text
8510257371
```

### Notes

Call `nextRand32(a, b)` once per listener, retaining the generator state.

```cpp
#include <cstdint>
using namespace std;

uint32_t cur = 0;

uint32_t nextRand24(uint32_t a, uint32_t b) {
    cur = cur * a + b;  // Unsigned arithmetic modulo 2^32
    return cur >> 8;    // Keep the high 24 bits
}

uint32_t nextRand32(uint32_t a, uint32_t b) {
    uint32_t x = nextRand24(a, b);
    uint32_t y = nextRand24(a, b);
    return (x << 8) ^ y;
}
```

The sample generates `12, 130926, 3941054950, 2013898548, 197852696, 2753287507`.

## G. One slot, or one opportunity...

1000 ms · 256 MB

Chart slicing and the central server from F have finally stopped the crashes. Now hundreds of releases arrive every second, from study lo-fi to twelve-second techno. Every artist wants a shot at the chart. The product manager fears that sorting the whole chart after each release will burn out both the server and the team’s performance targets.

The chart stores ratings in nondecreasing order, with weaker releases on the left and hits on the right. Process n tracks in arrival order. Insert each track immediately, keeping the chart sorted. If several positions are possible, choose the **rightmost** one, after all existing tracks of the same rating.

**Input**

The first line contains `n` (1 ≤ n ≤ 100,000). The second contains n integer ratings `rᵢ` (1 ≤ rᵢ ≤ 100).

**Output**

Print n numbers, the zero-based position of each new track at the moment it is inserted.

### Example 1

Input

```text
9
2 2 2 3 2 3 4 3 1
```

Output

```text
0 1 2 3 3 5 6 6 0
```

### Notes

The server is struggling, but ratings range only from 1 to 100. There is no need to move thousands of tracks or sort everything again for each release. Recall which lecture algorithm was designed for a small range of possible values and fast updates.

## H. [1-2] Headliners

1000 ms · 256 MB

Since problem C, each track has two metrics, popularity `xᵢ` and stability `yᵢ`. With hundreds of thousands of tracks, listeners are overwhelmed. Marketing wants the smallest possible showcase of headliners that covers the entire catalog on both metrics.

Track a covers track b if `xₐ ≥ xᵦ` and `yₐ ≥ yᵦ`. Find a set S of minimum size such that every original track p is covered by at least one track in S.

**Input**

The first line contains `n` (1 ≤ n ≤ 500,000). Each of the next n lines contains `xᵢ yᵢ` (−10⁹ ≤ xᵢ, yᵢ ≤ 10⁹). Tracks are numbered from 1.

**Output**

Print the number of headliners k on the first line and their k indices on the second. Any minimum set is acceptable.

### Example 1

Input

```text
5
1 -1
0 0
-1 3
1 1
1 1
```

Output

```text
2
3 5
```
