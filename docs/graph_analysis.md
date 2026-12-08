# Graph Theory Laboratory

## Objective
This lab introduces a simple graph representation and explores core graph operations and algorithms.

## Required operations
Students must implement:

- addVertex
- addEdge
- removeVertex
- removeEdge
- containsVertex
- containsEdge
- neighbors
- weight
- BFS
- DFS
- hasPath
- shortestPath

## Analysis expectations
Students should explain:

- the adjacency list representation and its benefits;
- the time complexity of graph traversal operations;
- the difference between BFS and DFS;
- why shortest path is more complex than connectivity testing;
- how edge weights affect shortest path calculations;
- how graph algorithms scale for large networks.

## Big-O focus
Students should discuss:

- vertex insertion and lookup cost;
- adjacency list traversal cost;
- BFS and DFS complexity;
- path detection and shortest-path complexity;
- space complexity for a sparse graph representation.

## Short writing prompt
Explain why adjacency lists are often preferred over adjacency matrices for sparse graphs, and describe a scenario where a weighted graph is more realistic than an unweighted one.

## Analysis

This graph is directed and weighted and uses an adjacency list, a hash map from each vertex to a vector of its outgoing neighbors, with a second hash map holding the weight of each edge, so with V vertices and E edges it takes O(V + E) space and listing a vertex's neighbors costs only as much as the number it has. Treating hashing as constant time on average, adding a vertex, looking up a vertex, checking an edge, and reading a weight are O(1), adding an edge is O(1) amortized, removing an edge is proportional to the out-degree of its source, removing a vertex is O(V + E) because every list must be searched for incoming edges, and edgeCount is O(V) because it adds up the list sizes; with many hash collisions the lookups can degrade to linear time. Traversing all the adjacency lists is O(V + E), and so are BFS and DFS, since each vertex is expanded once and each edge is examined once, using O(V) extra space for the visited set and the queue or result (the stack in this iterative DFS can hold up to O(E) entries). BFS uses a queue and explores level by level, so it finds the route with the fewest edges in an unweighted graph, while DFS uses a stack and follows one branch as far as it can before backtracking, which suits tasks such as cycle detection and topological ordering. hasPath only has to know whether the destination is reachable, so it runs a BFS in O(V + E), but shortestPath has to compare the total cost of different routes and remember the predecessor of each vertex, so it uses Dijkstra's algorithm with a priority queue in O((V + E) log V) time for this graph and then rebuilds the path backwards. Edge weights matter because the cheapest route may use more edges than the most direct one, and Dijkstra's algorithm is only correct when weights are not negative, so negative weights would need something like Bellman-Ford at O(VE). On large networks the traversals grow linearly and Dijkstra only slightly faster than that, so memory use and cache misses often become the practical limit, and techniques such as bidirectional search or A* can reduce how much of the graph is explored. Adjacency lists are preferred over adjacency matrices for sparse graphs because a matrix always uses O(V^2) space and takes O(V) time to scan one vertex's neighbors, even when almost every entry is empty, although a matrix does give worst-case O(1) edge checks and is reasonable for dense graphs. A road map is a good example of where a weighted graph is more realistic than an unweighted one, because intersections are connected by roads with different lengths and travel times and some are one-way, so the fastest route is often not the one with the fewest roads.
