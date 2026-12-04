#ifndef HEAP_H
#define HEAP_H

#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
using namespace std;

struct flight
{
    int flightID;
    string flightName;
    string source;
    string destination;
    string airline;
    int departure_time;
    int arrival_time;
    int flight_duration;
    int ticket_price;
    string status;
    int delay_min;
    int priority;
};

int calcPriority(flight &f)
{
    if (f.status == "Scheduled")
    {
        f.delay_min = 0;
        f.priority = 100 + f.delay_min;
    }
    else if (f.status == "Delayed")
    {
        f.priority = 200 + f.delay_min;
    }
    else if (f.status == "Emergency")
    {
        f.priority = 300 + f.delay_min;
    }
    else
    {
        cout << "Error: No priority" << endl;
        f.priority = 0;
    }
    return f.priority;
}

bool higher(flight &f1, flight &f2)
{
    if (f1.priority != f2.priority)
    {
        return f1.priority > f2.priority;
    }
    if (f1.departure_time != f2.departure_time)
    {
        return f1.departure_time < f2.departure_time;
    }
    return f1.flightID < f2.flightID;
}

void swapFlights(flight &a, flight &b)
{
    flight temp = a;
    a = b;
    b = temp;
}

class Heap
{
public:
    flight heap[100];
    int size = 0;

    void Heapify(int i)
    {
        while (i > 0)
        {
            int parent = (i - 1) / 2;
            if (higher(heap[i], heap[parent]))
            {
                swap(heap[i], heap[parent]);
                i = parent;
            }
            else
            {
                break;
            }
        }

        while (true)
        {
            int largest = i;
            int left = 2 * i + 1;
            int right = 2 * i + 2;

            if (left < size && higher(heap[left], heap[largest]))
            {
                largest = left;
            }

            if (right < size && higher(heap[right], heap[largest]))
            {
                largest = right;
            }

            if (largest == i)
            {
                break;
            }

            swap(heap[i], heap[largest]);
            i = largest;
        }
    }

    void saveToFile()
    {
        ofstream file("priority_flights.txt");

        if (!file)
        {
            cout << "Error opening file!" << endl;
            return;
        }

        for (int i = 0; i < size; i++)
        {
            file << heap[i].flightID << "|"
                 << heap[i].flightName << "|"
                 << heap[i].source << "|"
                 << heap[i].destination << "|"
                 << heap[i].airline << "|"
                 << heap[i].departure_time << "|"
                 << heap[i].arrival_time << "|"
                 << heap[i].flight_duration << "|"
                 << heap[i].ticket_price << "|"
                 << heap[i].status << "|"
                 << heap[i].delay_min << endl;
        }

        file.close();
        cout << "Departure queue saved successfully!" << endl;
    }

    void loadFromFile()
    {
        ifstream file("priority_flights.txt");

        if (!file)
        {
            cout << "No saved file found" << endl;
            return;
        }

        size = 0;
        string line;

        while (getline(file, line))
        {
            if (size >= 100)
            {
                cout << "Heap is full" << endl;
                break;
            }

            stringstream ss(line);

            string id, name, src, dest, airline;
            string depart, arrive, duration, price;
            string status, delay;

            getline(ss, id, '|');
            getline(ss, name, '|');
            getline(ss, src, '|');
            getline(ss, dest, '|');
            getline(ss, airline, '|');
            getline(ss, depart, '|');
            getline(ss, arrive, '|');
            getline(ss, duration, '|');
            getline(ss, price, '|');
            getline(ss, status, '|');
            getline(ss, delay, '|');

            flight f;

            f.flightID = stoi(id);
            f.flightName = name;
            f.source = src;
            f.destination = dest;
            f.airline = airline;
            f.departure_time = stoi(depart);
            f.arrival_time = stoi(arrive);
            f.flight_duration = stoi(duration);
            f.ticket_price = stoi(price);
            f.status = status;
            f.delay_min = stoi(delay);

            calcPriority(f);

            heap[size] = f;
            size++;

            Heapify(size - 1);
        }

        file.close();
        cout << "Flights loaded successfully!" << endl;
    }

    void Insert(flight f)
    {
        if (f.status == "Emergency")
        {
            cout << "Emergency can't be registered, use DeclareEmergency" << endl;
            return;
        }

        if (f.delay_min < 0 || f.delay_min > 99)
        {
            cout << "Delay must be 0-99" << endl;
            return;
        }

        for (int i = 0; i < size; i++)
        {
            if (heap[i].flightID == f.flightID)
            {
                cout << "Flight already in queue!" << endl;
                return;
            }
        }

        if (size >= 100)
        {
            cout << "Heap is full!" << endl;
            return;
        }

        calcPriority(f);
        heap[size] = f;
        size++;
        Heapify(size - 1);
        saveToFile();
    }

    void viewNextFlight()
    {
        if (size == 0)
        {
            cout << "There are no flights" << endl;
            return;
        }

        flight nextFlight = heap[0];

        cout << "Next flight to depart: "
             << nextFlight.flightName
             << " (ID: " << nextFlight.flightID << ")" << endl;
    }

    void clearFlight(int id)
    {
        int index = -1;

        for (int i = 0; i < size; i++)
        {
            if (heap[i].flightID == id)
            {
                index = i;
                break;
            }
        }

        if (index == -1)
        {
            cout << "Flight not in departure queue" << endl;
            return;
        }

        heap[index] = heap[size - 1];
        size--;

        if (index < size)
        {
            Heapify(index);
        }

        saveToFile();
    }

    void DeclareEmergency(int id)
    {
        int index = -1;

        for (int i = 0; i < size; i++)
        {
            if (heap[i].flightID == id)
            {
                index = i;
                break;
            }
        }

        if (index == -1)
        {
            cout << "Flight not found" << endl;
            return;
        }

        heap[index].status = "Emergency";
        heap[index].priority = calcPriority(heap[index]);
        Heapify(index);
        saveToFile();
    }

    void ReportDelay(int id, int delay)
    {
        int index = -1;

        for (int i = 0; i < size; i++)
        {
            if (heap[i].flightID == id)
            {
                index = i;
                break;
            }
        }

        if (index == -1)
        {
            cout << "Flight not found!" << endl;
            return;
        }

        if (delay < 0 || delay > 99)
        {
            cout << "Delay must be 0-99" << endl;
            return;
        }

        heap[index].delay_min = delay;

        if (heap[index].status != "Emergency")
        {
            heap[index].status = "Delayed";
        }

        heap[index].priority = calcPriority(heap[index]);
        Heapify(index);
        saveToFile();
    }

    flight pop(bool updateFile = true)
    {
        if (size == 0)
        {
            cout << "Heap is empty!" << endl;
            return flight();
        }

        flight topFlight = heap[0];
        heap[0] = heap[size - 1];
        size--;

        if (size > 0)
        {
            Heapify(0);
        }

        if (updateFile)
        {
            saveToFile();
        }

        return topFlight;
    }

    void display()
    {
        Heap temp = *this;

        while (temp.size > 0)
        {
            flight f = temp.pop(false);

            cout << "Flight ID: " << f.flightID
                 << ", Name: " << f.flightName
                 << ", Status: " << f.status
                 << ", Priority: " << f.priority << endl;
        }
    }
};

#endif