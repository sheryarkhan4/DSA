#include <iostream>
using namespace std;

class Stack
{
    int *arr;
    int top;
    int capacity;

public:
    Stack(int size)
    {
        capacity = size;
        arr = new int[capacity];
        top = -1;
    }

    ~Stack()
    {
        delete[] arr;
    }

    bool isEmpty()
    {
        return top == -1;
    }

    bool isFull()
    {
        return top == capacity - 1;
    }

    void push(int value)
    {
        if (isFull())
        {
            cout << "Stack overflow\n";
            return;
        }
        arr[++top] = value;
    }

    int pop()
    {
        if (isEmpty())
        {
            cout << "Stack underflow\n";
            return -1;
        }
        return arr[top--];
    }

    void display()
    {
        if (isEmpty())
        {
            cout << "(empty)\n";
            return;
        }
        for (int i = top; i >= 0; i--)
            cout << arr[i] << " ";
        cout << endl;
    }
};

int main()
{
    int size;
    cout << "23P-0643" << endl;
    cout << "Enter size of stacks: ";
    cin >> size;

    Stack A(size), B(size);

    int n;
    cout << "Enter number of elements to push into Stack A (<= " << size << "): ";
    cin >> n;

    if (n > size)
    {
        cout << "Error: number exceeds stack size\n";
        return 0;
    }

    cout << "Enter " << n << " integers:\n";
    for (int i = 0; i < n; i++)
    {
        int val;
        cin >> val;
        A.push(val);
    }

    cout << "\nTransferring elements from Stack A to Stack B...\n";
    while (!A.isEmpty())
    {
        int value = A.pop();
        B.push(value);
    }

    cout << "\nStack A (after transfer): ";
    A.display();

    cout << "Stack B (after transfer): ";
    B.display();

    return 0;
}
