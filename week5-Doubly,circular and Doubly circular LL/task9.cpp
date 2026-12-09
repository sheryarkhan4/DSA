#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* prev;
    Node* next;
    Node(int val) : data(val), prev(NULL), next(NULL) {}
};

void insertEnd(Node*& head, int val) {
    Node* newNode = new Node(val);
    if (!head) {
        head = newNode;
        head->next = head;
        head->prev = head;
        return;
    }
    Node* tail = head->prev;
    tail->next = newNode;
    newNode->prev = tail;
    newNode->next = head;
    head->prev = newNode;
}

void printList(Node* head) {
    if (!head) {
        cout << "List empty\n";
        return;
    }
    Node* temp = head;
    do {
        cout << temp->data << " ⇔ ";
        temp = temp->next;
    } while (temp != head);
    cout << "(back to " << head->data << ")\n";
}

void rearrangeList(Node*& head) {
    if (!head || head->next == head) return;

    Node* altHead = NULL; 
    Node* curr = head->next; 
    bool take = true;

    while (curr != head){
        Node* nextNode = curr->next;
        if (take){
            curr->prev->next = curr->next;
            curr->next->prev = curr->prev;


            if (!altHead) {
                altHead = curr;
                altHead->next = altHead;
                altHead->prev = altHead;
            } else {
                Node* tailAlt = altHead->prev;
                tailAlt->next = curr;
                curr->prev = tailAlt;
                curr->next = altHead;
                altHead->prev = curr;
            }
        }
        take = !take;
        curr = nextNode;
    }

    if (altHead) {
        Node* temp = altHead;
        do {
            Node* t = temp->next;
            temp->next = temp->prev;
            temp->prev = t;
            temp = t;
        } while (temp != altHead);
        altHead = altHead->prev;
    }

    if (altHead) {
        Node* tailMain = head->prev;
        Node* tailAlt = altHead->prev;

        tailMain->next = altHead;
        altHead->prev = tailMain;

        tailAlt->next = head;
        head->prev = tailAlt;
    }
}

int main() {
    Node* head = NULL;
    int n, val;

    cout << "Enter number of elements in the circular doubly linked list: ";
    cin >> n;

    cout << "Enter " << n << " elements: ";
    for (int i = 0; i < n; i++) {
        cin >> val;
        insertEnd(head, val);
    }

    cout << "\nOriginal Circular Doubly Linked List:\n";
    printList(head);

    rearrangeList(head);

    cout << "After Rearrangement:\n";
    printList(head);

    return 0;
}
