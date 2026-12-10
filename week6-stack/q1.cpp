#include <iostream>
using namespace std;

class Stack
{
    string *arr;
    int top;
    int capacity;

public:
    Stack(int size)
    {
        capacity = size;
        arr = new string[capacity];
        top = -1;
    }

    ~Stack()
    {
        delete[] arr;
    }

    bool isEmpty() { return top == -1; }
    bool isFull() { return top == capacity - 1; }

    void push(string x)
    {
        if (isFull())
        {
            cout << "Stack overflow! Cannot load more containers.\n";
            return;
        }
        arr[++top] = x;
    }

    string pop()
    {
        if (isEmpty())
        {
            cout << "Stack underflow!\n";
            return "";
        }
        return arr[top--];
    }

    string peek()
    {
        if (isEmpty())
            return "";
        return arr[top];
    }

    void displayBottomToTop()
    {
        if (isEmpty())
        {
            cout << "Stack is empty\n";
            return;
        }
        cout << "\nFinal Stack State (Bottom to Top)\n";
        for (int i = 0; i <= top; i++)
        {
            cout << arr[i] << endl;
        }
    }
};

int main()
{
    int maxSize, n;
    cout << "23P-0643" << endl;
    cout << "Enter maximum stack capacity: ";
    cin >> maxSize;

    Stack containers(maxSize);
    Stack tempStack(maxSize);

    cout << "Enter number of containers to load (<= " << maxSize << "): ";
    cin >> n;

    if (n > maxSize)
    {
        cout << "Error: Number of containers exceeds stack capacity\n";
        return 0;
    }

    cout << "Enter container IDs in loading order:\n";
    for (int i = 0; i < n; i++)
    {
        string id;
        cin >> id;
        containers.push(id);
    }

    string request;
    cout << "\nEnter the ID of the container to unload: ";
    cin >> request;

    bool found = false;

    cout << "\nUnloading Process\n";

    while (!containers.isEmpty())
    {
        string topContainer = containers.peek();
        if (topContainer == request)
        {
            cout << "Container " << request << " found at the top and unloaded\n";
            containers.pop();
            found = true;
            break;
        }
        else
        {
            cout << "Temporarily removing container " << topContainer << "\n";
            tempStack.push(containers.pop());
        }
    }

    if (!found)
    {
        cout << "\nContainer " << request << " not found in the stack\n";
    }
    else
    {
        cout << "\nReloading Containers\n";
        while (!tempStack.isEmpty())
        {
            string id = tempStack.pop();
            cout << "Reloading container " << id << "\n";
            containers.push(id);
        }
    }

    containers.displayBottomToTop();
    return 0;
}
