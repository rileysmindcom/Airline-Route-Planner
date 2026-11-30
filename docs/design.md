## Progression 1 – Design
### 1. Purpose and Behavior of the Route Planner
The main purpose of the Airline Route Planner is to create a program that uses a weighted graph to depict an airline network. So users will be able to explore airports, seeing their direct flights, identifying the lowest travel distance between two airports, and assess whether the airport is reachable. There are at least 12 airports, and 18 direct flight connects that are used in the application. And, a positive distance expressed in miles for every direct flight. Every link will be bidirectional, which means that if the two airports are connected there will be a reverse connection. So until the user chooses the Exit option, the application should repeatedly show the menu.

There are seven options the menu will display
```
1. Display All Airports
2. Display Direct Flights from an Airport
3. Find Shortest Route
4. Check Whether a Route Exists Between Two Airports
5. Display Reachable Airports
6. Display Network Statistics
7. Exit
```

### 2. Airport Representation
The structure named Airport in C++ will be used to represent each airport. There will be two members to this structure
Such as:

### Code
- Is a three letter airport code such as SAN, LAX, or SFO

### Name
- Represents the complete name of a city or airport

The airport data is then stored by the program in a vector<Airport>. So the position of each airport in the vector is represented by a distinct integer index.

#### As an example:

```
Index        Airport Code      Airport Name
0                SAN            San Diego
1                LAX            Los Angeles
2                SFO            San Francisco
3                LAS             Las Vegas
4                PHX              Phoenix
5                DEN              Denver
6                DFW          Dallas/Fort Worth
7                SEA              Seattle
8                ORD              Chicago
9                ATL              Atlanta
10               JFK              New York
11               MIA               Miami
```

This allows the program to recognize the airports by using their codes, and retrieve their data by using relevant indices because of this representation.

## 3. Flight / Edge Representation
We name the structure in C++ called Flight used to represent each direct flight

The structure will build

Destination
- Represents the airports numerical index as a connection to the current airport

Distance
- Is the miles based on direct flight distance.

We can use the lines of
```cpp
struct Flight {
    int destination;
    double distance;
};
```

To show that each flight is an edge in the weighted graph. The distance is represented by the weight assigned to the edge. This means that every flight distance is greater than zero.

## 4. Adjacency-List Design
The airline network will represent the connections between airports using a weighted adjacency list

For the planned representation. We use the lines of:
```cpp
vector<vector<Flight>> graph;
```
This explains that each inner vector will contain direct flights associated to the given airport while each vector depicts the airport. As an example San Diego would have a direct connection to Phoenix, Las Vegas, and Los Angeles. And, the flight lengths based on these locations are stored in the adjacency list. So the direct flight connections are recorded to both the adjacency lists of the airports, and the same distance because the airline network is bidirectional. This would allow the program to access an airport's direct connection without having to verify every airport. Which, make the adjacency lists helpful.

## 5. Airport Codes and Graph Vertex Indices
The program will connect the airport codes to the network vertex indices using:
```cpp
unordered_map<string, int>
```
As an example:
```
SAN → 0
LAX → 1
SFO → 2
LAS → 3
```
This means when the user inputs the airport code the program will start searching for the map to see if the airport is there or retrieves the graph index that corresponds to it. So instead of trying to access the invalid graph position, the program will show an error message if the airport code isn't located. This method is helpful to connect user input to the graph representation to offer a way to identify the airports.

## 6. Priority Queue Usage
My program will use a min-priority queue developed through a used comparator:
```cpp
std::priority_queue
```
Then arranging the airports based on their minimum such as their distance from the starting airport, and a priority queue helping with the implementation of Dijkstra's shortest path method. So every entry in the queue will be using:
- The current distance
- The airport index

The first airport will process the shortest distance. The algorithm will look for nearby airports when an airport is taken out of the priority queue. The program will need to update the distance to add a new priority queue enter if there is less distance found. Then looking for out-of-date entries. This means that if an entry is skipped its distance will exceed the smallest distance recorded currently. Until the target is reachable or there aren't any more entries for processing as it will continue. The insertion, and removal of the minimum priority element are strategies used for a priority queues actions offered by the binary heap.

## 7. Recursive Depth-First Search (DFS)
The program will use Recursive Depth-First Search used to:

#### 1. Check if there is a route between two airports
#### 2. To show that every airport can be reached from the chosen airport.

Until its located the destination will complete by examining all reachable connections as DFS will recursively search for nearby airports. The airports that have already have been visited will be tracked by using

```cpp
vector<bool> visited
```

To explain that the program will determine whether a nearby airport has been visited before examining it. DFS will proceed recursively if it hasn't. So when the graph has cycles this visited structure will stop airports from being examined continuously, and stops unbounded recursion. The recursive procedure use for route checking will return false if there isn't a reachable path, and true if the destination is discovered. The recursive function will need to show each reachable airport once per each reachable-airport traversal.

## 8. Shortest-Route Reconstruction
Dijkstra's algorithms uses two supporting vectors:

#### 1. The shortest distance between the starting airport, and each other airport stored in
```cpp
vector<double> distance
```

#### 2. This stores the airport with the shortest path
```cpp
vector<int> predecessor
```

The program will update the distance, and predecessor to an airport once it finds the shortest route. Once this method is complete the program then recreates the shortest path by the beginning of the destination, and working backwards to the preceding indices until it reaches the starting airport.

The airports will be shown from their starting to destination in a sequence by reversing the reconstructed route
#### The program will first display:
```
1. Starting airport.
2. Destination airport.
3. Complete shortest route.
4. Total distance in miles.
```
#### The program will handle different situations
The distance will be zero if the beginning, and destination airports are the same. A suitable notice is shown if there is no route. So the program will provide an error message if the airport code is incorrect.

## 9. Major Functions in the Program
The program is organized into multiple functions divided with different responsibilities to improve the readability.
```cpp
Function                                            Responsibility
initializeAirports()                        An airport dataset is created, and stored    
buildGraph()                            This creates direct flight connections to the weighted adjacency list
findAirportIndex()                      We use the airport code to get the graph index of an airport
displayAllAirports()                    That shows the names, and codes of every airport
displayDirectFlights()                  This displays the distances, and direct flights from each chosen airport.
dijkstra()                              We use a min-priority queue to determine the shortest distances
displayShortestRoute()                  This reconstructs, and displays the shortest path
hasRouteDFS()                           The program determines whether its destination can be reached by using recursive DFS
displayReachableDFS()                   This displays reachable airports by using recursive DFS
displayNetworkStatistics()              That explores the statistics about the airline network
displayMenu()                           The program represents seven menu choices
main()                                  This sets up the network by managing the main menu loops
```
Instead of putting the entire program inside of the main(), each function carries out each single task.

## 10. Input-Validation Strategy
Before operating the graph the program must verify the user input. So we should follow a validation strategy. First we verify that the menu options will range from 1 to 7, verifying the existence of the entered airport codes, the airports based on their starting, and destination. And preventing access to invalid graph indices. This ensure that there is positive flight distances. To manage the same airports based on starting point, and destination, and manage unreachable locations. This allows us to manage any incorrect menu input without closing the program. The program will show an error message, and will allow the user to proceed the program when incorrect data is entered.

## Airline Route Planner Flowchart

<img width="802" height="872" alt="Airline Route Planner(2)" src="https://github.com/user-attachments/assets/1e2638f7-4f51-4cdd-b9a2-6d689ad00089" />

