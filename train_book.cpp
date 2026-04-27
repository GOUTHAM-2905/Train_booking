#include <iostream>
#include <fstream>
#include <vector>
#include <unordered_map>
#include <queue>
#include <set>
#include <string>
using namespace std;

class Ticket {
public:
    int id;
    string name;
    int trainNo;
    int seatNo; // -1 = waiting

    void display() {
        cout << "ID: " << id
             << " Name: " << name
             << " Train: " << trainNo
             << " Seat: " << (seatNo == -1 ? "Waiting" : to_string(seatNo))
             << endl;
    }
};

class Train {
public:
    int trainNo;
    set<int> availableSeats;
    queue<Ticket> waitingList;

    Train() {}

    Train(int no, int seats) {
        trainNo = no;
        for (int i = 1; i <= seats; i++)
            availableSeats.insert(i);
    }
};

unordered_map<int, Train> trains;
vector<Ticket> tickets;
int ticketCounter = 1000;

void saveData() {
    ofstream trainFile("trains.txt");
    for (auto &p : trains) {
        trainFile << p.first << " ";
        for (int s : p.second.availableSeats)
            trainFile << s << ",";
        trainFile << endl;
    }

    ofstream ticketFile("tickets.txt");
    for (auto &t : tickets) {
        ticketFile << t.id << " " << t.name << " "
                   << t.trainNo << " " << t.seatNo << endl;
    }
}

void loadData() {
    ifstream ticketFile("tickets.txt");
    Ticket t;
    while (ticketFile >> t.id >> t.name >> t.trainNo >> t.seatNo) {
        tickets.push_back(t);
        ticketCounter = max(ticketCounter, t.id);
    }
}

void addTrain() {
    int no, seats;
    cout << "Train No: ";
    cin >> no;
    cout << "Total Seats: ";
    cin >> seats;

    trains[no] = Train(no, seats);
    saveData();
}

void viewTrains() {
    for (auto &p : trains) {
        cout << "\nTrain: " << p.first
             << " Available Seats: " << p.second.availableSeats.size();
    }
    cout << endl;
}


void bookTicket() {
    int trainNo;
    string name;

    cout << "Train No: ";
    cin >> trainNo;

    if (trains.find(trainNo) == trains.end()) {
        cout << "Train not found!\n";
        return;
    }

    cout << "Name: ";
    cin >> name;

    Train &t = trains[trainNo];

    Ticket tk;
    tk.id = ++ticketCounter;
    tk.name = name;
    tk.trainNo = trainNo;

    if (!t.availableSeats.empty()) {
        int seat = *t.availableSeats.begin();
        t.availableSeats.erase(t.availableSeats.begin());
        tk.seatNo = seat;

        cout << "Confirmed! Seat: " << seat << endl;
    } else {
        tk.seatNo = -1;
        t.waitingList.push(tk);
        cout << "Added to Waiting List\n";
    }

    tickets.push_back(tk);
    saveData();
}

void cancelTicket() {
    int id;
    cout << "Enter Ticket ID: ";
    cin >> id;

    for (int i = 0; i < tickets.size(); i++) {
        if (tickets[i].id == id) {
            Train &t = trains[tickets[i].trainNo];

            if (tickets[i].seatNo != -1) {
                int freedSeat = tickets[i].seatNo;

                if (!t.waitingList.empty()) {
                    Ticket next = t.waitingList.front();
                    t.waitingList.pop();

                    cout << "Seat " << freedSeat
                         << " given to " << next.name << endl;
                } else {
                    t.availableSeats.insert(freedSeat);
                }
            }

            tickets.erase(tickets.begin() + i);
            saveData();
            cout << "Cancelled\n";
            return;
        }
    }

    cout << "Ticket not found\n";
}

void viewTickets() {
    for (auto &t : tickets)
        t.display();
}


int main() {
    loadData();

    int choice;
    do {
        cout << "\n===== TRAIN SYSTEM =====\n";
        cout << "1. Add Train\n2. View Trains\n3. Book Ticket\n";
        cout << "4. View Tickets\n5. Cancel Ticket\n6. Exit\n";
        cin >> choice;

        switch (choice) {
            case 1: addTrain(); break;
            case 2: viewTrains(); break;
            case 3: bookTicket(); break;
            case 4: viewTickets(); break;
            case 5: cancelTicket(); break;
        }

    } while (choice != 6);

    return 0;
}