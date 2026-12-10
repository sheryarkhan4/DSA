#include <iostream>
#include <string>
using namespace std;

struct Car
{
    string regNumber;
    string arrivalTime;
    Car *next;
    Car(string reg, string time)
    {
        regNumber = reg;
        arrivalTime = time;
        next = nullptr;
    }
};

class Stack
{
    Car *top;

public:
    Stack() { top = nullptr; }

    bool isEmpty()
    {
        return top == nullptr;
    }

    void push(string reg, string time)
    {
        Car *newCar = new Car(reg, time);
        newCar->next = top;
        top = newCar;
    }

    Car *pop()
    {
        if (isEmpty())
            return nullptr;
        Car *temp = top;
        top = top->next;
        return temp;
    }

    Car *peek()
    {
        return top;
    }

    void display()
    {
        if (isEmpty())
        {
            cout << "Parking is empty.\n";
            return;
        }
        cout << "Current parking order (Top = Most Recent):\n";
        Car *temp = top;
        while (temp)
        {
            cout << "Reg#: " << temp->regNumber << ", Time: " << temp->arrivalTime << endl;
            temp = temp->next;
        }
    }
};

int main()
{
    Stack parking;
    Stack temp;
    int choice;
    string reg, time;

    do
    {
        cout << "23P-0643" << endl;
        cout << "\n--- Single-Lane Parking System ---\n";
        cout << "1. Car Arrives\n";
        cout << "2. Car Leaves\n";
        cout << "3. Display Parking Order\n";
        cout << "4. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            cout << "Enter car registration number: ";
            cin >> reg;
            cout << "Enter arrival time: ";
            cin >> time;
            parking.push(reg, time);
            cout << "Car " << reg << " parked successfully.\n";
            parking.display();
            break;

        case 2:
        {
            if (parking.isEmpty())
            {
                cout << "Parking is empty. No car to leave.\n";
                break;
            }

            cout << "Enter registration number of car leaving: ";
            cin >> reg;

            bool found = false;
            while (!parking.isEmpty())
            {
                Car *topCar = parking.peek();
                if (topCar->regNumber == reg)
                {
                    Car *leaving = parking.pop();
                    cout << "Car " << leaving->regNumber << " left the parking.\n";
                    delete leaving;
                    found = true;
                    break;
                }
                else
                {
                    temp.push(topCar->regNumber, topCar->arrivalTime);
                    delete parking.pop();
                }
            }

            while (!temp.isEmpty())
            {
                Car *movedBack = temp.pop();
                parking.push(movedBack->regNumber, movedBack->arrivalTime);
                delete movedBack;
            }

            if (!found)
            {
                cout << "Car with registration number " << reg << " not found.\n";
            }

            parking.display();
            break;
        }

        case 3:
            parking.display();
            break;

        case 4:
            cout << "Exiting system.\n";
            break;

        default:
            cout << "Invalid choice. Try again.\n";
        }

    } while (choice != 4);

    return 0;
}
