#include <iostream>
using namespace std;

struct Node
{
    string key;
    string value;
    Node *next;

    Node(string k, string v)
    {
        key = k;
        value = v;
        next = nullptr;
    }
};

class HashTable
{
private:
    Node **table;
    int bucketCount;

    int hashFunction(const string &key)
    {
        int sum = 0;
        for (int i = 0; i < key.length(); i++)
        {
            sum += key[i];
        }
        return sum % bucketCount;
    }

public:
    HashTable(int buckets = 5)
    {
        bucketCount = buckets;
        table = new Node *[bucketCount];
        for (int i = 0; i < bucketCount; i++)
        {
            table[i] = nullptr;
        }
    }

    void insert(const string &key, const string &value)
    {
        int index = hashFunction(key);
        Node *newNode = new Node(key, value);
        newNode->next = table[index];
        table[index] = newNode;
    }

    void print()
    {
        for (int i = 0; i < bucketCount; i++)
        {
            cout << "[" << i << "]: ";
            Node *curr = table[i];
            while (curr != nullptr)
            {
                cout << "(" << curr->key << ", " << curr->value << ") -> ";
                curr = curr->next;
            }
            cout << "NULL\n";
        }
    }
};

int main()
{
    cout << "\nsheryar khan 23P-0643\n";
    HashTable myhash;

    int n;
    cout << "How many records do you want to insert? ";
    cin >> n;

    for (int i = 0; i < n; i++)
    {
        string key, value;
        cout << "\nEnter key: ";
        cin >> key;
        cout << "Enter value: ";
        cin >> value;
        myhash.insert(key, value);
    }

    cout << "\nHash Table:\n";
    myhash.print();

    return 0;
}
