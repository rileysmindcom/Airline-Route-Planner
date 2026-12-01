# Progression 2 - Pseudocode
## 1. Building the Weighted Graph
We create bidirectional flight connections by using a weighted adjacency list to creating the airport network
### Pseudocode
```cpp
BEGIN BuildGraph

    Create airport collection
    Create empty adjacency list
    Create airport code lookup map

    FOR each airport
        Store airport code and name
        Assign airport a unique graph index
        Add airport code and index to lookup map
    END FOR

    FOR each direct flight connection
        Identify starting airport
        Identify destination airport
        Store flight distance

        Add destination and distance
        to starting airport's adjacency list

        Add starting airport and distance
        to destination airport's adjacency list
    END FOR

END BuildGraph
```

## 2. Displaying Direct Flights
The distances between each airport is connected directly to the chosen airport
### Pseudocode
```cpp
BEGIN DisplayDirectFlights

    Ask user for an airport code

    Search airport lookup map

    IF airport code does not exist
        Display invalid airport message
        RETURN
    END IF

    Retrieve airport graph index

    Display selected airport

    FOR each flight in selected airport's adjacency list
        Retrieve destination airport
        Retrieve flight distance

        Display destination airport code
        Display flight distance in miles
    END FOR

END DisplayDirectFlights
```

## 3. Recursive DFS – Checking Route Reachability
By using Recursive Depth First Search can be used to determine whether the destination airport can be reached from a starting airport.
### Pseudocode
```
BEGIN HasRouteDFS(current, destination, visited)

    IF current equals destination
        RETURN TRUE
    END IF

    Mark current airport as visited

    FOR each neighboring airport

        IF neighboring airport is not visited

            IF HasRouteDFS(neighbor, destination, visited)
                RETURN TRUE
            END IF

        END IF

    END FOR

    RETURN FALSE

END HasRouteDFS
```
### Here, is the Main Process
```cpp
BEGIN CheckRoute

    Ask user for starting airport
    Ask user for destination airport

    Validate both airport codes

    IF either airport is invalid
        Display error message
        RETURN
    END IF

    Create visited structure
    Initialize all airports as unvisited

    Call HasRouteDFS(start, destination, visited)

    IF result is TRUE
        Display route exists
    ELSE
        Display no route exists
    END IF

END CheckRoute
```

## 4. Recursive DFS – Displaying Reachable Airports
We show that all of the airports are accessible from a chosen beginning airport to avoid duplicating displays.
### Pseudocode
```cpp
BEGIN DisplayReachableDFS(current, visited)

    Mark current airport as visited

    Display current airport

    FOR each neighboring airport

        IF neighboring airport is not visited

            Call DisplayReachableDFS(neighbor, visited)

        END IF

    END FOR

END DisplayReachableDFS
```

### Here, is the Main Process
```cpp
BEGIN DisplayReachableAirports

    Ask user for starting airport

    Validate airport code

    IF airport code is invalid
        Display error message
        RETURN
    END IF

    Create visited structure
    Initialize all airports as unvisited

    Display all reachable airports:

    Call DisplayReachableDFS(start, visited)

END DisplayReachableAirports
```

## 5. Shortest-Route Processing – Dijkstra's Algorithm
We can use a min-priority queue to determine the shortest total flight distance between a beginning airport, and a destination airport.
### Pseudocode
```cpp
BEGIN Dijkstra(start, destination)

    Create distance collection
    Create predecessor collection

    Set every airport distance to infinity
    Set every predecessor to undefined

    Set starting airport distance to zero

    Create an empty min-priority queue

    Insert starting airport with distance zero

    WHILE priority queue is not empty

        Remove airport with smallest tentative distance

        Retrieve current airport and distance

        IF retrieved distance is greater than
           the recorded distance
            Skip this outdated entry
            CONTINUE
        END IF

        IF current airport equals destination
            BREAK
        END IF

        FOR each neighboring airport

            Calculate new possible distance:

            new distance =
                current distance + flight distance

            IF new distance is smaller than
               recorded neighboring airport distance

                Update neighboring airport distance

                Update neighboring airport predecessor

                Insert updated distance and airport
                into priority queue

            END IF

        END FOR

    END WHILE

    IF destination distance is infinity
        Display that no route exists
        RETURN
    END IF

    Call RouteReconstruction

END Dijkstra
```

## 6. Priority-Queue Operations
By using Dijkstra's Algorithm we can process the airports based on their least distance. The binary heap is used for the min-priority queue to add new entries to eliminate the airport with the shortest distance.
### Pseudocode
```cpp
BEGIN PriorityQueueOperations

    Create empty min-priority queue

    INSERT:
        Add starting airport with distance zero

    WHILE queue is not empty

        REMOVE MINIMUM:
            Extract airport with smallest distance

        CHECK ENTRY:
            Compare extracted distance
            with currently recorded distance

        IF extracted distance is outdated
            Skip entry
        ELSE
            Process neighboring airports

            IF shorter distance is discovered
                UPDATE distance
                INSERT new queue entry
            END IF
        END IF

    END WHILE

END PriorityQueueOperations
```

## 7. Shortest-Route Reconstruction
When utilizing, and preceding data as Dijkstra's algorithm recorded, reconstructs the entire shortest path. This means that the reconstructed route will only include that airport, and has a total distance of zero if the beginning, and destination airports are the same.
### Pseudocode
```cpp
BEGIN RouteReconstruction(start, destination, predecessor)

    Create empty route collection

    Set current airport to destination

    WHILE current airport is not undefined

        Add current airport to route

        IF current airport equals start
            BREAK
        END IF

        Set current airport to its predecessor

    END WHILE

    IF starting airport was not reached
        Display that no route exists
        RETURN
    END IF

    Reverse route collection

    Display airports in starting-to-destination order

    Display total shortest distance

END RouteReconstruction
```

## 8. Network-Statistics Calculations
We calculate important information based on the airlines network data
### Pseudocode:
```cpp
BEGIN DisplayNetworkStatistics

    Set total airports to number of vertices

    Set total connections to zero
    Set largest degree to zero
    Set total degree to zero

    Set longest flight to zero
    Set shortest flight to infinity

    FOR each airport

        Count its direct connections

        Add degree to total degree

        IF degree is greater than largest degree
            Update airport with largest degree
            Update largest degree
        END IF

        FOR each flight in airport adjacency list

            IF flight distance is greater than longest flight
                Update longest flight
            END IF

            IF flight distance is less than shortest flight
                Update shortest flight
            END IF

        END FOR

    END FOR

    Divide total degree by two
    to count each bidirectional connection once

    Calculate average degree:

        Average degree = total degree / total airports

    Display total airports
    Display total direct connections
    Display airport with largest degree
    Display average degree
    Display longest direct flight
    Display shortest direct flight

END DisplayNetworkStatistics
```

## 9. Network-statistics calculations
This controls the program allowing users to access available features repeatedly
### Pseudocode
```cpp
BEGIN Main

    Initialize airport dataset

    Build weighted adjacency list

    REPEAT

        Display main menu

        Ask user for menu selection

        IF selection is 1
            Display all airports

        ELSE IF selection is 2
            Display direct flights

        ELSE IF selection is 3
            Find shortest route

        ELSE IF selection is 4
            Check route using recursive DFS

        ELSE IF selection is 5
            Display reachable airports using DFS

        ELSE IF selection is 6
            Display network statistics

        ELSE IF selection is 7
            Display exit message

        ELSE
            Display invalid menu selection
        END IF

    UNTIL selection equals 7

END Main
```


