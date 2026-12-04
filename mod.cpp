#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <string>
using namespace std;

struct record
{
    record *left;
    record *right;
    record *p;

    int flightID;
    string source_airport;
    string destination_airport;
    string airline;
    int departure_time;
    int arrival_time;
    int flight_duration;
    int ticket_price;
    // int arrival_time;
    string status;

    record()
    {
        left = nullptr;
        right = nullptr;
        p = nullptr;

        flightID = 0;
        source_airport = "";
        destination_airport = "";
        airline = "";
        departure_time = 0;
        arrival_time = 0;
        arrival_time = departure_time + flight_duration;
        ticket_price = 0;
        status = "scheduled";
    }
};

class FlightManagment
{
    int noOfflights = 0;
    record *root = nullptr;

public:
    void addFlight()
    {
        record *temp = new record();

        cout << "Enter Flight ID:";
        cin >> temp->flightID;

        cout << "Enter Source Airport: ";
        cin >> temp->source_airport;

        cout << "Enter Destination Airport: ";
        cin >> temp->destination_airport;

        cout << "Enter Airline Name: ";
        cin >> temp->airline;

        cout << "Enter Departure Time (HHMM): ";
        cin >> temp->departure_time;

        // cout << "Enter Arrival Time (HHMM): ";
        // cin >> temp->arrival_time;

        cout << "Enter Flight Duration in Minutes: ";
        cin >> temp->flight_duration;

        cout << "Enter Ticket Price: ";
        cin >> temp->ticket_price;

        // cout << "Enter Status: ";
        // cin >> temp->status;

        record *x = root;
        record *y = nullptr;

        while (x != nullptr)
        {
            y = x;

            if (temp->flightID == x->flightID)
            {
                cout << "Duplicate Flight ID. Cannot insert." << endl;
                delete temp;
                return;
            }
            else if (temp->flightID < x->flightID)
            {
                x = x->left;
            }
            else
            {
                x = x->right;
            }
        }

        temp->p = y;

        if (y == nullptr)
        {
            root = temp;
        }
        else if (temp->flightID < y->flightID)
        {
            y->left = temp;
        }
        else
        {
            y->right = temp;
        }

        noOfflights++;

        cout << "Flight added successfully!" << endl;
    }

    void search(int key)
    {
        record *current = root;

        while (current != nullptr)
        {
            if (key == current->flightID)
            {
                cout << "Flight found " << endl;
                cout << "Flight ID: " << current->flightID << endl;
                cout << "Airline: " << current->airline << endl;
                cout << "Source: " << current->source_airport << endl;
                cout << "Destination: " << current->destination_airport << endl;
                cout << "Departure: " << current->departure_time << endl;
                cout << "Arrival: " << current->arrival_time << endl;
                cout << "Duration: " << current->flight_duration << endl;
                cout << "Ticket Price: " << current->ticket_price << endl;
                cout << "Status: " << current->status << endl;

                return;
            }
            else if (key < current->flightID)
            {
                current = current->left;
            }
            else
            {
                current = current->right;
            }
        }

        cout << "Flight not found" << endl;
    }

    void transplant(record *u, record *v)
    {
        if (u->p == nullptr)
        {
            root = v;
        }
        else if (u == u->p->left)
        {
            u->p->left = v;
        }
        else
        {
            u->p->right = v;
        }

        if (v != nullptr)
        {
            v->p = u->p;
        }
    }

    void deleteFlight(int key)
    {
        record *z = root;

        while (z != nullptr && z->flightID != key)
        {
            if (key < z->flightID)
                z = z->left;
            else
                z = z->right;
        }

        if (z == nullptr)
        {
            cout << "Flight not found!" << endl;
            return;
        }

        if (z->left == nullptr)
        {
            transplant(z, z->right);
        }
        else if (z->right == nullptr)
        {
            transplant(z, z->left);
        }
        else
        {
            record *y = z->right;

            while (y->left != nullptr)
            {
                y = y->left;
            }

            if (y->p != z)
            {
                transplant(y, y->right);

                y->right = z->right;
                y->right->p = y;
            }

            transplant(z, y);

            y->left = z->left;
            y->left->p = y;
        }

        delete z;
        noOfflights--;

        cout << "Flight deleted successfully!" << endl;
    }

