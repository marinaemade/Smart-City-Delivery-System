# Smart City Delivery System

## 1. Project Overview

Brief description of the project and its purpose.

## 2. Shortest Path - Dijkstra

### 2.1 Problem Representation

The city is represented as an undirected weighted graph G = (V, E).

- **Vertices (V):** Represent city locations and warehouses.
- **Edges (E):** Represent roads connecting two locations.
- **Weights:** Represent the non-negative travel cost of each road.

The graph is implemented using an adjacency list (`vector<vector<Edge>>`), where each location stores its neighboring locations and the corresponding road costs.

Location names are stored in a vector, and each location is assigned an integer index.

The algorithm uses:
- `dist`: Stores the shortest known distance from the selected warehouse to every location.
- `parent`: Stores the previous location in the shortest path, allowing path reconstruction.
- `priority_queue`: Selects the location with the smallest known distance.
- `INF`: Represents an unreachable location.

### 2.2 Algorithm Explanation

Dijkstra's algorithm finds the shortest paths from one selected source location to all other reachable locations in a graph with non-negative edge weights.

The algorithm works as follows:

1. Initialize all distances to infinity (`INF`), except the source warehouse, whose distance is set to zero.
2. Insert the source location into a min-priority queue.
3. Extract the location with the smallest known distance.
4. Explore all its neighboring locations.
5. Calculate the new possible distance to each neighbor.
6. If a shorter distance is found, update its distance and store the current location in the `parent` array.
7. Insert the updated distance into the priority queue.
8. Repeat until the priority queue becomes empty.
9. Reconstruct the shortest path by following the parent array backwards from the destination to the source, then reverse the path.
10. If the destination distance remains INF, display that no path exists.

### 2.3 Algorithm Choice

Dijkstra's algorithm was selected because the assignment requires finding the cheapest route from one selected warehouse to other locations.

It is suitable because all road costs are non-negative, which is a requirement for Dijkstra's algorithm.

A min-priority queue improves efficiency by always processing the location with the smallest known distance.

Unlike Floyd-Warshall, which calculates shortest paths between all pairs of locations, Dijkstra focuses on one source location and is more suitable for single-source queries, especially in sparse graphs.

### 2.4 Implementation

The implementation is divided into the following components:

| Component | Responsibility |
|---|---|
| `Edge` structure | Stores a neighboring location and its road cost. |
| `Node` | Represents a distance and location index in the priority queue. |
| `runDijkstra()` | Reads input, constructs the graph, executes Dijkstra's algorithm and displays results. |
| `dist` vector | Stores shortest distances from the source. |
| `parent` vector | Stores previous locations for path reconstruction. |
| Min-priority queue | Processes locations in increasing order of distance. |

### 2.5 Complexity Analysis

**Time Complexity: O((V + E) log V)**

The adjacency list allows efficient access to neighboring locations.

The priority queue processes distance updates efficiently. Each edge is examined during graph exploration, and priority queue operations take logarithmic time.

Graph construction in the current implementation also performs a linear search through location names for each road, requiring O(VE) time. Therefore, including this input-processing step, the overall time complexity is:

O(VE + (V + E) log V)

**Space Complexity: O(V + E)**

- The adjacency list requires O(V + E) space.
- The distance vector requires O(V).
- The parent vector requires O(V).
- The priority queue requires O(E) space in the worst case.
- The reconstructed path requires O(V).

Therefore, the overall space complexity is O(V + E).

### 2.6 Testing and Results

The module was tested using three test cases:

| Test case | Scenario | Expected result | Status |
|---|---|---|---|
| 1 | Official sample | Shortest path W → A → B → C, total cost 6 | PASS |
| 2 | Unreachable destination | B has distance INF and no path exists | PASS |
| 3 | Single location with no roads | Distance 0, path W, total cost 0 | PASS |

All three test cases produce the expected algorithm results.

Detailed inputs and outputs are provided in `tests/test_cases.txt`.

### 2.7 Conclusion

The Dijkstra module successfully calculates the shortest distances from a selected warehouse to all reachable locations and reconstructs the shortest path to a selected destination.

It also handles unreachable locations and single-location graphs. Using an adjacency list and a min-priority queue provides an efficient solution for graphs with non-negative edge weights.

## 3. Shortest Path - Floyd-Warshall

