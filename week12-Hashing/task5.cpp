#include <iostream>
using namespace std;

class StudentHashTable
{
    struct Record
    {
        int roll;
        string name;
        bool used;
    };

    Record table[15];

public:
    StudentHashTable()
    {
        for (int i = 0; i < 15; i++)
        {
            table[i].used = false;
            table[i].roll = -1;
        }
    }

    void InsertRecord(int roll, string name)
    {
        int index = roll % 15;
        for (int attempt = 0; attempt < 15; attempt++)
        {
            int newIndex = (index + attempt * attempt) % 15;
            if (!table[newIndex].used)
            {
                table[newIndex].roll = roll;
                table[newIndex].name = name;
                table[newIndex].used = true;
                cout << "Inserted at index " << newIndex << "\n";
                return;
            }
        }
        cout << "Table full\n";
    }

    void SearchRecord(int roll)
    {
        int index = roll % 15;
        for (int attempt = 0; attempt < 15; attempt++)
        {
            int newIndex = (index + attempt * attempt) % 15; // quadratic
            if (!table[newIndex].used)
                break;
            if (table[newIndex].roll == roll)
            {
                cout << "Name: " << table[newIndex].name << "\n";
                return;
            }
        }
        cout << "Record not found\n";
    }
};

int main()
{
    StudentHashTable ht;
    cout << "\nsheryar khan 23P-0643\n";

    int n;
    cout << "Enter number of students to insert: ";
    cin >> n;

    for (int i = 0; i < n; i++)
    {
        int roll;
        string name;
        cout << "Enter roll number: ";
        cin >> roll;
        cout << "Enter name: ";
        cin >> name;
        ht.InsertRecord(roll, name);
    }

    int searchCount;
    cout << "\nEnter number of students to search: ";
    cin >> searchCount;

    for (int i = 0; i < searchCount; i++)
    {
        int roll;
        cout << "Enter roll number to search: ";
        cin >> roll;
        ht.SearchRecord(roll);
    }

    return 0;
}
