# Progression 3 - Analysis
### 1. DFS time complexity in terms of vertices V and edges E
The Airline Route Planner uses Depth First Search to show that all reachable airports can determine whether one airport can reach another. DFS will recursively investigate any nearby airports. To avoid any recurrent research, a visited structure ensures that each airport is processed just once.

Depth First Search Time Complexity is
```
O(V + E)
```

This means that:
V - Represents the number of vertices such as airports
E - Is the number of edges, and connections for a direct flight

So the program will look for each airport's direct flight connections within a maximum of one visit. In the worst scenario, DFS visits every V airport to look at every E edge in the connected network. So using an adjacency list will result in the temporal complexity of O(V + E).
### 2. DFS auxiliary space, including the visited structure and recursion stack
To track any visited airports to handle recursive function calls, and recursive DFS would need more memory. So there are two primary memory needs are:

#### Structure Visited: O(V)

This means that the visited structure will keep track of whether an airport has previously visited. Every airport in the graph has one item in it.

#### Stack of Recursions O(V)
Because Depth First Search makes use of recursive function calls, more stack memory is needed for each call. When investigating a network, the recursion depth in the worst situation can reach V. So the complexity of the auxiliary space is

##### O(V)

O(V) space is necessary for both recursion stack, and the visited structure. Because Big-O notation will ignore constant factors as they remain O(V) when combined

### 3. Dijkstra's expected time complexity using an adjacency list and binary heap
The shortest total flight distance between two airports is determine by using Dijkstra's method. The Airline Route Planner makes use of a binary heap backed by a min-priority queue, and a weighted adjacency list. The algorithm looks for nearby airports to choose the airport with the shortest distance. So a new entry is added to the priority queue, and the distance is updated when a shorter route is found.

The expected time complexity is
```
O((V + E) log V)
```
We can identify:
V - Is the number of airports
E - Represents the number of direct flight shown by their connections
log V - Is the logarithmic cost of binary heap operations.

The program can analyze the current flight connections without having to examine every airport combination to the adjacency list. The airport with the shortest distance would work well chosen by the priority queue. There would be more than one entry for an airport because of this implementation that employs the priority queue changes. When outdated entries are deleted, and skipped.

Another way of using a conservative time complexity is the formula:
```
O((V + E) log E)
```
This becomes useful for a simple graph.

### 4. Binary-heap insertion and removal complexity
Airports are arranged based on a priority queue to their distances using a binary heap. The minimum priority element's insertion, and removal are two important processes:

#### Insertion: O(log V)
This means that the binary heap positions newly inserted airport entries. To keep this order so the heap can push the new item upward. The usual heap size analysis, insertion will take O(log V) time because the height of a binary heap is proportional to log V.

#### Removal of Minimum: O(log V)
This is when the binary heap will substitute the final element for the root when the smallest distance item is eliminated. There is a replacement element moved downward by the heap until the heap property is restored. Based on the head size analysis will delete the smallest element that takes O(log V) time because the heap height is O(log V)

So the more correct the operation bound is O(log E) because the queue can contain O(E) entries with slower updates.

### 5. Adjacency-list space complexity in terms of V and E
The weighted adjacency list is used by the Airline Route Planner, and through the airline network.

The list of the adjacencies hold
V - the airport vertices
E - the direct flight connections

A list of nearby airports can be associated to the flight distances to keep up with the date of each airport. This is because of the bidirectional connections in the network as each connection is recorded twice in the adjacency list of each airport.

The complexity of the adjacency list space is
#### O(V + E)

This means that O(V) space is needed to the airport collection while O(E) space is needed for the adjacency lists. So the program can make use of the airport code, and map, which can add O(V) space. So the total O(V + E) complexity would remain unchanged as a result. Because it will only keep track of connections that are present in the airline network of an adjacency list.
### 6. Adjacency-matrix space complexity in terms of V
The airline network is represented as a two-dimensional adjacency matrix. So every airport will connect to every other airport shown by each column, and row. The matrix has V multiplied by V entries based on V airports. The complexity of the adjacency matrix space is 

#### O(V^2)

This shows that the number of airports will rise, and memory increases at a quadratic rate. So the matrix will reserve an item to represent the potential flight in this case where two airports are not directly connected. This results in the sparse airline network of an adjacency matrix that may need more memory than the adjacency list.

### 7. The 10,000-airport space-constraint scenario
Let's say that the airline network will grow to 10,000 airports. However only a few of them will have direct connections to other airports. This is because the adjacency list will only keep track of the actual flight connections. Then let's say that every airport will have five direct connections on average. So there would be around the number of undirected connections. 
This can be calculated by solving:
```
10,000 * 5 / 2 = 25,000 connections
```

This means that the adjacency list would have to store
1. 10,000 airport vertices
2. 25,000 undirected connections
3. 50,000 adjacency list entries because every link is stored through both directions.

So the space complexity would be:
#### O(V + E)

This means that the adjacency matrix would require:
10,000 times 10,000 = 100,000,000 entries

This results the space complexity as
#### O(V^2)

Because there are only around 25,000 direct connections the matrix would still need to reserve 100 million entries. Meaning its memory is based on the actual number of airports, and connections instead of all airport combinations. So I would go for the adjacency list. The big airline network where each airport will have direct connections to a smaller number of airports, which will make the adjacency list more useful.
