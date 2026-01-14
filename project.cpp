#include <iostream>
using namespace std;
class Node {
public:
    int id;
    bool emergency;
    Node* next;

    Node(int i, bool e) {
        id = i;
        emergency = e;
        next = NULL;
    }
};
class Queue {
private:
    Node* front;
    Node* rear;

public:
    Queue() {
        front = rear = NULL;
    }
    void enqueue(int id, bool emergency) {
        Node* temp = new Node(id, emergency);

        if (rear == NULL) {
            front = rear = temp;
        } else {
            rear->next = temp;
            rear = temp;
        }
    }
    void dequeue() {
        if (front == NULL)
            return;

        Node* temp = front;
        front = front->next;

        if (front == NULL)
            rear = NULL;

        delete temp;
    }
    int size() {
        int count = 0;
        Node* temp = front;
        while (temp != NULL) {
            count++;
            temp = temp->next;
        }
        return count;
    }
    void passVehicles(int count) {
        while (count-- && front != NULL) {
            dequeue();
        }
    }
    bool hasEmergency() {
        Node* temp = front;
        while (temp != NULL) {
            if (temp->emergency)
                return true;
            temp = temp->next;
        }
        return false;
    }
};

class TrafficController {
private:
    Queue north, south, east, west;

public:
    void addVehicle(string road, int id, bool emergency) {
        if (road == "North") north.enqueue(id, emergency);
        else if (road == "South") south.enqueue(id, emergency);
        else if (road == "East")  east.enqueue(id, emergency);
        else if (road == "West")  west.enqueue(id, emergency);
    }
    string chooseGreenRoad() {

        if (north.hasEmergency()) return "North";
        if (south.hasEmergency()) return "South";
        if (east.hasEmergency())  return "East";
        if (west.hasEmergency())  return "West";

        // Normal greedy logic
        int n = north.size();
        int s = south.size();
        int e = east.size();
        int w = west.size();

        if (n >= s && n >= e && n >= w) return "North";
        if (s >= n && s >= e && s >= w) return "South";
        if (e >= n && e >= s && e >= w) return "East";
        return "West";
    }
    void processSignal() {
        string green = chooseGreenRoad();
        cout << "\nGreen Signal: " << green << endl;
        if (green == "North") north.passVehicles(2);
        else if (green == "South") south.passVehicles(2);
        else if (green == "East")  east.passVehicles(2);
        else west.passVehicles(2);

        displayStatus();
    }
    void displayStatus() {
        cout << "\nRemaining Vehicles:\n";
        cout << "North: " << north.size() << endl;
        cout << "South: " << south.size() << endl;
        cout << "East : " << east.size() << endl;
        cout << "West : " << west.size() << endl;
    }
};
int main() {
    TrafficController tc;

    tc.addVehicle("North", 1, false);
   // tc.addVehicle("North", 2, true);   
   tc.addVehicle("North", 2, false);
    tc.addVehicle("South", 3, false);
    tc.addVehicle("South", 4, false);
    tc.addVehicle("South", 5, false);
    tc.addVehicle("East",  6, false);

    tc.displayStatus();
    tc.processSignal();

    return 0;
}
