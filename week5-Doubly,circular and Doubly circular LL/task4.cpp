#include <iostream>
#include <string>
using namespace std;

class Passenger{
public:
    string name;
    Passenger* next;

    Passenger(string n){
        name=n;
        next=nullptr;}
};

class Flight{
private:
    Passenger* head;

public:
    Flight() {
        head = nullptr;
    }

    void reserveTicket(string pname) {
        Passenger* newNode = new Passenger(pname);

        if (!head || pname < head->name) {
            newNode->next = head;
            head = newNode;
            cout << "Ticket reserved for " << pname << endl;
            return;
        }

        Passenger* temp = head;
        while (temp->next && temp->next->name < pname) {
            temp = temp->next;
        }

        if (temp->name == pname || (temp->next && temp->next->name == pname)) {
            cout << pname << " already has a reservation." << endl;
            delete newNode;
            return;
        }

        newNode->next = temp->next;
        temp->next = newNode;
        cout << "Ticket reserved for " << pname << endl;
    }

    void cancelTicket(string pname) {
        if (!head) {
            cout << "No reservations." << endl;
            return;
        }

        if (head->name == pname) {
            Passenger* del = head;
            head = head->next;
            delete del;
            cout << pname << "'s reservation cancelled." << endl;
            return;
        }

        Passenger* temp = head;
        while (temp->next && temp->next->name != pname) {
            temp = temp->next;
        }

        if (temp->next) {
            Passenger* del = temp->next;
            temp->next = del->next;
            delete del;
            cout << pname << "'s reservation cancelled." << endl;
        } else {
            cout << pname << " not found." << endl;
        }
    }

    void checkReservation(string pname) {
        Passenger* temp = head;
        while (temp) {
            if (temp->name == pname) {
                cout << pname << " has a reservation." << endl;
                return;
            }
            temp = temp->next;
        }
        cout << pname << " does not have a reservation." << endl;
    }

    void displayPassengers() {
        if (!head) {
            cout << "No passengers reserved." << endl;
            return;
        }
        cout << "Passenger list: ";
        Passenger* temp = head;
        while (temp) {
            cout << temp->name << " ";
            temp = temp->next;
        }
        cout << endl;
    }
};

int main(){
Flight flight;
int choice;
string name;

do{
    cout<< "\n--- Airline Ticket Reservation ---"<< endl;
    cout<< "1.Reserve a ticket" << endl;
    cout<<"2.Cancel a reservation" << endl;
    cout<<"3.Check reservation" << endl;
    cout<< "4.Display all passengers" << endl;
    cout<<"5.Exit" << endl;
    cout<<"Enter your choice: ";
    cin >> choice;

    switch(choice){
        case 1:
            cout<<"Enter passenger name: ";
            cin>>name;
            flight.reserveTicket(name);
            break;
    case 2:
            cout << "Enter passenger name: ";
            cin >> name;
            flight.cancelTicket(name);
            break;
        case 3:
            cout << "Enter passenger name: ";
            cin >> name;
            flight.checkReservation(name);
            break;
        case 4:
            flight.displayPassengers();
            break;
        case 5:
            cout << "Exiting program." << endl;
            break;
        default:
            cout << "Invalid choice." << endl;
        }
    } while (choice != 5);

    return 0;
}
