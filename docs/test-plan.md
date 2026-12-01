# Progression 4 - Testing
## 1. Display all airports.

#### Test 	      
Display all airports
#### Input 	      
Select option 1 
#### Expected Result
The program will display all 12 airports together with their names, three letter codes are all displayed by the application
#### Actual Result 	
All 12 airports with their names, and codes were successfully shown by the program
#### Pass/Fail
Pass

## 2. Display direct flights from a valid airport.
#### Test
Display direct flights from a valid airport
#### Input
Type SAN after choosing menu option 2
#### Expected Result
The program supposed to display San Diego's direct connections to LAX 120 miles, LAS 330 miles, PHX 355 miles, and SFO 500 miles shown in the program.
#### Actual Result 	
My result was that four direct flights from SAN to Lax is 120 miles, LAS 330 miles, PHX 355 miles, and SFO 500 miles were all shown by the program.
#### Pass/Fail
Pass

## 3. Enter an invalid airport code.
#### Test
Enter an invalid airport code to display direct flights
#### Input
We select menu option 2, and enter XYZ
#### Expected Result
The program will show an invalid airport code. As it avoids accessing an invalid graph index by going back to the main menu.
#### Actual Result 	
My result is that an invalid airport code was successfully shown by the program. And, didn't access an invalid graph index before returning to the main menu.
#### Pass/Fail
Pass

## 4. Find a shortest route between directly connected airports.
#### Test
Determine the shortest path between airports that are connected directly.
#### Input
Choose menu option 3, and type LAX as the destination airport, and SAN at the beginning airport.
#### Expected Result
The program is expected to display the 120 miles travel from SAN to LAX
#### Actual Result 	
SAN -> LAX resulted in a total distance of 120 miles by the program
#### Pass/Fail
Pass
## 5. Find a shortest route requiring multiple flights.
#### Test
Find the shortest path that is necessary for several flights
#### Input
Choose menu option 3. And, type DEN as the destination airport, and SAN at the beginning of the airport.
#### Expected Result
The program will display a total distance of 950 miles as the program shows SAN -> LAX -> DEN
#### Actual Result 	
After running the program SAN -> LAX -> DEN gave me a result of a distance of 950 miles shown by the program
#### Pass/Fail
Pass

## 6. Test a case where multiple possible routes exist and verify that the route with the smallest total distance is selected.
#### Test
We test multiple routes to verify whether the shortest total distance is selected
#### Input
Choose menu option 3. And, type DEN as the destination airport, and SAN at the beginning airport.
#### Expected Result
Instead of choosing SAN -> PHX -> DEN, which have a total distance of 955 miles the program will choose SAN -> LAX -> DEN as the program is expected to result in a total distance of 950 miles
#### Actual Result 	
My result was a total distance of 950 miles as the program chooses SAN -> LAX -> DEN showing that the shortest route was chosen.
#### Pass/Fail
Pass

## 7. Test a route where a better distance to an airport is discovered after that airport was previously added to the priority queue.
#### Test
Check whether the shorter route is found after an airport's initial queue entry. Dijkstra's method adjusts to the airport's distance
#### Input
Choose menu option 3. Enter SFO as the destination airport, and SAN at the beginning airport.
#### Expected Result
Instead of choosing the direct SAN to SFO route, which is 500 miles the program will choose SAN -> LAX -> SFO with a total distance of 460 miles. After finding the shortest path through LAX as the computer discovers SFO's distance.
#### Actual Result 	
My results displayed SAN -> LAX -> SFO with the total distance of 460 miles instead of the route to 500 miles.
#### Pass/Fail
Pass

## 8. Use the same airport as start and destination.
#### Test
Look for a route with the same beginning, and destination airports
#### Input
Choose menu option 3, and enter SAN for both the destination, and original airport.
#### Expected Result
The programs expected result is to show a total distance of zero miles displaying SAN as the shortest route to indicate that the beginning, and destination are the same.
#### Actual Result 	
My program results were a total distance of 0 miles showed SAN as the quickest route, and that the beginning, and destination airports were the same.
#### Pass/Fail
Pass

