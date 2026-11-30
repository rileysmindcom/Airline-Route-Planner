#include <iostream>
#include <vector>
#include <string>
#include <unordered_map>
#include <queue>
#include <limits>
#include <algorithm>
#include <iomanip>
#include <functional>
#include <cctype>

using namespace std;

struct Airport
{
    string code;
    string name;
};

struct Flight
{
    int destination;
    double distance;
};

struct RouteResult
{
    bool found;
    double totalDistance;
    vector<int> route;
};

class AirlineRoutePlanner
{
private:
    vector<Airport> airports;

    vector<vector<Flight>> graph;

    unordered_map<string, int> airportIndex;

    string normalizeCode(string code) const
    {
        for (char& character : code)
        {
            character = static_cast<char>(
                toupper(static_cast<unsigned char>(character))
                );
        }

        return code;
    }

    int findAirportIndex(const string& code) const
    {
        string normalizedCode = normalizeCode(code);

        auto found = airportIndex.find(normalizedCode);

        if (found == airportIndex.end())
        {
            return -1;
        }

        return found->second;
    }

    void addFlight(int source, int destination, double distance)
    {
        graph[source].push_back({ destination, distance });
        graph[destination].push_back({ source, distance });
    }

    bool dfsReachable(
        int current,
        int destination,
        vector<bool>& visited
    ) const
    {
     
        if (current == destination)
        {
            return true;
        }

        visited[current] = true;

        for (const Flight& flight : graph[current])
        {
            int nextAirport = flight.destination;

            if (!visited[nextAirport])
            {
                if (dfsReachable(nextAirport, destination, visited))
                {
                    return true;
                }
            }
        }

        return false;
    }

    void dfsDisplay(
        int current,
        int startingAirport,
        vector<bool>& visited,
        vector<int>& reachable
    ) const
    {
        visited[current] = true;

        if (current != startingAirport)
        {
            reachable.push_back(current);
        }

        for (const Flight& flight : graph[current])
        {
            int nextAirport = flight.destination;

            if (!visited[nextAirport])
            {
                dfsDisplay(
                    nextAirport,
                    startingAirport,
                    visited,
                    reachable
                );
            }
        }
    }

    vector<int> reconstructRoute(
        int start,
        int destination,
        const vector<int>& predecessor
    ) const
    {
        vector<int> route;

        int current = destination;

        while (current != -1)
        {
            route.push_back(current);

            if (current == start)
            {
                break;
            }

            current = predecessor[current];
        }

        if (route.empty() || route.back() != start)
        {
            return {};
        }

        reverse(route.begin(), route.end());

        return route;
    }

public:

    AirlineRoutePlanner()
    {
        initializeAirports();
        buildGraph();
    }

    void initializeAirports()
    {
        airports =
        {
            {"SAN", "San Diego"},
            {"LAX", "Los Angeles"},
            {"SFO", "San Francisco"},
            {"LAS", "Las Vegas"},
            {"PHX", "Phoenix"},
            {"DEN", "Denver"},
            {"DFW", "Dallas/Fort Worth"},
            {"SEA", "Seattle"},
            {"ORD", "Chicago"},
            {"ATL", "Atlanta"},
            {"JFK", "New York"},
            {"MIA", "Miami"}
        };

        graph.resize(airports.size());

        for (int i = 0; i < static_cast<int>(airports.size()); i++)
        {
            airportIndex[airports[i].code] = i;
        }
    }

    void buildGraph()
    {

        addFlight(0, 1, 120);   // SAN - LAX
        addFlight(1, 2, 340);   // LAX - SFO
        addFlight(2, 3, 570);   // SFO - LAS
        addFlight(3, 4, 300);   // LAS - PHX
        addFlight(4, 5, 600);   // PHX - DEN
        addFlight(5, 6, 650);   // DEN - DFW
        addFlight(6, 7, 730);   // DFW - SEA
        addFlight(7, 8, 850);   // SEA - ORD
        addFlight(8, 9, 600);   // ORD - ATL


        addFlight(0, 3, 330);   // SAN - LAS
        addFlight(0, 4, 355);   // SAN - PHX
        addFlight(2, 7, 680);   // SFO - SEA
        addFlight(5, 8, 900);   // DEN - ORD
        addFlight(6, 9, 720);   // DFW - ATL
        addFlight(1, 5, 830);   // LAX - DEN
        addFlight(2, 5, 960);   // SFO - DEN
        addFlight(0, 2, 500);   // SAN - SFO
        addFlight(5, 7, 900);   // DEN - SEA

        addFlight(10, 11, 1200); // JFK - MIA
    }

