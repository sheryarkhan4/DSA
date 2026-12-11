#include <iostream>
using namespace std;

struct Node
{
    int arrival_time;
    int service_time;
    Node *next;
    Node(int a, int s)
    {
        arrival_time = a;
        service_time = s;
        next = NULL;
    }
};

class PatientQueue
{
    Node *front;
    Node *rear;
    int current_size;
    int peak_size;

public:
    PatientQueue()
    {
        front = rear = NULL;
        current_size = peak_size = 0;
    }

    void enqueue(int arrival, int service)
    {
        Node *newNode = new Node(arrival, service);
        if (rear == NULL)
        {
            front = rear = newNode;
        }
        else
        {
            rear->next = newNode;
            rear = newNode;
        }
        current_size++;
        if (current_size > peak_size)
            peak_size = current_size;
    }

    bool isEmpty()
    {
        return front == NULL;
    }

    Node *dequeue()
    {
        if (front == NULL)
            return NULL;
        Node *temp = front;
        front = front->next;
        if (front == NULL)
            rear = NULL;
        current_size--;
        return temp;
    }

    int getPeakSize()
    {
        return peak_size;
    }
};

int main()
{
    cout << "23P-0643" << endl;
    PatientQueue pq;
    int n;
    cout << "Enter number of patients: ";
    cin >> n;

    for (int i = 0; i < n; i++)
    {
        int a, s;
        cout << "\nEnter arrival time for patient " << i + 1 << ": ";
        cin >> a;
        cout << "Enter service time for patient " << i + 1 << ": ";
        cin >> s;
        pq.enqueue(a, s);
    }

    cout << "\n--- Vaccination Simulation ---\n\n";
    cout << "Arrival\tService\tWait\n";

    int nurse_free_time = 0;
    int total_wait = 0;
    int longest_idle = 0;

    while (!pq.isEmpty())
    {
        Node *patient = pq.dequeue();

        if (patient->arrival_time > nurse_free_time)
        {
            int idle_time = patient->arrival_time - nurse_free_time;
            if (idle_time > longest_idle)
                longest_idle = idle_time;
            nurse_free_time = patient->arrival_time;
        }

        int wait_time = nurse_free_time - patient->arrival_time;
        if (wait_time < 0)
            wait_time = 0;

        total_wait += wait_time;

        cout << patient->arrival_time << "\t"
             << patient->service_time << "\t"
             << wait_time << "\n";

        nurse_free_time += patient->service_time;

        delete patient;
    }

    double avg_wait = (n == 0) ? 0 : (double)total_wait / n;

    cout << "\n--- Simulation Summary ---\n";
    cout << "Average waiting time: " << avg_wait << " minutes\n";
    cout << "Peak system size: " << pq.getPeakSize() << " patients\n";
    cout << "Longest idle stretch: " << longest_idle << " minutes\n";

    return 0;
}
