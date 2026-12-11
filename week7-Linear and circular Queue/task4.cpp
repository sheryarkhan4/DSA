#include <iostream>
#include <string>
using namespace std;

struct Order
{
    int id;
    int qtyA, qtyB, qtyC;
    bool delayed;  // true if this order has been deferred once
    string status; // Fulfilled, Deferred, or Canceled
    Order *next;

    Order(int i, int a, int b, int c)
    {
        id = i;
        qtyA = a;
        qtyB = b;
        qtyC = c;
        delayed = false;
        status = "Pending";
        next = NULL;
    }
};

class OrderQueue
{
    Order *front;
    Order *rear;

public:
    OrderQueue()
    {
        front = rear = NULL;
    }

    void enqueue(Order *newOrder)
    {
        if (rear == NULL)
        {
            front = rear = newOrder;
        }
        else
        {
            rear->next = newOrder;
            rear = newOrder;
        }
    }

    bool isEmpty()
    {
        return front == NULL;
    }

    Order *dequeue()
    {
        if (front == NULL)
            return NULL;
        Order *temp = front;
        front = front->next;
        if (front == NULL)
            rear = NULL;
        temp->next = NULL; // detach
        return temp;
    }
};

int main()
{
    cout << "23P-0643" << endl;
    int stockA, stockB, stockC;
    cout << "Enter initial stock for Item A: ";
    cin >> stockA;
    cout << "Enter initial stock for Item B: ";
    cin >> stockB;
    cout << "Enter initial stock for Item C: ";
    cin >> stockC;

    OrderQueue q;
    int n;
    cout << "\nEnter number of customer orders: ";
    cin >> n;

    for (int i = 0; i < n; i++)
    {
        int a, b, c;
        cout << "\n--- Enter details for Order " << (i + 1) << " ---\n";
        cout << "Enter quantity of Item A: ";
        cin >> a;
        cout << "Enter quantity of Item B: ";
        cin >> b;
        cout << "Enter quantity of Item C: ";
        cin >> c;
        Order *newOrder = new Order(i + 1, a, b, c);
        q.enqueue(newOrder);
    }

    int fulfilled = 0, deferred = 0, canceled = 0;

    cout << "\n--- Processing Orders ---\n";

    while (!q.isEmpty())
    {
        Order *current = q.dequeue();

        bool canFulfill =
            (current->qtyA <= stockA &&
             current->qtyB <= stockB &&
             current->qtyC <= stockC);

        if (canFulfill)
        {
            stockA -= current->qtyA;
            stockB -= current->qtyB;
            stockC -= current->qtyC;
            current->status = "Fulfilled";
            fulfilled++;
            cout << "Order " << current->id << " fulfilled.\n";
            delete current;
        }
        else if (!current->delayed)
        {
            current->delayed = true;
            current->status = "Deferred";
            q.enqueue(current);
            deferred++;
            cout << "Order " << current->id << " deferred (not enough stock).\n";
        }
        else
        {
            current->status = "Canceled";
            canceled++;
            cout << "Order " << current->id << " canceled (still insufficient stock).\n";
            delete current;
        }
    }

    cout << "\n--- Summary ---\n";
    cout << "Fulfilled orders: " << fulfilled << endl;
    cout << "Deferred (once): " << deferred << endl;
    cout << "Canceled orders: " << canceled << endl;
    cout << "Remaining Stock - A: " << stockA
         << ", B: " << stockB
         << ", C: " << stockC << endl;

    return 0;
}