### Problem Representation
The city is an undirected weighted graph. Locations are vertices and roads are edges whose weight is the travel cost (non-negative).
The graph is stored as an n x n adjacency matrix dist (vector<vector<int>>), where dist[i][j] is the cost of the cheapest known route from location i to location j.
Initial values: dist[i][i] = 0, every road sets dist[u][v] = dist[v][u] = cost (if a road is repeated, the smaller cost is kept), and every other cell is INF (1,000,000,000), meaning "no route known".
A map<string,int> converts location names to matrix indices.
Input: number of locations and roads, the location names, then one road per line (from to cost). The program rejects invalid input (n <= 0, duplicate names, unknown location, negative cost).

### Algorithm Explanation
FloydWarshall is a dynamic programming algorithm that finds the shortest path between every pair of locations.
For each location k (taken as a possible intermediate stop), and for every pair (i, j), it checks whether going through k is cheaper: dist[i][j] = min(dist[i][j], dist[i][k] + dist[k][j])
After the loop has used every location as an intermediate stop, dist[i][j] holds the cheapest cost from i to j.
The loop over k must be the outermost loop, because the matrix after step k must already contain all shortest paths that use only the first k locations as intermediate stops.
INF handling: if dist[i][k] or dist[k][j] is INF, the update is skipped. This avoids integer overflow (INF + INF) and prevents fake distances. A pair that stays INF at the end is unreachable and is printed as INF.
The result is printed as a matrix with location names as row and column headers.

### Algorithm Choice
The module needs the distances between all pairs of locations, and Floyd–Warshall produces them all in a single run.
It is simple to implement with a matrix and handles unreachable pairs naturally.
When to use which algorithm:
Dijkstra is better for a single source (for example one warehouse) and for sparse graphs, with time about O((V + E) log V).
FloydWarshall is better when all pairs are needed, or when the graph is small or dense, since one run answers every query afterwards.
Both require non-negative costs in this assignment, which the input validation enforces.

### Time Complexity
Reading the input and building the matrix: O(V² + E).
Main triple loop: O(V³) in the best, average, and worst case, since it always runs three nested loops over V locations. The skip on INF only saves some work in practice.
Printing the matrix: O(V²).
Overall: O(V³).

### Space Complexity
The n x n distance matrix takes O(V²).
The name map and the road list add O(V + E).
Overall: O(V²) (the matrix dominates).

### Test Results
Test 1: Sample 1 from the assignment (normal case)

Input:
4 5
W A B C
W A 2
W B 6
A B 1
A C 7
B C 3

Expected output:
    W  A  B  C
W   0  2  3  6
A   2  0  1  4
B   3  1  0  3
C   6  4  3  0

Actual output:
         W    A    B    C
    W    0    2    3    6
    A    2    0    1    4
    B    3    1    0    3
    C    6    4    3    0

Result: PASS

Test 2: Sample 2 from the assignment (edge case: unreachable location)

Input:
3 1
W A B
W A 4

Expected output:
     W    A    B
W    0    4  INF
A    4    0  INF
B  INF  INF    0

Actual output:
         W    A    B
    W    0    4  INF
    A    4    0  INF
    B  INF  INF    0

Result: PASS

Test 3: Original test (a longer-looking route is cheaper)

Input:
5 6
S A B C D
S A 10
S B 3
B A 4
A C 2
B C 8
C D 7

Expected output:
     S   A   B   C   D
S    0   7   3   9  16
A    7   0   4   2   9
B    3   4   0   6  13
C    9   2   6   0   7
D   16   9  13   7   0

Actual output:
         S    A    B    C    D
    S    0    7    3    9   16
    A    7    0    4    2    9
    B    3    4    0    6   13
    C    9    2    6    0    7
    D   16    9   13    7    0

Result: PASS
Note: S to A costs 7 through B, not the direct road cost of 10.

Test 4: Edge case, single location and no roads

Input:
1 0
W

Expected output:
   W
W  0

Actual output:
         W
    W    0

Result: PASS

Test 5: Edge case, duplicate roads (the smaller cost is kept)

Input:
3 3
A B C
A B 5
A B 2
B C 4

Expected output:
   A  B  C
A  0  2  6
B  2  0  4
C  6  4  0

Actual output:
         A    B    C
    A    0    2    6
    B    2    0    4
    C    6    4    0

Result: PASS

Only the spacing differs between expected and actual output, and the values are identical.

## 4. Minimum-Cost Infrastructure

### Problem Representation:
represented by undirected weighted graph, we want to connect all locations while having min total construction cost and avoid cycles
Vertices: show different locations
Edges: show connection between 2 locations(vertices)
Weight: shows cost to build connection
Solution: use min spanning tree to connect all vertices using v-1 edges

### Algorithm Choice:
Kruskal’s algorithm is a greedy algorithm used to find min spanning tree (min cost connections), selects cheapest available edge that doesn’t make a cycle 
It is good for this problem because it chooses connections based on costs and uses disjoint sets to prevent cycle 

