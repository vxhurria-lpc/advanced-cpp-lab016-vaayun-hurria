# Advanced Graph Algorithms Lab

## Core concepts
This assignment focuses on directed graphs, traversal methods, and strongly connected components.

### Required methods
Students should implement:
- addVertex
- addEdge
- removeVertex
- removeEdge
- containsVertex
- containsEdge
- neighbors
- weight
- inDegree
- outDegree
- bfs
- dfs
- hasPath
- shortestPath
- stronglyConnectedComponents
- isStronglyConnected

## Analysis questions
Explain:
- the difference between BFS and DFS;
- why SCC detection is useful in dependency graphs and social networks;
- how adjacency maps improve lookup and update operations;
- the complexity of traversal and SCC computation;
- how shortest-path algorithms differ from simple reachability checks.

## Writing prompt
Describe when a directed graph is more suitable than an undirected graph, and explain how SCCs reveal the structure of strongly connected regions in a network.


# Lab 16 — Directed Graphs and SCCs

## Overview
This graph is directed and weighted. Each vertex maps to its outgoing neighbors, and each
neighbor maps to that edge's weight:

    std::unordered_map<Vertex, std::unordered_map<Vertex, int>> adjacency_;

Every required method is implemented, and all 11 Catch2 tests pass. `addEdge` adds any missing
endpoints and rejects duplicate edges. `weight` returns 0 when the edge doesn't exist. `neighbors`
returns a sorted list so traversal output stays consistent. SCCs are computed with Kosaraju's
algorithm.

## Analysis

### BFS vs. DFS
Both find every vertex reachable from a start vertex, but in a different order. **BFS** uses a
queue and expands outward one layer at a time, so in an unweighted graph it reaches each vertex
using the fewest edges. **DFS** follows one path as deep as it can before backing up. It records
when each vertex finishes, and that information is what topological sorting and Kosaraju's
algorithm depend on. My `hasPath` uses BFS. My `dfs` uses the recursive `dfsVisit` helper.

### Why SCCs are useful
A strongly connected component is a maximal set of vertices where each one can reach all the
others.
- **Dependency graphs:** An SCC with more than one vertex is a circular dependency, such as
  A needs B, B needs C, and C needs A. Nothing in that group can be built or installed first.
  SCC detection identifies exactly which items are involved.
- **Social networks:** An SCC is a group where a message can get from any member to any other.
  Large SCCs show tightly connected communities, which helps with recommendations and with
  understanding how content spreads.

### How adjacency maps help
In Lab 15, each vertex's neighbors were stored in a vector, so locating a particular edge meant
scanning that vector. Using a map of neighbors gives O(1) average time for `containsEdge`,
`weight`, `addEdge` (including the duplicate check) and `removeEdge`. Removing a vertex or
counting its in-degree takes O(V), one lookup per vertex. Since the weight is stored with the
edge, there's no separate weight table to keep in sync. The trade-off is that hash maps don't keep
any order, which is why `neighbors()` sorts its output.

### Complexity
With V vertices and E edges:

| Operation                       | Time               |
|---------------------------------|--------------------|
| `bfs`, `dfs`, `hasPath`         | O(V + E)           |
| `shortestPath` (Dijkstra)       | O((V + E) log V)   |
| `transpose`                     | O(V + E)           |
| `stronglyConnectedComponents`   | O(V + E)           |
| `isStronglyConnected`           | O(V + E)           |

(Sorting the neighbor lists adds a small log factor to the traversals. It's only there to make
the output order predictable.)

Kosaraju's algorithm takes three linear passes: a DFS over the whole graph to record finish order,
building the reversed graph, and a DFS on the reversed graph in decreasing finish order, where
each DFS tree found is one SCC. `isStronglyConnected` avoids computing every component. It checks
that one vertex can reach every vertex in the original graph and also in the reversed graph.
Storing the graph takes O(V + E) memory. Each traversal needs O(V) extra for its visited set.

### Shortest path vs. reachability
`hasPath` answers a yes/no question and can stop the moment it finds the target. `shortestPath`
has to find the route with the lowest total weight. Dijkstra's algorithm explores vertices from
cheapest to most expensive using a min-heap, keeps lowering the best-known distances, and saves
`previous` links so it can rebuild the path afterward. That costs more and requires non-negative
weights. Knowing a vertex is reachable says nothing about cost. In the test graph, A→B→D costs 3
and A→C→D costs 6. Both routes use two edges, so BFS couldn't tell them apart.

## Writing Prompt

A directed graph fits whenever a relationship goes one way. Following someone doesn't mean they
follow you back, a web link doesn't create a link in return, a course can require another course
without the reverse being true, and one-way streets only allow travel in one direction.
Representing any of these with an undirected graph would add connections that don't actually
exist. Undirected graphs are a better match for relationships that really are mutual, like
friendships or two-way roads.

In a directed graph, A reaching B doesn't mean B can reach A, so "connected" needs a stricter
definition. SCCs divide the graph into its largest regions where every vertex can reach every
other one, usually because those vertices sit on shared cycles. Edges between different SCCs only
go one way. If each SCC is collapsed into a single node, the result is always an acyclic graph
that shows how the network flows as a whole: where things start, where they end up, and which
regions feed into which. In the demo graph, `{A, B, C}` and `{D, E}` are separate SCCs connected
only by C→D. Information can pass from the first group to the second but can never come back.
When the entire graph is a single SCC, it is strongly connected, and that's the property
`isStronglyConnected()` checks.