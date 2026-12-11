#include <iostream>
using namespace std;

class CircularQueue
{
    int front, rear, capacity;
    int *queue;

public:
    CircularQueue(int size)
    {
        capacity = size;
        queue = new int[capacity];
        front = rear = -1;
        for (int i = 0; i < capacity; i++)
            queue[i] = -1; // to visualize empty slots
    }

    void enqueue(int value)
    {
        // ----------------------------------------------------
        // Check if full
        if ((rear + 1) % capacity == front)
        {
            cout << "Queue is FULL! Cannot enqueue " << value << endl;
            return;
        }

        // If first insertion
        if (front == -1)
            front = 0;

        // Move rear circularly
        rear = (rear + 1) % capacity;
        queue[rear] = value;
        cout << "Enqueued: " << value << endl;

        // (We use real values for the given sequence)
        //
        // 1️ enqueue(10)
        //    Before: front = -1, rear = -1, queue = [-1, -1, -1]
        //    After:  front = 0, rear = 0, queue = [10, -1, -1]
        //
        // 2️ enqueue(20)
        //    Before: front = 0, rear = 0, queue = [10, -1, -1]
        //    After:  front = 0, rear = 1, queue = [10, 20, -1]
        //
        // 3️ enqueue(30)
        //    Before: front = 0, rear = 1, queue = [10, 20, -1]
        //    After:  front = 0, rear = 2, queue = [10, 20, 30]
        //
        // (Now full: because (rear+1)%capacity == front → (2+1)%3 == 0)
        //
        // 5️ enqueue(40)  (after one dequeue)
        //    Before: front = 1, rear = 2, queue = [-1, 20, 30]
        //    After:  rear wraps around → (2+1)%3 = 0
        //            front = 1, rear = 0, queue = [40, 20, 30]
        // ----------------------------------------------------

        showStatus();
    }

    void dequeue()
    {
        // ----------------------------------------------------
        // Check if empty
        if (front == -1)
        {
            cout << "Queue is EMPTY! Cannot dequeue.\n";
            return;
        }

        int removed = queue[front];
        queue[front] = -1; // just to visualize empty slot
        cout << "Dequeued: " << removed << endl;

        // ----------------------------------------------------
        //  Step-by-step Explanation:
        //
        // 4️ dequeue()
        //    Before: front = 0, rear = 2, queue = [10, 20, 30]
        //    Removed = queue[front] = 10
        //    After:  front moves circularly → (0+1)%3 = 1
        //            front = 1, rear = 2, queue = [-1, 20, 30]
        // ----------------------------------------------------

        // Queue becomes empty
        if (front == rear)
            front = rear = -1;
        else
            front = (front + 1) % capacity;

        showStatus();
    }

    void showStatus()
    {
        cout << "Front = " << front << ", Rear = " << rear << ", Queue: [ ";
        for (int i = 0; i < capacity; i++)
            cout << queue[i] << " ";
        cout << "]" << endl
             << endl;
    }
};

int main()
{
    cout << "23P_0643" << endl;
    CircularQueue cq(3);

    cq.enqueue(10);
    cq.enqueue(20);
    cq.enqueue(30);
    cq.dequeue();
    cq.enqueue(40);

    return 0;
}
