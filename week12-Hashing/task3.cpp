#include <iostream>
using namespace std;

class Node
{
public:
    int data;
    Node *next;

    Node(int d)
    {
        data = d;
        next = NULL;
    }
};

class Hash
{
private:
    int bucketCount;
    Node **table;

    int hashFunction(int key)
    {
        return key % bucketCount;
    }

public:
    Hash(int size)
    {
        bucketCount = size;
        table = new Node *[bucketCount];
        for (int i = 0; i < bucketCount; i++)
            table[i] = NULL;
    }

    void insert(int key)
    {
        int index = hashFunction(key);
        Node *newNode = new Node(key);

        // insert at start of linked list
        newNode->next = table[index];
        table[index] = newNode;

        cout << key << " inserted";
    }

    void remove(int key)
    {
        int index = hashFunction(key);
        Node *curr = table[index];
        Node *prev = NULL;

        while (curr != NULL)
        {
            if (curr->data == key)
            {
                if (prev == NULL)
                    table[index] = curr->next;
                else
                    prev->next = curr->next;

                delete curr;
                cout << key << " deleted";
                return;
            }
            prev = curr;
            curr = curr->next;
        }

        cout << key << " not found";
    }

    bool search(int key)
    {
        int index = hashFunction(key);
        Node *curr = table[index];

        while (curr != NULL)
        {
            if (curr->data == key)
                return true;
            curr = curr->next;
        }
        return false;
    }

    void display()
    {
        for (int i = 0; i < bucketCount; i++)
        {
            cout << "Bucket " << i << ": ";
            Node *curr = table[i];
            while (curr != NULL)
            {
                cout << curr->data << " -> ";
                curr = curr->next;
            }
            cout << "NULL\n";
        }
    }
};

int main()
{
    cout << "\nsheryar khan 23P-0643" << endl;
    Hash h(10); // 10 buckets
    h.insert(15);
    h.insert(25);
    h.insert(35);
    h.display();

    cout << "\nSearching 25: ";
    if (h.search(25))
    {
        cout << "Found";
    }
    else
    {
        cout << "Not Found";
    }
    cout << endl;

    h.remove(25);
    h.display();

    return 0;
}
