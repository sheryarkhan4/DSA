#include <iostream>
using namespace std;

int heapArr[100];
int heapSize = 0;

void swapValues(int &a, int &b)
{
    int temp = a;
    a = b;
    b = temp;
}

void insertHeap(int value)
{
    heapArr[heapSize] = value;
    int current = heapSize;
    heapSize++;

    while (current > 0)
    {
        int parent = (current - 1) / 2;
        if (heapArr[parent] > heapArr[current])
        {
            swapValues(heapArr[parent], heapArr[current]);
            current = parent;
        }
        else
        {
            break;
        }
    }
}

void displayHeap()
{
    for (int i = 0; i < heapSize; i++)
    {
        cout << heapArr[i] << " ";
    }
    cout << endl;
}

int main()
{
    cout << "\n23P-0643" << endl;
    cout << "sheryarkhan" << endl;
    int n;
    cout << "Enter number of initial packages: ";
    cin >> n;

    cout << "Enter priority levels: ";
    for (int i = 0; i < n; i++)
    {
        int x;
        cin >> x;
        insertHeap(x);
    }

    cout << "Heap before insertion: ";
    displayHeap();

    int newPriority;
    cout << "Enter new package priority: ";
    cin >> newPriority;

    insertHeap(newPriority);

    cout << "Updated heap: ";
    displayHeap();

    return 0;
}
