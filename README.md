# Airline-Route-Planner
## Project Overview
The goal for my project is to build a terminal Airline Route Planner that arranges airports, and their direct aircraft connections. I'll store the distances between the airports, and the airline network using weighted graphs, and adjacency lists. Then I'll apply Dijkstra's method for using the recursive Depth First Search for identifying reachable airports, and a priority queue to find the shortest flight paths. To create a structured program using my knowledge of algorithms, data structures, and time, and space complexity.

## Run the program
```cpp
./planner
```
## Airport Network Used
The program will contain 12 airports and 19 direct flight connections.
```
Code	              Airport
SAN                San Diego
LAX                Los Angeles
SFO                San Francisco
LAS                 Las Vegas
PHX                   Phoenix
DEN                   Denver
DFW              Dallas/Fort Worth
SEA                  Seattle
ORD                  Chicago
ATL                  Atlanta
JFK                  New York
MIA                    Miami
```
This means that every connection has the same distance in both directions, which is bidirectional. As an example if SAN, and LAX have a 120 mile connection in the program, LAX will have a connection to SAN. So the statistics, reach-ability, and shortest paths are not defined. So when the program runs they are calculated from the graph. This means that MIA, and JFK are made up by a minor component. And, are not connected to the other ten airports so they are connected to each other. This is done to test any unreachable locations.

### The Major Features Are:
```
AIRLINE ROUTE PLANNER

1. Display All Airports
2. Display Direct Flights from an Airport
3. Find Shortest Route
4. Check Whether a Route Exists Between Two Airports
5. Display Reachable Airports
6. Display Network Statistics
7. Exit
```

### 1. Display All Airports
We display the names, and codes of all 12 airports through the table.

### 2. We Display The Direct Flights From An Airport
The program will ask for an airport code then displaying the distances between all airports that are connected directly. As an example, if there are direct flights from SAN to LAX will be 120 miles, LAS is 330 miles, PHX is 355 miles, and SFO is 500 miles.
So the program will show an invalid airport code if there is an error.

### 3. Find The Shortest Route
Dijkstra's algorithm can determine the route with the shortest total distance after requesting the beginning, and destination airports. As an example from SAN to DEN will return in a pattern of SAN -> LAX -> DEN with a distance of 950 miles. This means that the program can deal with an invalid airport to the start, and destination. If no route exists. The program will display not only the final distance, but the path entirely.

### 4. How Do We Check the Existence Of A Route Between Two Airports?
We determine whether the destination can be reached from the starting airport from one or more direct flights by using recursive Depth First Search.

### 5. Explain the Airports That Are Reachable?
Each airport is displayed, and can be reached from the starting airport by using recursive DFS. When the graph has cycles. And, doesn't repeat airports or goes through an endless loop.

### 6. Explain The Network Statistics?
So there are 12 airports in total.
A total number of connections with direct flights of 19.
The airport with the most direct connection is DEN with 6 connections
Each airport's average number has a direct connections with 3.17
We can observe the longest direct flight gives us 1200 kilometers from JFK to MIA.
The shortest direct flight is 120 miles from SAN to LAX.
This means that the two adjacency lists each undirected connection is counted only once.

### 7. Exit
The program ends

## Data Structures, and Algorithms Used

### Weighted Graph
The models direct flights as weighted edges, and airports as vertices. This means the distance in miles is the weight.

### Adjacency List
```cpp
vector<vector<Flight>> graph
```
This will keep track of the flights that exist. In a sparse airline network, where the majority of the airports are not connected physically. This makes use of O(V + E) space instead of O(V^2) to an adjacency matrix.

```cpp
struct Airport - vector<Airport> airports
```
This keeps the complete name, and three letter code for every airport. So the airport's graph vertex index represents the location based on the vector.

```cpp
struct Flight
```
This explains the direct flight's from one distance, and destination based on its index. In the graph, each flight is shown by a single weighted edge.

## Airport Lookup
```cpp
unordered_map<string, int> airportIndex
```
This is used to connect the graph index as an example of 0, to the airport code such as SAN. Which, can prevent the program from accessing an invalid graph position that enables it to locate the airport, and reject invalid codes. The functions *san* can work the same as *SAN* through uppercase.

## Min-Priority Queue, and Binary Heap
```cpp
std::priority_queue
```
Dijkstra's algorithm uses this method to choose the next airport with the least amount of distance.

An example:
Insertion: O(log V)
Removal of the minimum O(log V)
This means that any display entry whose distance exceeds is recorded based on distance to the airport that's skipped because the shortest distance has already been discovered. And, can be outdated based on stale entries that are handled.

## Recursive Depth-First Search (DFS)
This is used to explain all reachable airports to determine whether the route exists

### Base, and stopping condition
Can return false when there are no unexplored neighbors or returns true if the current airport is the destination.
This can mark the airports that have been visited through using a
```cpp
vector<bool>
```
Which, is a visited structure
And, can reappear to nearby airports that haven't been visited.
So it can stop the airport from revisiting duplicate displays, and infinite recursion when the graph contains cycles.

## Distance Tracking
```cpp
vector<double> distances
```
So during the process of Dijkstra's algorithm, each airport's shortest distance from the starting airport is stored. This has an exception for the beginning airport, which begins at 0, and its distance starts infinitely.

## Predecessor Tracking
```cpp
vector<int> predecessor
```
This will store the airport based on each shortest path. When Dijkstra is finished the program will rebuild the route from the start to destination in order by walking backwards from the destination. To utilize the predecessors, and reversing the list.

## The Main Limitations
First is that the main data, and information of the airport network. I wouldn't treat it as an accurate representation to the actual airline schedules in the real world. Because the distances are not the actual flight times or distances. But they show the simplified numbers expressed in miles. There is no path between SAN, and JFK in this network because JFK, and MIA are only connected based on one, and another. And the graphical user interfaces, live airline data, and schedules based on ticket prices, reservations, passenger information, databases, networking, and file storage are all missing. Data isn't saved through the program between runs. When the time of the software will launch, and the airport network is defined. So the non-negative edge weights become necessary for Dijkstra's algorithm. Which, is why every flight, and distance is positive in the program.


## Challenges
Some of the challenges I've experienced were using a weighted adjacency list to arrange the airports, and direct flight connections to ensure that each connection operates through both directions, which is what was difficult at the beginning. Another challenge was implementing recursive Depth First Search to ensure that the visited vector avoided the duplicate airports, and infinite recursion when the graph had cycles. Because I needed to work through Dijkstra's method such as reconstruction the route properly using the predecessor information to update the shorter distances for the priority queue. And, at last was trying to confirm whether my network statistics because the program showed 19 connections instead of expecting 18 of them. At the end everything became necessary for my graph connections, and calculations.

## Project Video Link:
https://drive.google.com/file/d/1nP27vck2vSCgSuqTYRoKQBF8uMz5nK5S/view?usp=sharing

## References
Course materials:
    Binary Heaps
    Graphs
    Recursions
    Space Constraints

## Information, and Links Based On The C++ Material:
    std::vector - https://en.cppreference.com/w/cpp/container/vector.html
    std::priority_queue - https://en.cppreference.com/w/cpp/container/priority_queue.html
    Custom comparators for std::priority_queue
    std::numeric_limits - https://en.cppreference.com/w/cpp/types/numeric_limits.html
    References and const correctness
