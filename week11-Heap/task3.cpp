#include <iostream>
using namespace std;

void maxHeapify(int a[], int n, int i)
{
    int largest = i;
    int l = 2 * i + 1;
    int r = 2 * i + 2;

    if (l < n && a[l] > a[largest])
        largest = l;
    if (r < n && a[r] > a[largest])
        largest = r;

    if (largest != i)
    {
        swap(a[i], a[largest]);
        maxHeapify(a, n, largest);
    }
}

void minHeapify(int a[], int n, int i)
{
    int smallest = i;
    int l = 2 * i + 1;
    int r = 2 * i + 2;

    if (l < n && a[l] < a[smallest])
        smallest = l;
    if (r < n && a[r] < a[smallest])
        smallest = r;

    if (smallest != i)
    {
        swap(a[i], a[smallest]);
        minHeapify(a, n, smallest);
    }
}

void buildMaxHeap(int a[], int n)
{
    for (int i = n / 2 - 1; i >= 0; i--)
        maxHeapify(a, n, i);
}

void buildMinHeap(int a[], int n)
{
    for (int i = n / 2 - 1; i >= 0; i--)
        minHeapify(a, n, i);
}

void deleteFromMaxHeap(int a[], int &n, int value)
{
    int idx = -1;
    for (int i = 0; i < n; i++)
        if (a[i] == value)
            idx = i;

    if (idx == -1)
        return;

    a[idx] = a[n - 1];
    n--;
    maxHeapify(a, n, idx);
}

void deleteFromMinHeap(int a[], int &n, int value)
{
    int idx = -1;
    for (int i = 0; i < n; i++)
        if (a[i] == value)
            idx = i;

    if (idx == -1)
        return;

    a[idx] = a[n - 1];
    n--;
    minHeapify(a, n, idx);
}

void heapSort(int a[], int n)
{
    buildMaxHeap(a, n);
    for (int i = n - 1; i > 0; i--)
    {
        swap(a[0], a[i]);
        maxHeapify(a, i, 0);
    }
}

int main()
{
    cout << "\n23P-0643" << endl;
    cout << "sheryarkhan" << endl;
    int n;
    cout << "Enter number of elements: ";
    cin >> n;

    int arr[100];
    cout << "Enter elements: ";
    for (int i = 0; i < n; i++)
        cin >> arr[i];

    int maxHeap[100], minHeap[100], sorted[100];
    int maxSize = n, minSize = n;

    for (int i = 0; i < n; i++)
    {
        maxHeap[i] = arr[i];
        minHeap[i] = arr[i];
        sorted[i] = arr[i];
    }

    buildMaxHeap(maxHeap, maxSize);
    buildMinHeap(minHeap, minSize);

    int delMax, delMin;
    cout << "Enter value to delete from Max Heap: ";
    cin >> delMax;
    deleteFromMaxHeap(maxHeap, maxSize, delMax);

    cout << "Enter value to delete from Min Heap: ";
    cin >> delMin;
    deleteFromMinHeap(minHeap, minSize, delMin);

    cout << "\nMax Heap after deletion: ";
    for (int i = 0; i < maxSize; i++)
        cout << maxHeap[i] << " ";

    cout << "\nMin Heap after deletion: ";
    for (int i = 0; i < minSize; i++)
        cout << minHeap[i] << " ";

    heapSort(sorted, n);

    cout << "\nSorted Max Heap: ";
    for (int i = 0; i < n; i++)
        cout << sorted[i] << " ";

    cout << endl;
    return 0;
}