    void inorder(record *node)
    {
        if (node == nullptr)
            return;

        inorder(node->left);

        cout << "Flight ID: " << node->flightID << endl;

        inorder(node->right);
    }

    void display()
    {
        if (root == nullptr)
        {
            cout << "No flights available." << endl;
            return;
        }

        cout << "Available Flight IDs:" << endl;
        inorder(root);
    }
    // int toMin(int time)
    // {
    //     return (time / 100) * 60 + (time % 100);
    // }

    int toMin(int time)
    {
        return (time / 100) * 60 + (time % 100);
    }

    int toHHMM(int minutes)
    {
        minutes %= (24 * 60);
        return (minutes / 60) * 100 + (minutes % 60);
    }

    int calculateETA(int departure_time, int flight_duration, int time_delayed)

    {
        return toHHMM(toMin(departure_time) + flight_duration + time_delayed);
    }
    // void displayETA()
    // {
    //     if (root == nullptr)
    //     {
    //         cout << "No flights available!" << endl;
    //         return;
    //     }

    //     calculateETA(,root);
    // }
    void updateFlightStatus(int time_delayed, int flightID, const string &newStatus)
    {
        record *current = root;
        // FlightManagment fm;

        while (current != nullptr)
        {
            if (flightID == current->flightID)
            {
                current->status = newStatus;
                cout << "Flight status updated successfully!" << endl;
                if (current->status == "delayed")
                {
                    string choice;
                    cout << "Do you want to update the arrival time (y/n):";
                    cin >> choice;
                    if (choice == "y")
                    {
                        current->arrival_time = calculateETA(current->departure_time, current->flight_duration, time_delayed);
                        cout << "the new arrival time is " << setfill('0') << setw(4) << current->arrival_time << setfill(' ') << endl;
                    }
                    else
                    {
                        cout << "thankyou for update" << endl;
                    }
                }
                else if (current->status == "ontime")
                {
                    current->arrival_time = calculateETA(current->departure_time, current->flight_duration, 0);
                    cout << "Flight is on time. Arrival time is " << setfill('0') << setw(4) << current->arrival_time << setfill(' ') << endl;
                }
                else
                {
                    deleteFlight(current->flightID);
                }
                return;
            }
            else if (flightID < current->flightID)
            {
                current = current->left;
            }
            else
            {
                current = current->right;
            }
        }

        cout << "Flight not found!" << endl;
    }
    void saveHelper(record *node, ofstream &file)
    {
        if (node == nullptr)
            return;

        saveHelper(node->left, file);

        file << node->flightID << ","
             << node->source_airport << ","
             << node->destination_airport << ","
             << node->airline << ","
             << node->departure_time << ","
             << node->arrival_time << ","
             << node->flight_duration << ","
             << node->ticket_price << ","
             << node->status << endl;

        saveHelper(node->right, file);
    }

    void saveFlights()
    {
        ofstream file("flights.txt");

        if (!file)
        {
            cout << "Unable to open file!" << endl;
            return;
        }

        saveHelper(root, file);

        file.close();

        cout << "Flights saved successfully!" << endl;
    }

    void insertLoadedRecord(record *temp)
    {
        record *x = root;
        record *y = nullptr;

        while (x != nullptr)
        {
            y = x;

            if (temp->flightID < x->flightID)
                x = x->left;
            else if (temp->flightID > x->flightID)
                x = x->right;
            else
            {
                delete temp;
                return;
            }
        }

        temp->p = y;

        if (y == nullptr)
        {
            root = temp;
        }
        else if (temp->flightID < y->flightID)
        {
            y->left = temp;
        }
        else
        {
            y->right = temp;
        }

        noOfflights++;
    }

