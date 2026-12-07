#include <iostream>
using namespace std;

class StudentList {
private:
    int *arr;        // pointer to dynamic array
    int capacity;    // max capacity
    int length;      //number of students

public:
StudentList(int size = 50) {
        capacity = size;
        length = 0;
        arr = new int[capacity];
    }
~StudentList() {
     delete[] arr;
    }

void createList() {
    length = 0;
}

StudentList(const StudentList &other) {
    capacity = other.capacity;
    length = other.length;
    arr = new int[capacity];
    for (int i = 0; i < length; i++) {
        *(arr + i) = *(other.arr + i);
    }
    }

    void copy(StudentList &other) {
        other.capacity = capacity;
        other.length = length;
        delete[] other.arr;
        other.arr = new int[capacity];
        for (int i = 0; i < length; i++) {
            *(other.arr + i) = *(arr + i);
        }
    }

    void clear() {
        length = 0;
    }

void insert(int x) {
    if (isFull()) {
        cout << "List is full!\n";
    return;
        }
*(arr + length) = x;
        length++;
    }

void insert(int x, int pos) {
    if (isFull()) {
        cout << "List is full!\n";
return;}
    if (pos < 0 || pos > length) {
        cout << "Invalid position!\n";
        return;
    }
    for (int i = length; i > pos; i--) {
        *(arr + i) = *(arr + i - 1);
}
    *(arr + pos) = x;
    length++;
    }


void remove(int pos) {
if (isEmpty()) {
        cout << "List is empty!\n";
            return;
        }
if (pos < 0 || pos >= length) {
        cout << "Invalid position!\n";
        return;
}
    for (int i = pos; i < length - 1; i++) {
            *(arr + i) = *(arr + i + 1);}
        length--;
    }

    int get(int pos) {
        if (pos < 0 || pos >= length) {
            cout << "Invalid position!\n";
            return -1;
        }
        return *(arr + pos);
    }

    void update(int x, int pos) {
        if (pos < 0 || pos >= length) {
            cout << "Invalid position!\n";
            return;
        }
        *(arr + pos) = x;
    }

    // Find student ID
    int find(int x) {
        for (int i = 0; i < length; i++) {
            if (*(arr + i) == x) return i;
        }
        return -1;
    }
    int size() {
        return length;
    }

    // display function 
    void printList() {
        if (isEmpty()) {
            cout << "List is empty!\n";
            return;
        }
        cout << "Enrolled Students: ";
        for (int i = 0; i < length; i++) {
            cout << *(arr + i) << " ";
        }
        cout << endl;
    }
    void reverseList() {
        for (int i = 0; i < length / 2; i++) {
            int temp = *(arr + i);
            *(arr + i) = *(arr + length - 1 - i);
            *(arr + length - 1 - i) = temp;
        }
    }

    void sort() {
        for (int i = 0; i < length - 1; i++) {
            for (int j = i + 1; j < length; j++) {
                if (*(arr + i) > *(arr + j)) {
                    int temp = *(arr + i);
                    *(arr + i) = *(arr + j);
                    *(arr + j) = temp;
                }
            }
        }
    }

    bool isFull() {
        return length == capacity;
    }

    bool isEmpty() {
        return length == 0;
    }
};

int main() {
    StudentList list(10);
    int choice, id, pos;

do {
        cout << "\n===== Student Enrollment System =====\n";
        cout << "1. Create new list\n";
        cout << "2. Insert student at end\n";
        cout << "3. Insert student at position\n";
        cout << "4. Remove student at position\n";
        cout << "5. Get student at position\n";
        cout << "6. Update student at position\n";
        cout << "7. Find student\n";
        cout << "8. Print list\n";
        cout << "9. Reverse list\n";
        cout << "10. Sort list\n";
        cout << "11. Clear list\n";
        cout << "12. Check if full\n";
        cout << "13. Check if empty\n";
        cout << "0. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;
 switch (choice) {
        case 1:
                list.createList();
                cout << "New list created.\n";
                break;
        case 2:
                cout << "Enter student ID: ";
                cin >> id;
                list.insert(id);
                break;
            case 3:
                cout << "Enter student ID: ";
                cin >> id;
                cout << "Enter position: ";
                cin >> pos;
                list.insert(id, pos);
                break;
        case 4:
                cout << "Enter position to remove: ";
                cin >> pos;
                list.remove(pos);
                break;
           case 5:
                cout << "Enter position: ";
                cin >> pos;
                cout << "Student ID: " << list.get(pos) << endl;
                break;
            case 6:
                cout << "Enter new student ID: ";
                cin >> id;
                cout << "Enter position: ";
                cin >> pos;
                list.update(id, pos);
                break;
            case 7:
                cout << "Enter student ID to find: ";
                cin >> id;
                pos = list.find(id);
                if (pos != -1)
                    cout << "Student found at position " << pos << endl;
                else
                    cout << "Student not found.\n";
                break;
            case 8:
                list.printList();
                break;
            case 9:
                list.reverseList();
                cout << "List reversed.\n";
                break;
            case 10:
                list.sort();
                cout << "List sorted.\n";
                break;
            case 11:
                list.clear();
                cout << "List cleared.\n";
                break;
            case 12:
                cout << (list.isFull() ? "List is full.\n" : "List is not full.\n");
                break;
            case 13:
                cout << (list.isEmpty() ? "List is empty.\n" : "List is not empty.\n");
                break;
            case 0:
                cout << "Exiting...\n";
                break;
            default:
                cout << "Invalid choice!\n";
        }

    } while (choice != 0);

    return 0;
}
