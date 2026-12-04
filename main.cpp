#include <iostream>
#include "BST.h"
#include "Graph.cpp"

using namespace std;

int main()
{
    FlightManagment fm;
    Heap h;
    Graph g;

    // STARTUP
    fm.loadFlights();
    h.loadFromFile();

    // Build graph from flights present in heap
    g.buildGraph(h, fm);

    cout << "\nWELCOME TO AIRPORT FLIGHT MANAGEMENT SYSTEM!\n";

    int choice, id;
    string source, destination;

    do
    {
        cout << "\n========== AIRPORT MANAGEMENT SYSTEM ==========\n";

        cout << "1. Add Flight\n";
        cout << "2. Search Flight\n";
        cout << "3. Delete Flight\n";
        cout << "4. Display Flights\n";
        cout << "5. Calculate ETA\n";
        cout << "6. Save Flights\n";
        cout << "7. Search Flights by Route\n";

        cout << "\n========== HEAP OPERATIONS ==========\n";

        cout << "8. Register Departure Flight\n";
        cout << "9. View Next Departure\n";
        cout << "10. Clear Departure Flight\n";
        cout << "11. Declare Emergency\n";
        cout << "12. Report Delay\n";
        cout << "13. Display Departure Board\n";

        cout << "\n========== GRAPH OPERATIONS ==========\n";

        cout << "14. Display Airport Network\n";
        cout << "15. Find Reachable Airports\n";
        cout << "16. Find Fewest-Leg Route\n";
        cout << "17. Find All Routes\n";

        cout << "0. Exit\n";

        cout << "\nEnter choice: ";
        cin >> choice;

        switch (choice)
        {
            // BST OPERATIONS

        case 1:
            fm.addFlight();
            break;

        case 2:
            cout << "Enter Flight ID: ";
            cin >> id;
            fm.search(id);
            break;

        case 3:
            cout << "Enter Flight ID to delete: ";
            cin >> id;

            if (fm.flightExists(id))
            {
                fm.deleteFlight(id, h);
                g.removeFlightEdge(id);
            }
            else
            {
                cout << "Flight not found in database!\n";
            }
            break;

        case 4:
            fm.display();
            break;

        case 5:
            fm.displayETA();
            break;

        case 6:
            fm.saveFlights();
            break;

        case 7:
            fm.searchFlightsByRoute();
            break;

            // HEAP OPERATIONS

        case 8:
        {
            flight f;

            cout << "Enter Flight ID: ";
            cin >> id;

            // Flight must exist in BST
            if (!fm.getFlight(id, f))
            {
                cout << "Flight does not exist in BST!\n";
                break;
            }

            cout << "Enter Status (Scheduled/Delayed): ";
            cin >> f.status;

            cout << "Enter Delay Minutes: ";
            cin >> f.delay_min;

            // Existing Heap insertion
            h.Insert(f);

            // Check whether insertion actually succeeded
            bool registered = false;

            for (int i = 0; i < h.size; i++)
            {
                if (h.heap[i].flightID == id)
                {
                    registered = true;
                    break;
                }
            }

            if (registered)
            {
                g.addFlightEdge(f);
                cout << "Flight registered in airport network!\n";
            }

            break;
        }

        case 9:
            h.viewNextFlight();
            break;

        case 10:
            cout << "Enter Flight ID to clear: ";
            cin >> id;

            {
                bool exists = false;

                for (int i = 0; i < h.size; i++)
                {
                    if (h.heap[i].flightID == id)
                    {
                        exists = true;
                        break;
                    }
                }

                if (exists)
                {
                    h.clearFlight(id);
                    g.removeFlightEdge(id);
                }
                else
                {
                    cout << "Flight not found in departure queue!\n";
                }
            }

            break;

        case 11:
            cout << "Enter Flight ID: ";
            cin >> id;
            h.DeclareEmergency(id);
            break;

        case 12:
        {
            int delay;

            cout << "Enter Flight ID: ";
            cin >> id;

            cout << "Enter Delay Minutes: ";
            cin >> delay;

            h.ReportDelay(id, delay);
            break;
        }

        case 13:
            h.display();
            break;

            // GRAPH OPERATIONS

        case 14:
            g.displayNetwork();
            break;

        case 15:
            cout << "Enter Source Airport: ";
            cin >> source;

            g.reachableAirports(source);
            break;

        case 16:
            cout << "Enter Source Airport: ";
            cin >> source;

            cout << "Enter Destination Airport: ";
            cin >> destination;

            g.fewestLegRoute(source, destination, fm);
            break;

        case 17:
            cout << "Enter Source Airport: ";
            cin >> source;

            cout << "Enter Destination Airport: ";
            cin >> destination;

            g.allRoutes(source, destination, fm);
            break;

            // EXIT

        case 0:
            fm.saveFlights();
            h.saveToFile();

            cout << "Exiting System!\n";
            break;

        default:
            cout << "Invalid Choice!\n";
        }

    } while (choice != 0);

    return 0;
}