    void loadFlights() // files will loaddd when started
    {
        ifstream file("flights.txt");

        if (!file)
        {
            cout << "No saved file found. Starting with an empty system." << endl;
            return;
        }

        string line;

        while (getline(file, line))
        {
            if (line.empty())
                continue;

            stringstream ss(line);

            string id, source, destination, airline;
            string departure, arrival, duration, price, status;

            if (!getline(ss, id, ',') ||
                !getline(ss, source, ',') ||
                !getline(ss, destination, ',') ||
                !getline(ss, airline, ',') ||
                !getline(ss, departure, ',') ||
                !getline(ss, arrival, ',') ||
                !getline(ss, duration, ',') ||
                !getline(ss, price, ',') ||
                !getline(ss, status))
            {
                continue;
            }

            record *temp = new record();

            try
            {
                temp->flightID = stoi(id);
                temp->source_airport = source;
                temp->destination_airport = destination;
                temp->airline = airline;
                temp->departure_time = stoi(departure);
                temp->arrival_time = stoi(arrival);
                temp->flight_duration = stoi(duration);
                temp->ticket_price = stoi(price); // stoi is string->integer
                temp->status = status;
            }
            catch (...)
            {
                delete temp;
                continue;
            }

            insertLoadedRecord(temp);
        }

        file.close();

        cout << noOfflights << " flights loaded successfully!" << endl;
    }
    void searchByRoute(record *node, string source, string destination, bool &found)
    {
        if (node == nullptr)
            return;

        searchByRoute(node->left, source, destination, found);

        if (node->source_airport == source &&
            node->destination_airport == destination)
        {
            cout << "Flight ID:" << node->flightID;
            cout << "Airline: " << node->airline;
            cout << "Ticket Price: " << node->ticket_price;

            found = true;
        }

        searchByRoute(node->right, source, destination, found);
    }
    void searchFlightsByRoute()
    {
        string source, destination;
        bool found = false;

        cout << "Enter Source Airport:";
        cin >> source;

        cout << "Enter Destination Airport: ";
        cin >> destination;

        searchByRoute(root, source, destination, found);

        if (!found)
            cout << "No flights found on this route" << endl;
    }
};

int main()
{
    FlightManagment fm;

    fm.loadFlights();

    cout << "Welcome to Flight Management System!" << endl;

    int choice;
    int id;

    do
    {
        cout << "========== MENU ==========" << endl;
        cout << "1. Add Flight" << endl;
        cout << "2. Search Flight" << endl;
        cout << "3. Delete Flight" << endl;
        cout << "4. Display Flights" << endl;
        // cout << "5. Calculate ETA" << endl;
        cout << "5. Save Flights" << endl;
        cout << "6. Search Flights by Route" << endl;
        cout << "7.update flight status" << endl;
        cout << "0. Exit" << endl;

        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            fm.addFlight();
            break;

        case 2:
            cout << "Enter Flight ID to search: ";
            cin >> id;
            fm.search(id);
            break;

        case 3:
            cout << "Enter Flight ID to delete: ";
            cin >> id;
            fm.deleteFlight(id);
            break;

        case 4:
            fm.display();
            break;

            // case 5:
            //     fm.displayETA(disp);
            //     break;

        case 5:
            fm.saveFlights();
            break;
        case 6:
            fm.searchFlightsByRoute();
            break;
        case 7:
        {
            int flightID;
            string newStatus;
            int time_delayed;

            cout << "Enter Flight ID to update status: ";
            cin >> flightID;

            cout << "Enter new status: ";
            cin >> newStatus;

            cout << "Enter the time delayed in minutes" << endl;
            cin >> time_delayed;

            fm.updateFlightStatus(time_delayed, flightID, newStatus);
            break;
        }
        case 0:
            fm.saveFlights();
            cout << "Exiting Flight Management System!" << endl;
            break;

        default:
            cout << "Invalid choice!" << endl;
        }

    } while (choice != 0);

    return 0;
}