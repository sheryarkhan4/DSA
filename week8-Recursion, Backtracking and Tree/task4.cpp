#include <iostream>
using namespace std;

// Node structure for singly linked list
struct Node
{
    int data;
    Node *next;
};

// Function to insert a node at the end
void insert(Node *&head, int value)
{
    Node *newNode = new Node{value, nullptr};
    if (head == nullptr)
    {
        head = newNode;
        return;
    }
    Node *temp = head;
    while (temp->next != nullptr)
        temp = temp->next;
    temp->next = newNode;
}

// Recursive function to search for a value (Non-tail recursion)
bool search(Node *head, int key)
{
    if (head == nullptr)
        return false;

    // Recursive call first (non-tail recursion)
    bool foundInRest = search(head->next, key);

    // Process current node after recursion returns
    if (head->data == key)
        return true;

    return foundInRest;
}

// Function to display the list
void display(Node *head)
{
    while (head != nullptr)
    {
        cout << head->data << " -> ";
        head = head->next;
    }
    cout << "NULL" << endl;
}

// Main function
int main()
{
    cout << endl;
    cout << "23P-0643" << endl;
    Node *head = nullptr;

    // Insert elements into the list
    insert(head, 10);
    insert(head, 20);
    insert(head, 30);
    insert(head, 40);
    insert(head, 50);

    cout << "Linked List: ";
    display(head);

    int key;
    cout << "Enter value to search: ";
    cin >> key;

    if (search(head, key))
        cout << key << " found in the list." << endl;
    else
        cout << key << " not found in the list." << endl;

    return 0;
}
