## Module 4 — Task Scheduling

### 1. Problem Description

The Task Scheduling module determines a valid execution order for delivery tasks based on their dependencies. Each task must be completed before any task that depends on it. If a circular dependency exists, the system reports that no valid execution order is possible.

### 2. Graph Representation

The problem is represented as a directed graph G = (V, E), where:

- V represents the delivery tasks.
- E represents the dependencies between tasks.
- A directed edge U → V indicates that task U must be completed before task V.

The graph is implemented using an adjacency list. An indegree vector stores the number of prerequisites for each task, while an unordered map associates task names with integer indices.

### 3. Algorithm Selection

Kahn's algorithm was selected to perform topological sorting because it efficiently determines a valid execution order and detects circular dependencies.

The algorithm performs the following steps:

1. Calculate the indegree of every vertex.
2. Insert all vertices with zero indegree into a queue.
3. Remove a vertex from the queue and add it to the execution order.
4. Decrease the indegree of its adjacent vertices.
5. Insert any vertex whose indegree becomes zero into the queue.
6. Repeat until the queue becomes empty.
7. If the number of processed vertices is smaller than the total number of vertices, a cycle exists.

### 4. Implementation

The module is divided into three functions:

| Function | Responsibility |
|---|---|
| runTaskScheduling() | Reads and validates input, constructs the graph and calls the algorithm. |
| topologicalSort() | Implements Kahn's algorithm and returns the execution order. |
| displayResult() | Detects incomplete ordering and displays the result or cycle warning. |

### 5. Complexity Analysis

**Time Complexity: O(V + E)**

Each vertex is inserted into and removed from the queue at most once, and each directed edge is processed once.

Graph construction also requires O(V + E) expected time, assuming average constant-time hash map operations and bounded-length task names.

**Space Complexity: O(V + E)**

The adjacency list requires O(V + E) space. The task vector, indegree vector, hash map, queue and execution order require O(V) additional space.

Kahn's algorithm itself requires O(V) auxiliary space, excluding the graph representation.

### 6. Testing and Results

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

### 7. Conclusion

The Task Scheduling module successfully determines valid task execution orders, detects circular dependencies and handles the tested invalid input scenarios. Kahn's algorithm provides an efficient solution with linear time complexity in the number of vertices and edges.

Integration testing with the complete Smart City Delivery System remains pending.