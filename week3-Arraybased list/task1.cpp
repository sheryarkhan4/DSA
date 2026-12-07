#include <iostream>
using namespace std;

class HospitalList {
private:
    int patients[6];   // max capacity = 6 seats
    int length;        // current number of patients

public:
    HospitalList() {
        length = 0;   // initially empty
    }

    bool isFull() {
        return length == 6;
    }

    bool isEmpty() {
        return length == 0;
    }

    // Add new patient at the end
    void addPatient(int patientNumber) {
        if (isFull()) {
            cout << "Waiting area is full! Patient " << patientNumber << " cannot enter.\n";
            return;
        }
        patients[length] = patientNumber;
        length++;
        cout << "Patient " << patientNumber << " added to waiting area.\n";
    }

    // Remove patient from the front
    void callPatient() {
        if (isEmpty()) {
            cout << "No patients are waiting.\n";
            return;
        }
        cout << "Doctor called patient " << patients[0] << ".\n";
        // shift all patients one step forward
        for (int i = 0; i < length - 1; i++) {
            patients[i] = patients[i + 1];
        }
        length--;
    }

    // Check if a patient is in the waiting list
    void searchPatient(int patientNumber) {
        if (isEmpty()) {
            cout << "No patients are waiting.\n";
            return;
        }
        bool found = false;
        for (int i = 0; i < length; i++) {
            if (patients[i] == patientNumber) {
                found = true;
                break;
            }
        }
        if (found)
            cout << "Patient " << patientNumber << " is still waiting.\n";
        else
            cout << "Patient " << patientNumber << " is not in the waiting area.\n";
    }

    // Display all patients
    void display() {
        if (isEmpty()) {
            cout << "Waiting area is empty.\n";
            return;
        }
        cout << "Current patients in waiting area: ";
        for (int i = 0; i < length; i++) {
            cout << patients[i] << " ";
        }
        cout << endl;
    }
};

int main() {
    HospitalList hl;
    int choice, patientNumber;

    do {
        cout << "\n===== Hospital Waiting Area Menu =====\n";
        cout << "1. Add Patient\n";
        cout << "2. Call Patient\n";
        cout << "3. Search Patient\n";
        cout << "4. Display Patients\n";
        cout << "5. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            cout << "Enter patient number: ";
            cin >> patientNumber;
            hl.addPatient(patientNumber);
            break;
        case 2:
            hl.callPatient();
            break;
        case 3:
            cout << "Enter patient number to search: ";
            cin >> patientNumber;
            hl.searchPatient(patientNumber);
            break;
        case 4:
            hl.display();
            break;
        case 5:
            cout << "Exiting system...\n";
            break;
        default:
            cout << "Invalid choice! Try again.\n";
        }

    } while (choice != 5);

    return 0;
}