### Algorithm Explanation:
Steps:
1.	It reads all locations and candidate connections 
2.	Sort all edges in ascending by weight
3.	Every location belongs to separate set
4.	Try edges using smallest weight first
5.	Find function used to check 2 locations belonging to different sets
  -	If belong to different sets then use union function to combine sets and add edge to min spanning tree
  -	If belong to same set won’t add it to min spanning tree as it will create cycle
6.	It stops when # of selected edges = v-1 and calculates total cost
If # of selected edges not equal v-1 then network is disconnected and no min spanning tree

### Time Complexity:
•	Finding each location index = O(VE)
•	Sorting edges = O(E log E)
•	Find and union = O(E α(V))
•	time complexity = O(VE+ E log E)

### Space Complexity= O(V+E)

### Test Results:
| # | Type | Input | Expected Output | Actual Output |
|---|------|-------|-----------------|---------------|
| 1 | Test 1 (Connected graph) | cities=4, links=5; W A B C; W A 4; W B 2; A B 1; A C 5; B C 3 | Selected: A-B (1), W-B (2), B-C (3); Total cost: 6 | Selected: A-B (1), W-B (2), B-C (3); Total cost: 6 |
| 2 | Test 2 (disconnected graph) | cities=4, links=2; W A B C; W A 2; B C 3 | Spanning tree does not exist and network is disconnected | Spanning tree does not exist and network is disconnected |
| 3 | Test 3 (Edge case – single location) | cities=1, links=0; Cairo | Selected MST edges: None; Total cost: 0 | Selected MST edges: None; Total cost: 0 |
| 4 | Test 4 (Duplicate edges) | Cities=3, Links=4; A B C; A B 5; A B 2; B C 3; A C 10 | Selected: A-B (2), B-C (3); Total cost: 5 | Selected: A-B (2), B-C (3); Total cost: 5 |

### Minimum Spanning Tree (MST) vs Shortest Path Tree(SPT):
MST: minimize total weight(cost) of selected edges, ex: kruskal’s
SPT: minimize distance from source vertex to every other vertex, ex: Dijkstra
They both avoid cycles


## 5. Task Scheduling

### 5.1 Problem Description

The Task Scheduling module determines a valid execution order for delivery tasks based on their dependencies.

Each task must be completed before any task that depends on it. If a circular dependency exists, the system reports that no valid execution order is possible.

### 5.2 Graph Representation

The problem is represented as a directed graph G = (V, E), where:

- **V:** Represents the delivery tasks.
- **E:** Represents the dependencies between tasks.
- A directed edge U → V indicates that task U must be completed before task V.

The graph is implemented using an adjacency list.

An indegree vector stores the number of prerequisites for each task, while an unordered map associates task names with integer indices.

### 5.3 Algorithm Selection

Kahn's algorithm was selected to perform topological sorting because it efficiently determines a valid execution order and detects circular dependencies.

It is suitable because the delivery tasks must follow dependency constraints, and a valid execution order exists only when the dependency graph is acyclic (DAG).

### 5.4 Algorithm Explanation

The algorithm performs the following steps:

1. Calculate the indegree of every vertex.
2. Insert all vertices with zero indegree into a queue.
3. Remove a vertex from the queue and add it to the execution order.
4. Decrease the indegree of its adjacent vertices.
5. Insert any vertex whose indegree becomes zero into the queue.
6. Repeat until the queue becomes empty.
7. If the number of processed vertices is smaller than the total number of vertices, a cycle exists.

### 5.5 Implementation

The module is divided into three functions:

| Function | Responsibility |
|---|---|
| `runTaskScheduling()` | Reads and validates input, constructs the graph and calls the algorithm. |
| `topologicalSort()` | Implements Kahn's algorithm and returns the execution order. |
| `displayResult()` | Detects incomplete ordering and displays the result or cycle warning. |

### 5.6 Complexity Analysis

**Time Complexity: O(V + E)**

Each vertex is inserted into and removed from the queue at most once, and each directed edge is processed once.

Graph construction also requires O(V + E) expected time, assuming average constant-time hash map operations and bounded-length task names.

**Space Complexity: O(V + E)**

- The adjacency list requires O(V + E) space.
- The task vector, indegree vector, hash map, queue and execution order require O(V) additional space.

Kahn's algorithm itself requires O(V) auxiliary space, excluding the graph representation.

### 5.7 Testing and Results

The module was tested independently using automated PowerShell scripts.