    void displayAllAirports() const
    {
        cout << "\n========== ALL AIRPORTS ==========\n";

        cout << left
            << setw(12) << "Code"
            << "Airport Name\n";

        cout << "----------------------------------\n";

        for (const Airport& airport : airports)
        {
            cout << left
                << setw(12) << airport.code
                << airport.name << '\n';
        }

        cout << "==================================\n";
    }

    void displayDirectFlights() const
    {
        string code;

        cout << "\nEnter airport code: ";
        cin >> code;

        int index = findAirportIndex(code);

        if (index == -1)
        {
            cout << "\nInvalid airport code.\n";
            return;
        }

        cout << "\nDirect flights from "
            << airports[index].code << ":\n\n";

        if (graph[index].empty())
        {
            cout << "No direct flights available.\n";
            return;
        }

        cout << left
            << setw(12) << "Airport"
            << "Distance\n";

        cout << "--------------------------\n";

        for (const Flight& flight : graph[index])
        {
            cout << left
                << setw(12)
                << airports[flight.destination].code
                << flight.distance
                << " miles\n";
        }
    }

    RouteResult dijkstra(int start, int destination) const
    {
        const int numberOfAirports =
            static_cast<int>(airports.size());

        vector<double> distances(
            numberOfAirports,
            numeric_limits<double>::infinity()
        );

        vector<int> predecessor(numberOfAirports, -1);

        priority_queue<
            pair<double, int>,
            vector<pair<double, int>>,
            greater<pair<double, int>>
        > priorityQueue;

        distances[start] = 0;

        priorityQueue.push({ 0, start });

        while (!priorityQueue.empty())
        {
            
            double currentDistance = priorityQueue.top().first;
            int currentAirport = priorityQueue.top().second;

            priorityQueue.pop();

            if (currentDistance > distances[currentAirport])
            {
                continue;
            }

            if (currentAirport == destination)
            {
                break;
            }

            for (const Flight& flight : graph[currentAirport])
            {
                int nextAirport = flight.destination;

                double newDistance =
                    currentDistance + flight.distance;

                if (newDistance < distances[nextAirport])
                {
                    distances[nextAirport] = newDistance;

                    predecessor[nextAirport] = currentAirport;

                    priorityQueue.push({
                        newDistance,
                        nextAirport
                        });
                }
            }
        }

        if (distances[destination] ==
            numeric_limits<double>::infinity())
        {
            return { false, 0, {} };
        }

        vector<int> route = reconstructRoute(
            start,
            destination,
            predecessor
        );

        return {
            true,
            distances[destination],
            route
        };
    }

    void displayShortestRoute() const
    {
        string startCode;
        string destinationCode;

        cout << "\nStarting airport: ";
        cin >> startCode;

        cout << "Destination airport: ";
        cin >> destinationCode;

        int start = findAirportIndex(startCode);
        int destination = findAirportIndex(destinationCode);

        if (start == -1 || destination == -1)
        {
            cout << "\nInvalid airport code.\n";
            return;
        }

        if (start == destination)
        {
            cout << "\nStarting and destination airports are the same.\n";

            cout << "Shortest Route: "
                << airports[start].code << '\n';

            cout << "Total Distance: 0 miles\n";

            return;
        }

        RouteResult result = dijkstra(start, destination);

        if (!result.found)
        {
            cout << "\nNo route exists between "
                << airports[start].code
                << " and "
                << airports[destination].code
                << ".\n";

            return;
        }

        cout << "\n========== SHORTEST ROUTE ==========\n";

        cout << "Starting Airport: "
            << airports[start].code << '\n';

        cout << "Destination: "
            << airports[destination].code << "\n\n";

        cout << "Shortest Route:\n";

        for (size_t i = 0; i < result.route.size(); i++)
        {
            cout << airports[result.route[i]].code;

            if (i < result.route.size() - 1)
            {
                cout << " -> ";
            }
        }

        cout << "\n\nTotal Distance: "
            << result.totalDistance
            << " miles\n";

        cout << "====================================\n";
    }

    void checkRouteExists() const
    {
        string startCode;
        string destinationCode;

        cout << "\nStarting airport: ";
        cin >> startCode;

        cout << "Destination airport: ";
        cin >> destinationCode;

        int start = findAirportIndex(startCode);
        int destination = findAirportIndex(destinationCode);

        if (start == -1 || destination == -1)
        {
            cout << "\nInvalid airport code.\n";
            return;
        }

        vector<bool> visited(airports.size(), false);

        bool routeExists = dfsReachable(
            start,
            destination,
            visited
        );

        cout << '\n';

        if (routeExists)
        {
            cout << "A route exists between "
                << airports[start].code
                << " and "
                << airports[destination].code
                << ".\n";
        }
        else
        {
            cout << "No route exists between "
                << airports[start].code
                << " and "
                << airports[destination].code
                << ".\n";
        }
    }

