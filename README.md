# Airline-Route-Planner
## Project Overview
The goal for my project is to build a terminal Airline Route Planner that arranges airports, and their direct aircraft connections. I'll store the distances between the airports, and the airline network using weighted graphs, and adjacency lists. Then I'll apply Dijkstra's method for using the recursive Depth First Search for identifying reachable airports, and a priority queue to find the shortest flight paths. To create a structured program using my knowledge of algorithms, data structures, and time, and space complexity.

## Challenges
Some of the challenges I've experienced were using a weighted adjacency list to arrange the airports, and direct flight connections to ensure that each connection operates through both directions, which is what was difficult at the beginning. Another challenge was implementing recursive Depth First Search to ensure that the visited vector avoided the duplicate airports, and infinite recursion when the graph had cycles. Because I needed to work through Dijkstra's method such as reconstruction the route properly using the predecessor information to update the shorter distances for the priority queue. And, at last was trying to confirm whether my network statistics because the program showed 19 connections instead of expecting 18 of them. At the end everything became necessary for my graph connections, and calculations.

## Project Video Link:
https://drive.google.com/file/d/1nP27vck2vSCgSuqTYRoKQBF8uMz5nK5S/view?usp=sharing