| Test scenario | Expected result | Actual result | Status |
|---|---|---|---|
| Official valid graph | Confirm → Pack → Prepare → Load → Deliver | Matches expected | PASS |
| Official cyclic graph | Cycle detected | Matches expected | PASS |
| Independent tasks | A → B → C → D | Matches expected | PASS |
| Single task | Confirm | Matches expected | PASS |
| Partial cycle | Cycle detected | Matches expected | PASS |
| Original delivery scenario | Valid dependency-respecting order | Matches expected | PASS |
| Invalid input | Appropriate error message | Matches expected | PASS |
| Repeated execution | Successful recovery under tested conditions | Matches expected | PASS |

A total of 20 automated test cases were executed, including 14 single-execution tests and six repeated-execution tests.

- Passed: 20
- Failed: 0
- Success rate: 100%

Detailed test inputs and expected results are provided in the module's test documentation.

### 5.8 Conclusion

The Task Scheduling module successfully determines valid task execution orders, detects circular dependencies and handles the tested invalid input scenarios.

Kahn's algorithm provides an efficient solution with linear time complexity in the number of vertices and edges.

Integration testing with the complete Smart City Delivery System remains pending.


## 6. Vehicle Loading - 0/1 Knapsack

### Problem Representation
A delivery truck has a limited weight capacity W. There are n available orders, and each order i has a positive integer weight w[i] and a non-negative integer profit p[i]. An order must be loaded completely or not at all (0/1 choice). The goal is to choose a subset of orders whose total weight does not exceed W and whose total profit is maximum.

The input is stored in three arrays (order ID, weight, profit), and the solution is represented by a 2D dynamic programming table `dp` of size (n+1) x (W+1), where `dp[i][w]` is the maximum profit achievable using only the first i orders with a truck capacity of w.

### Algorithm Choice
We used **0/1 Knapsack with Dynamic Programming**. Each order is either taken or skipped, and the best decision for the first i orders depends only on the best results for the first i-1 orders, so the problem has optimal substructure and overlapping subproblems, which makes DP suitable.

A greedy strategy that selects orders by the highest profit-to-weight ratio is not always optimal, because orders cannot be split. Example: capacity = 5, orders A (w=3, p=5), B (w=2, p=3), C (w=4, p=7). Greedy picks C first (ratio 1.75), leaving capacity 1 unused, so the profit is 7. DP finds A + B with total weight 5 and profit 8.

### Algorithm Explanation
1. Create the table `dp` and set `dp[0][w] = 0` and `dp[i][0] = 0` (no orders or no capacity gives zero profit).
2. For each order i from 1 to n and each capacity w from 0 to W:
   - Skip the order: `dp[i][w] = dp[i-1][w]`
   - If `w[i] <= w`, also try taking it: `dp[i-1][w - w[i]] + p[i]`
   - Keep the larger of the two values.
3. The maximum profit is `dp[n][W]`.
4. **Backtracking:** start from `i = n, w = W` and move upward. If `dp[i][w] != dp[i-1][w]`, order i was selected: add it to the answer and reduce w by its weight. Otherwise it was not selected. The selected orders are then reversed to print them in the original input order, and their weights are summed.

The program also validates the input (n >= 0, W >= 0, weight > 0, profit >= 0) and prints "None" when no order fits.

### Time Complexity
O(n x W): the table has (n+1)(W+1) cells and each cell is computed in constant time. Backtracking costs O(n).

### Space Complexity
O(n x W) for the DP table. The table is kept in full (instead of a single row) because it is needed to reconstruct the selected orders.

### Test Results

| # | Type | Input | Expected Output | Actual Output |
|---|------|-------|-----------------|---------------|
| 1 | Test 1 | n=3, W=5; A 3 5; B 2 3; C 4 7 | Selected: A B, Weight: 5, Profit: 8 | Selected: A B, Weight: 5, Profit: 8 |
| 2 | Test 2 (Edge case (no order fits)) | n=2, W=2; A 3 9; B 4 10 | Selected: None, Weight: 0, Profit: 0 | Selected: None, Weight: 0, Profit: 0 |
| 3 | Test 3 | n=4, W=10; A 5 10; B 4 40; C 6 30; D 3 50 | Selected: B D, Weight: 7, Profit: 90 | Selected: B D, Weight: 7, Profit: 90 |
| 4 |  Test 4 (Edge case (no orders)) | n=0, W=5 | Selected: None, Weight: 0, Profit: 0 | Selected: None, Weight: 0, Profit: 0 |
| 5 |Test 5 (Edge case (all orders fit exactly)) | n=3, W=6; A 2 3; B 2 3; C 2 3 | Selected: A B C, Weight: 6, Profit: 9 | Selected: A B C, Weight: 6, Profit: 9 |


## 7. Conclusion