## 9. Test an unreachable destination.
#### Test
Look for a path with connecting airports that are not connected to the same network.
#### Input
Choose menu option 3. And, type JFK as the destination airport, and SAN as the beginning airport.
#### Expected Result
The expected results are that the program will indicate that there is no path between SAN, and JFK. This is because JFK is not connected to the SAN network.
#### Actual Result 	
My program resulted that there isn't a route between SAN, and JFK.
#### Pass/Fail
Pass
## 10. Verify route reconstruction displays airports in the correct order.
#### Test
Check that the airports at the beginning to the destination are displayed through the shortest route.
#### Input
Select menu option 3. By typing SAN as the starting airport, and DEN as the destination.
#### Expected Result
The program is expected to result the proper order of SAN -> LAX -> DEN. Instead of showing the route in reverse.
#### Actual Result 	
My program result was a total distance of 950 miles as displayed through the shortest route in proper order of SAN -> LAX -> DEN.
#### Pass/Fail
Pass

## 11. Verify recursive DFS finds a reachable airport.
#### Test
Check to see if recursive DFS will find a reachable destination.
#### Input
Choose menu option 4. And, type SAN as the beginning airport, and DEN as the destination.
#### Expected Result
The program will show that there is a route between SAN, and DEN
#### Actual Result
My actual result displays A route that exists between SAN, and DEN.
#### Pass/Fail
Pass

## 12. Verify DFS reports an unreachable airport correctly.
#### Test
Check if recursive DFS reports no route exists.
#### Input
Select menu option 4, and type JFK as the destination airport, and SAN as the beginning airport
#### Expected Result
The program will show that there isn't a path connecting SAN, and JFK
#### Actual Result 	
My actual results were that the program has shown that there isn't a path between SAN, and JFK.
#### Pass/Fail
Pass

## 13. Verify reachable-airport traversal does not duplicate airports.
#### Test
Make sure that Depth First Search shows only reachable airports
#### Input
Enter SAN after selecting menu option 5
#### Expected Result
The program will display that reachable airports without the need to enter an airport code. So airports can't be added to the reachable collection more than once because of the visited vector
#### Actual Result 	
My program shows no duplicate airport codes, and that the program has shown the reachable airports from SAN. That all nine options are reachable shown by LAX, SFO, LAS, PHX, DEN, DFW, SEA, ORD, and ATL.
#### Pass/Fail
Pass

## 14. Verify cycles do not cause infinite recursion.
#### Test
Test if the recursive Depth First Search can navigate a network safely that contains cycles.
#### Input
Enter SAN after selecting menu option 5
#### Expected Result
Without endless recursion the program will finish the traverse, and go back to the menu. The Airports have already been visited, and can't be repeatedly explored because of the visited vector.
#### Actual Result 	
My program results showed that the airport traversal from SAN went back to the main menu completing the reachable airport traversal. Which, means that without endless recursion the traverse came to an end.
#### Pass/Fail
Pass

## 15. Verify network statistics.
#### Test
Show the statistics for the airline network
#### Input
Select the sixth option on the menu
#### Expected Result
The program will show the network statistics such as twelve airports in all. 18 direct connections in total. DEN is the airport with the most connections out of 6 connections. With an average degree of 3.00. The longest direct flight is 1200 miles from JFK to MIA. And shortest direct flight as 120 miles from SAN to LAX.
#### Actual Result 	
My results were that the network statistics included 12 airports, 19 direct connections, DEN with 6 connections, and an average degree of 3.17 as the longest direct flight from JFK to MIA at 1200.00 miles, and the shortest direct flight from SAN to LAX at 120.00 miles, as displayed by the program.
#### Pass/Fail
Partial
- Because the numbers were displayed properly. The average degree, and total connections aren't what was expected. So instead of 18, and 3.00, the program has claimed 19 direct connections, and the average degree of 3.17.
