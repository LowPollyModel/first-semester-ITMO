# Algorithms and Data Structures · Lab 5

## Search Trees and AVL Trees

[ITMO · Sort Me · 2026/27](https://sort-me.org/contest/688/0)

## A. Cluster Node Placement

1000 ms · 128 MB

An emergency update left several compute nodes interfering with one another because of their physical placement on the rack grid. Each available position has an integer coordinate describing its location in the data center.

To reduce thermal interference and local failures, choose K of the N positions so that the **minimum distance between any two chosen positions is as large as possible**. Determine that distance so the cluster can restart safely.

**Input**

The first line contains two integers, N (2 ≤ N ≤ 10⁴), the number of available positions, and K (1 < K < N), the number of nodes to place. The second line contains N integer coordinates `aᵢ` (aᵢ ≤ 10⁹).

**Output**

Print one integer, the largest achievable minimum distance between the K selected positions.

### Example 1

Input

```text
6 3
2 5 6 12 15 22
```

Output

```text
10
```

## B. Ordered Session Directory

2000 ms · 256 MB

A P0 incident hit the distributed services cluster. After an overnight update, Session-Router stopped synchronizing active sessions with other nodes. The system now sends ordered-key operations through a backup channel. The backup has no balancing code, persistent structures or integration with existing key-value services.

Rebuild the router’s **binary search tree** for fast insertion and lookup by rank. In production, uniformly distributed identifiers usually kept the tree reasonably balanced without special measures. Process all requests online, in arrival order.

- `+ x` inserts session ID x. If x already exists, leave the tree unchanged.
- `? k` returns the k-th smallest ID, counting from 1.

**Input**

Each line contains one request. There are 1 to 300,000 requests. Each x is an integer from 1 to 10⁹. Every `? k` query is valid, with k no greater than the current set size.

**Output**

Print the answer to every `? k` query on a separate line.

### Example 1

Input

```text
+ 1
+ 4
+ 3
+ 3
? 1
? 2
? 3
+ 2
? 3
```

Output

```text
1
3
4
3
```

## C. Draw.io

2000 ms · 256 MB

A routing module lost its binary search tree (BST) in a crash. Its debug log contains the output of `outTree`, a **preorder traversal** that visits the root, then the left subtree, then the right subtree. For every node v, all keys in its left subtree are strictly smaller than its key, and all keys in its right subtree are strictly larger. Both subtrees are themselves BSTs. The traversal uniquely determines the original tree.

Reconstruct the tree and draw it as a two-dimensional text image for the diagnostic module. Each recursive call produces a rectangle `rect(v)` for the subtree rooted at v. Let s be the decimal representation of the key `v.x`, a block one row high and as wide as the number of digits.

Arrange the left subtree image, s and the right subtree image from left to right.

- The upper-right corner of the left subtree image meets the lower-left corner of s.
- The upper-left corner of the right subtree image meets the lower-right corner of s.

The smallest rectangle enclosing the entire drawing is `rect(v)`.

**Input**

The only line contains the output of `outTree`, a space-separated sequence of pairwise distinct integers from 0 to 10⁹.

**Output**

Print `rect(root)` row by row using digits and ordinary spaces (ASCII 32). Omit trailing spaces and end every line with a newline. The total output is guaranteed to be at most 5 MB.

### Example 1

Input

```text
2 1 400 3 500
```

Output

```text
 2
1  400
  3   500
```

## D. AVL Recovery Engine

2000 ms · 256 MB

During a crash investigation, engineers discovered that the key router had stopped working. It maintains a dynamic set of keys and answers membership, successor and predecessor queries in real time. Replication failed, so the module needs a full restart.

The original router relied on its own self-balancing search tree. Standard containers require extra metadata lost in the crash. Rebuild the module using **your own AVL tree**. Replay the command log and keep the tree balanced after every operation.

| Command | Action |
|---|---|
| `insert x` | Insert x if absent. Leave an existing key unchanged. |
| `delete x` | Remove x if present. Ignore missing keys. |
| `exists x` | Print `true` if x exists and `false` otherwise. |
| `next x` | Print the smallest key strictly greater than x, or `none` if no such key exists. |
| `prev x` | Print the largest key strictly less than x, or `none` if no such key exists. |

**Input**

The input contains at most 10⁵ operations, one per line. All numbers are in the range −10⁵ to 10⁹.

**Output**

For each `exists`, `next` and `prev` operation, print the result on a separate line.

### Example 1

Input

```text
insert 2
insert 5
insert 3
exists 2
exists 4
next 4
prev 4
delete 5
next 4
prev 4
```

Output

```text
true
false
5
3
none
3
```