    void displayReachableAirports() const
    {
        string code;

        cout << "\nStarting airport: ";
        cin >> code;

        int start = findAirportIndex(code);

        if (start == -1)
        {
            cout << "\nInvalid airport code.\n";
            return;
        }

        vector<bool> visited(airports.size(), false);

        vector<int> reachable;

        dfsDisplay(
            start,
            start,
            visited,
            reachable
        );

        cout << "\nAirports reachable from "
            << airports[start].code << ":\n\n";

        if (reachable.empty())
        {
            cout << "No other airports are reachable.\n";
            return;
        }

        for (int airport : reachable)
        {
            cout << airports[airport].code
                << " - "
                << airports[airport].name
                << '\n';
        }

        cout << "\nTotal reachable airports: "
            << reachable.size() << '\n';
    }

    void displayNetworkStatistics() const
    {
        int totalAirports = static_cast<int>(airports.size());

        int totalConnections = 0;

        int largestDegree = -1;
        int highestDegreeAirport = 0;

        int totalDegrees = 0;

        double shortestFlight =
            numeric_limits<double>::infinity();

        double longestFlight = 0;

        int shortestSource = -1;
        int shortestDestination = -1;

        int longestSource = -1;
        int longestDestination = -1;

        for (int i = 0; i < totalAirports; i++)
        {
            int degree = static_cast<int>(graph[i].size());

            totalDegrees += degree;

            if (degree > largestDegree)
            {
                largestDegree = degree;
                highestDegreeAirport = i;
            }

            for (const Flight& flight : graph[i])
            {
                
                if (i < flight.destination)
                {
                    totalConnections++;

                    if (flight.distance < shortestFlight)
                    {
                        shortestFlight = flight.distance;
                        shortestSource = i;
                        shortestDestination = flight.destination;
                    }

                    if (flight.distance > longestFlight)
                    {
                        longestFlight = flight.distance;
                        longestSource = i;
                        longestDestination = flight.destination;
                    }
                }
            }
        }

        double averageDegree =
            static_cast<double>(totalDegrees) / totalAirports;

        cout << "\n========== NETWORK STATISTICS ==========\n";

        cout << "Total Airports: "
            << totalAirports << '\n';

        cout << "Total Direct Connections: "
            << totalConnections << '\n';

        cout << "Airport with Most Connections: "
            << airports[highestDegreeAirport].code
            << " ("
            << largestDegree
            << " connections)\n";

        cout << fixed << setprecision(2);

        cout << "Average Degree: "
            << averageDegree << '\n';

        cout << "Longest Direct Flight: "
            << airports[longestSource].code
            << " -> "
            << airports[longestDestination].code
            << " ("
            << longestFlight
            << " miles)\n";

        cout << "Shortest Direct Flight: "
            << airports[shortestSource].code
            << " -> "
            << airports[shortestDestination].code
            << " ("
            << shortestFlight
            << " miles)\n";

        cout << "========================================\n";
    }

    void displayMenu() const
    {
        cout << "\n";
        cout << "====================================\n";
        cout << "       AIRLINE ROUTE PLANNER        \n";
        cout << "====================================\n";

        cout << "1. Display All Airports\n";
        cout << "2. Display Direct Flights from an Airport\n";
        cout << "3. Find Shortest Route\n";
        cout << "4. Check Whether a Route Exists\n";
        cout << "5. Display Reachable Airports\n";
        cout << "6. Display Network Statistics\n";
        cout << "7. Exit\n";

        cout << "====================================\n";
        cout << "Enter your choice: ";
    }

    void run()
    {
        int choice = 0;

        do
        {
            displayMenu();

            if (!(cin >> choice))
            {
                if (cin.eof())
                {
                    cout << "\nInput ended. Exiting program.\n";
                    break;
                }

                cout << "\nInvalid input. Please enter a number.\n";

                cin.clear();

                cin.ignore(
                    numeric_limits<streamsize>::max(),
                    '\n'
                );

                continue;
            }

            switch (choice)
            {
            case 1:
                displayAllAirports();
                break;

            case 2:
                displayDirectFlights();
                break;

            case 3:
                displayShortestRoute();
                break;

            case 4:
                checkRouteExists();
                break;

            case 5:
                displayReachableAirports();
                break;

            case 6:
                displayNetworkStatistics();
                break;

            case 7:
                cout << "\nThank you for using "
                    << "Airline Route Planner!\n";
                break;

            default:
                cout << "\nInvalid menu selection. "
                    << "Please choose 1-7.\n";
                break;
            }

        } while (choice != 7);
    }
};

int main()
{
    AirlineRoutePlanner planner;

    planner.run();

    return 0;
}
