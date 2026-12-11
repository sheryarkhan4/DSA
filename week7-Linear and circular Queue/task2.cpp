#include <iostream>
using namespace std;

class Node
{
public:
    int data;
    Node *next;
    Node(int val) : data(val), next(nullptr) {}
};

class LinearQueue
{
    Node *front;
    Node *rear;

public:
    LinearQueue() { front = rear = nullptr; }
    void enqueue(int value)
    {
        Node *newNode = new Node(value);
        if (rear == nullptr)
            front = rear = newNode;
        else
        {
            rear->next = newNode;
            rear = newNode;
        }
        cout << "Enqueued (Linear): " << value << endl;
        show();
    }
    void dequeue()
    {
        if (front == nullptr)
        {
            cout << "Queue is EMPTY!" << endl;
            return;
        }
        Node *temp = front;
        cout << "Dequeued (Linear): " << front->data << endl;
        front = front->next;
        if (front == nullptr)
            rear = nullptr;
        delete temp;
        show();
    }
    void show()
    {
        cout << "Queue (Linear): ";
        Node *temp = front;
        while (temp)
        {
            cout << temp->data << " -> ";
            temp = temp->next;
        }
        cout << "NULL" << endl
             << endl;
    }
};

class CNode
{
public:
    int data;
    CNode *next;
    CNode(int val) : data(val), next(nullptr) {}
};

class CircularQueue
{
    CNode *front;
    CNode *rear;

public:
    CircularQueue() { front = rear = nullptr; }
    void enqueue(int value)
    {
        CNode *newNode = new CNode(value);
        if (front == nullptr)
        {
            front = rear = newNode;
            rear->next = front;
        }
        else
        {
            rear->next = newNode;
            rear = newNode;
            rear->next = front;
        }
        cout << "Enqueued (Circular): " << value << endl;
        show();
    }
    void dequeue()
    {
        if (front == nullptr)
        {
            cout << "Queue is EMPTY!" << endl;
            return;
        }
        int removed = front->data;
        if (front == rear)
        {
            delete front;
            front = rear = nullptr;
        }
        else
        {
            CNode *temp = front;
            front = front->next;
            rear->next = front;
            delete temp;
        }
        cout << "Dequeued (Circular): " << removed << endl;
        show();
    }
    void show()
    {
        if (front == nullptr)
        {
            cout << "Queue (Circular): EMPTY\n\n";
            return;
        }
        cout << "Queue (Circular): ";
        CNode *temp = front;
        do
        {
            cout << temp->data << " -> ";
            temp = temp->next;
        } while (temp != front);
        cout << "(back to front)\n\n";
    }
};

int main()
{
    cout << "23P-0643" << endl;
    LinearQueue lq;
    CircularQueue cq;
    int choice, value, type;

    while (true)
    {
        cout << "1. Linear Queue\n2. Circular Queue\n3. Exit\nEnter type: ";
        cin >> type;
        if (type == 3)
            break;
        cout << "1. Enqueue\n2. Dequeue\n3. Show\n4. Back\n";
        while (true)
        {
            cout << "Enter choice: ";
            cin >> choice;
            if (choice == 4)
                break;
            switch (type)
            {
            case 1:
                if (choice == 1)
                {
                    cout << "Enter value: ";
                    cin >> value;
                    lq.enqueue(value);
                }
                else if (choice == 2)
                    lq.dequeue();
                else if (choice == 3)
                    lq.show();
                break;
            case 2:
                if (choice == 1)
                {
                    cout << "Enter value: ";
                    cin >> value;
                    cq.enqueue(value);
                }
                else if (choice == 2)
                    cq.dequeue();
                else if (choice == 3)
                    cq.show();
                break;
            }
        }
    }
    return 0;
}
