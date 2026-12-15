#include <iostream>
using namespace std;

void heapify(int heap[], int size, int i)
{
    int largest = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;

    if (left < size && heap[left] > heap[largest])
        largest = left;

    if (right < size && heap[right] > heap[largest])
        largest = right;

    if (largest != i)
    {
        swap(heap[i], heap[largest]);
        heapify(heap, size, largest);
    }
}

int removeRoot(int heap[], int &size)
{
    if (size <= 0)
    {
        cout << "Heap is empty!" << endl;
        return -1;
    }

    int rootValue = heap[0];
    heap[0] = heap[size - 1];
    size--;
    heapify(heap, size, 0);

    return rootValue;
}

int main()
{
    cout << "\n23P-0643" << endl;
    cout << "sheryarkhan" << endl;
    int heap[] = {50, 30, 40, 10, 20, 35};
    int size = 6;

    cout << "Original Max-Heap: ";
    for (int i = 0; i < size; i++)
        cout << heap[i] << " ";
    cout << endl;

    int removed = removeRoot(heap, size);
    cout << "Removed Root (Highest Priority): " << removed << endl;

    cout << "Updated Heap: ";
    for (int i = 0; i < size; i++)
        cout << heap[i] << " ";
    cout << endl;

    return 0;
}
