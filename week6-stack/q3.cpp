#include <iostream>
using namespace std;

struct Patient
{
    int id;
    string name;
    string severity;
    Patient *next;
};

class EmergencyRoom
{
    Patient *top;

public:
    EmergencyRoom()
    {
        top = nullptr;
    }

    bool isEmpty()
    {
        return top == nullptr;
    }

    void addPatient(int id, string name, string severity)
    {
        Patient *newPatient = new Patient;
        newPatient->id = id;
        newPatient->name = name;
        newPatient->severity = severity;
        newPatient->next = top;
        top = newPatient;
        cout << "Patient " << name << " added to emergency list.\n";
    }

    void treatPatient()
    {
        if (isEmpty())
        {
            cout << "No patients left to treat.\n";
            return;
        }
        Patient *temp = top;
        cout << "Treating patient ID " << temp->id << ", Name: " << temp->name << ", Severity: " << temp->severity << endl;
        top = top->next;
        delete temp;
    }

    void displayPatients()
    {
        if (isEmpty())
        {
            cout << "No patients currently waiting.\n";
            return;
        }
        cout << "\nCurrent Patients Waiting (Most Recent First):\n";
        Patient *current = top;
        while (current != nullptr)
        {
            cout << "ID: " << current->id
                 << ", Name: " << current->name
                 << ", Severity: " << current->severity << endl;
            current = current->next;
        }
    }
};

int main()
{
    EmergencyRoom er;
    int choice;

    do
    {
        cout << "23P-0643" << endl;
        cout << "\n--- Hospital Emergency Room Menu ---\n";
        cout << "1. Add new patient\n";
        cout << "2. Treat next patient\n";
        cout << "3. Display waiting patients\n";
        cout << "4. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        if (choice == 1)
        {
            int id;
            string name, severity;
            cout << "Enter patient ID: ";
            cin >> id;
            cin.ignore();
            cout << "Enter patient name: ";
            getline(cin, name);
            cout << "Enter severity level: ";
            getline(cin, severity);
            er.addPatient(id, name, severity);
        }
        else if (choice == 2)
        {
            er.treatPatient();
        }
        else if (choice == 3)
        {
            er.displayPatients();
        }
        else if (choice == 4)
        {
            cout << "Exiting system...\n";
        }
        else
        {
            cout << "Invalid choice. Try again.\n";
        }

    } while (choice != 4);

    return 0;
}
