# Smart City Delivery System

## 1. Project Overview

Brief description of the project and its purpose.

## 2. Shortest Path - Dijkstra

### Problem Representation
### Algorithm Explanation
### Algorithm Choice
### Time Complexity
### Space Complexity
### Test Results

## 3. Shortest Path - Floyd-Warshall

### Problem Representation
### Algorithm Explanation
### Algorithm Choice
### Time Complexity
### Space Complexity
### Test Results

## 4. Minimum-Cost Infrastructure

### Problem Representation:
represented by undirected weighted graph, we want to connect all locations while having min total construction cost and avoid cycles
Vertices: show different locations
Edges: show connection between 2 locations(vertices)
Weight: shows cost to build connection
Solution: use min spanning tree to connect all vertices using v-1 edges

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

### Algorithm Choice:
Kruskal’s algorithm is a greedy algorithm used to find min spanning tree (min cost connections), selects cheapest available edge that doesn’t make a cycle 
It is good for this problem because it chooses connections based on costs and uses disjoint sets to prevent cycle 

### Time Complexity:
•	Finding each location index = O(VE)
•	Sorting edges = O(E log E)
•	Find and union = O(E α(V))
•	time complexity = O(VE+ E log E)

### Space Complexity= O(V+E)

### Test Results:
-	connected graph: algorithm selects min cost connections and calculates total cost
-	disconnected graph: program detects when spanning tree can’t be created
-	one location graph: edge case where 1 location exists and no connection needed

### Minimum Spanning Tree (MST) vs Shortest Path Tree(SPT):
MST: minimize total weight(cost) of selected edges, ex: kruskal’s
SPT: minimize distance from source vertex to every other vertex, ex: Dijkstra
They both avoid cycles


## 5. Task Scheduling

### Problem Representation
### Algorithm Explanation
### Algorithm Choice
### Time Complexity
### Space Complexity
### Test Results

## 6. Vehicle Loading - 0/1 Knapsack

### Problem Representation
### Algorithm Explanation
### Algorithm Choice
### Time Complexity
### Space Complexity
### Test Results

## 7. Conclusion
