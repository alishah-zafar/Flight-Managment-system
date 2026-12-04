#include <iostream>
#include <string>
using namespace std;
struct Flight
{

    int flightID;
    string source_airport;
    string destination_airport;
    string airline;
    int departure_time;
    int arrival_time;
    int flight_duration;
    int ticket_price;
    string status;

    int delay_min;
    int priority;
};
class Maxheap
{
    Flight heap[100];
    int size = 0;

public:
    void insert(Flight f)
    {
        if (size >= 100)
        {
            cout << "Heap is full!" << endl;
            return;
        }

        heap[size] = f;
        size++;
    }
    void calPriority(Flight &f)
    {
        if (f.status == "scheduled")
        {
            f.delay_min = 0;
            f.priority = 100 + f.delay_min;
        }
        else if (f.status == "delayed")
        {
            f.priority = 200 + f.delay_min;
        }
        else if (f.status == "emergency")
        {
            f.priority = 300 + f.delay_min;
        }
        else
        {
            cout << "error no priority" << endl;
            f.priority = 0;
        }
    }
    int findIndexByID(int id)
    {
        for (int i = 0; i < size; i++)
        {
            if (heap[i].flightID == id)
                return i;
        }
        return -1;
    }
    bool HasHigherPriority(Flight &f1, Flight &f2)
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
    void heapify(int index)
    {
        int largest = index;
        int left = 2 * index + 1;
        int right = 2 * index + 2;

        if (left < size && HasHigherPriority(heap[left], heap[largest]))
            largest = left;

        if (right < size && HasHigherPriority(heap[right], heap[largest]))
            largest = right;

        if (largest != index)
        {
            swap(heap[index], heap[largest]);
            heapify(largest);
        }
    }
    // int cancelFlight(Flight &f)
    // {
    // }
    //     int cancelFlight(Flight& f){

    // {
    //     for (int i = 0; i < size; i++)
    //     {
    //         if (heap[i].flightID == f.flightID)
    //             return i;
    //     }
    //     return -1;
    // }
};
int main()
{
    Maxheap h;
    // Flight f;
    // f.status = "delayed";
    // f.delay_min = 30;
    // h.calPriority(f);
    // cout << "Priority: " << f.priority << endl;
    // f.flightID = 205;
    // h.insert(f);
    // cout << h.findIndexByID(f.flightID);
    // f.flightID = 206;
    // h.insert(f);
    // cout << h.findIndexByID(f.flightID);
    Flight a, b;
    a.flightID = 202;
    a.status = "scheduled";
    a.departure_time = 800;
    b.flightID = 201;
    b.status = "scheduled";
    b.departure_time = 930;

    h.calPriority(a); // sets a.priority = 100
    h.calPriority(b); // sets b.priority = 100

    if (h.HasHigherPriority(a, b))
        cout << "Flight " << a.flightID << " wins" << endl;
    else
        cout << "Flight " << b.flightID << " wins" << endl;
}