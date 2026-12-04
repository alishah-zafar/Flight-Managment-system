#ifndef GRAPH_H
#define GRAPH_H

#include <iostream>
#include <vector>
#include <string>
#include <queue>
#include <algorithm>
#include <climits>

#include "heap1.cpp"

using namespace std;

class Graph
{
private:
    struct Edge
    {
        int destination;
        int flightID;
    };

    // Airport names
    vector<string> airports;

    // Directed adjacency list
    vector<vector<Edge>> adj;

    // Find airport index
    int getIndex(string name)
    {
        for (int i = 0; i < airports.size(); i++)
        {
            if (airports[i] == name)
                return i;
        }

        return -1;
    }

    // Add airport if it doesn't exist
    int addAirport(string name)
    {
        int index = getIndex(name);

        if (index != -1)
            return index;

        airports.push_back(name);
        adj.push_back(vector<Edge>());

        return airports.size() - 1;
    }

    // Sort outgoing edges by Flight ID
    void sortEdges(int index)
    {
        sort(adj[index].begin(), adj[index].end(),
             [](Edge a, Edge b)
             {
                 return a.flightID < b.flightID;
             });
    }

    // Check whether an edge already exists
    bool edgeExists(int id)
    {
        for (int i = 0; i < adj.size(); i++)
        {
            for (int j = 0; j < adj[i].size(); j++)
            {
                if (adj[i][j].flightID == id)
                    return true;
            }
        }

        return false;
    }

    // Display one route
    template <typename BST>
    void printRoute(
        vector<int> &route,
        vector<int> &flightIDs,
        int fare,
        BST &bst)
    {
        cout << "\nRoute: ";

        for (int i = 0; i < route.size(); i++)
        {
            cout << airports[route[i]];

            if (i != route.size() - 1)
                cout << " -> ";
        }

        cout << "\nFlight IDs: ";

        for (int i = 0; i < flightIDs.size(); i++)
        {
            cout << flightIDs[i] << " ";
        }

        cout << "\nNumber of Legs: "
             << flightIDs.size();

        cout << "\nTotal Fare: PKR "
             << fare << endl;
    }

public:
    // =========================================
    // 1. BUILD GRAPH FROM HEAP
    // =========================================

    template <typename BST>
    void buildGraph(Heap &h, BST &bst)
    {
        airports.clear();
        adj.clear();

        cout << "\nBuilding Airport Network...\n";

        for (int i = 0; i < h.size; i++)
        {
            flight f;

            int id = h.heap[i].flightID;

            // Verify flight exists in BST
            if (!bst.getFlight(id, f))
            {
                cout << "Skipping Flight ID "
                     << id
                     << ": Not found in BST."
                     << endl;

                continue;
            }

            addFlightEdge(f);
        }

        cout << "Airport Network Built Successfully!"
             << endl;
    }

    // =========================================
    // 2. ADD FLIGHT EDGE
    // =========================================

    void addFlightEdge(flight f)
    {
        if (edgeExists(f.flightID))
        {
            cout << "Flight edge already exists!"
                 << endl;
            return;
        }

        int source = addAirport(f.source);

        int destination = addAirport(f.destination);

        Edge e;

        e.destination = destination;
        e.flightID = f.flightID;

        adj[source].push_back(e);

        sortEdges(source);
    }

    // =========================================
    // 3. REMOVE FLIGHT EDGE
    // =========================================

    void removeFlightEdge(int id)
    {
        for (int i = 0; i < adj.size(); i++)
        {
            for (int j = 0; j < adj[i].size(); j++)
            {
                if (adj[i][j].flightID == id)
                {
                    adj[i].erase(adj[i].begin() + j);

                    cout << "Flight edge removed: "
                         << id << endl;

                    return;
                }
            }
        }
    }

    // =========================================
    // 4. DISPLAY NETWORK
    // =========================================

    void displayNetwork()
    {
        cout << "\n========== AIRPORT NETWORK ==========\n";

        if (airports.empty())
        {
            cout << "Network is empty!" << endl;
            return;
        }

        for (int i = 0; i < airports.size(); i++)
        {
            cout << "\n"
                 << airports[i] << " : ";

            if (adj[i].empty())
            {
                cout << "No outgoing flights";
            }

            for (int j = 0; j < adj[i].size(); j++)
            {
                int dest = adj[i][j].destination;

                cout << "[Flight "
                     << adj[i][j].flightID
                     << " -> "
                     << airports[dest]
                     << "] ";
            }

            cout << endl;
        }
    }

    // =========================================
    // 5. BFS - REACHABLE AIRPORTS
    // =========================================

    void reachableAirports(string sourceName)
    {
        int source = getIndex(sourceName);

        if (source == -1)
        {
            cout << "Airport not found!" << endl;
            return;
        }

        vector<bool> visited(airports.size(), false);

        queue<int> q;

        visited[source] = true;

        q.push(source);

        cout << "\nAirports reachable from "
             << sourceName << ":\n";

        while (!q.empty())
        {
            int current = q.front();

            q.pop();

            for (int i = 0; i < adj[current].size(); i++)
            {
                int next = adj[current][i].destination;

                if (!visited[next])
                {
                    visited[next] = true;

                    q.push(next);

                    cout << airports[next] << endl;
                }
            }
        }
    }

    // =========================================
    // 6. BFS - FEWEST LEG ROUTE
    // =========================================

    template <typename BST>
    void fewestLegRoute(
        string sourceName,
        string destinationName,
        BST &bst)
    {
        int source = getIndex(sourceName);

        int destination = getIndex(destinationName);

        if (source == -1 || destination == -1)
        {
            cout << "Airport not found!" << endl;
            return;
        }

        int V = airports.size();

        vector<int> parent(V, -1);

        vector<int> d(V, -1);

        vector<int> parentFlight(V, -1);

        queue<int> q;

        d[source] = 0;

        q.push(source);

        while (!q.empty())
        {
            int current = q.front();

            q.pop();

            for (int i = 0; i < adj[current].size(); i++)
            {
                int next = adj[current][i].destination;

                if (d[next] == -1)
                {
                    d[next] = d[current] + 1;

                    parent[next] = current;

                    parentFlight[next] =
                        adj[current][i].flightID;

                    q.push(next);
                }
            }
        }

        if (d[destination] == -1)
        {
            cout << "No route available!" << endl;
            return;
        }

        // Reconstruct route iteratively
        vector<int> route;

        vector<int> flightIDs;

        int current = destination;

        while (current != source)
        {
            route.push_back(current);

            flightIDs.push_back(parentFlight[current]);

            current = parent[current];
        }

        route.push_back(source);

        reverse(route.begin(), route.end());

        reverse(flightIDs.begin(), flightIDs.end());

        // Calculate fare using BST
        int totalFare = 0;

        for (int i = 0; i < flightIDs.size(); i++)
        {
            flight f;

            if (bst.getFlight(flightIDs[i], f))
            {
                totalFare += f.ticket_price;
            }
        }

        cout << "\n========== FEWEST LEG ROUTE ==========\n";

        printRoute(route, flightIDs, totalFare, bst);
    }

    // =========================================
    // 7. DFS - ALL ROUTES
    // =========================================

    template <typename BST>
    void dfsAllRoutes(
        int current,
        int destination,
        vector<bool> &visited,
        vector<int> &route,
        vector<int> &flightIDs,
        int totalFare,
        BST &bst,
        int &routeCount,
        int &lowestFare,
        vector<int> &lowestRoute,
        vector<int> &lowestFlights)
    {
        // Destination reached
        if (current == destination)
        {
            routeCount++;

            cout << "\n========== ROUTE "
                 << routeCount
                 << " ==========\n";

            printRoute(route, flightIDs, totalFare, bst);

            if (totalFare < lowestFare)
            {
                lowestFare = totalFare;

                lowestRoute = route;

                lowestFlights = flightIDs;
            }

            return;
        }

        // Maximum four legs
        if (flightIDs.size() >= 4)
            return;

        for (int i = 0; i < adj[current].size(); i++)
        {
            int next = adj[current][i].destination;

            int id = adj[current][i].flightID;

            // Do not revisit an airport
            if (!visited[next])
            {
                flight f;

                if (!bst.getFlight(id, f))
                    continue;

                visited[next] = true;

                route.push_back(next);

                flightIDs.push_back(id);

                dfsAllRoutes(
                    next,
                    destination,
                    visited,
                    route,
                    flightIDs,
                    totalFare + f.ticket_price,
                    bst,
                    routeCount,
                    lowestFare,
                    lowestRoute,
                    lowestFlights);

                // Backtracking
                visited[next] = false;

                route.pop_back();

                flightIDs.pop_back();
            }
        }
    }

    // =========================================
    // 8. DISPLAY ALL ROUTES
    // =========================================

    template <typename BST>
    void allRoutes(
        string sourceName,
        string destinationName,
        BST &bst)
    {
        int source = getIndex(sourceName);

        int destination = getIndex(destinationName);

        if (source == -1 || destination == -1)
        {
            cout << "Airport not found!" << endl;
            return;
        }

        vector<bool> visited(airports.size(), false);

        vector<int> route;

        vector<int> flightIDs;

        vector<int> lowestRoute;

        vector<int> lowestFlights;

        int routeCount = 0;

        int lowestFare = INT_MAX;

        visited[source] = true;

        route.push_back(source);

        dfsAllRoutes(
            source,
            destination,
            visited,
            route,
            flightIDs,
            0,
            bst,
            routeCount,
            lowestFare,
            lowestRoute,
            lowestFlights);

        if (routeCount == 0)
        {
            cout << "No routes available!" << endl;
            return;
        }

        cout << "\n========== LOWEST FARE ROUTE ==========\n";

        printRoute(
            lowestRoute,
            lowestFlights,
            lowestFare,
            bst);

        cout << "\nTotal Routes Found: "
             << routeCount << endl;
    }
};

#endif