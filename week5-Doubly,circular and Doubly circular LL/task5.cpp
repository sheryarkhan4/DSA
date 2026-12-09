#include <iostream>
using namespace std;

class Node{
public:
    int data;
    Node* prev;
    Node* next;

    Node(int val) {
        data = val;
        prev = next = nullptr;
    }
};

class DoublyLinkedList{
public:
    Node* head;
    Node* tail;

DoublyLinkedList(){
    head = tail = nullptr;
}

    void insert(int val){
        Node* newNode = new Node(val);
        if (!head) {
            head = tail = newNode;
        } else {
            tail->next = newNode;
            newNode->prev = tail;
            tail = newNode;
        }
    }
    
    void display() {
        Node* temp = head;
        while (temp) {
            cout << temp->data;
            if (temp->next) cout << " > ";
            temp = temp->next;
        }
        cout << " > NULL" << endl;
    }

    void rearrangeEvenOdd() {
        if (!head) return;

        Node* evenHead = nullptr;
        Node* evenTail = nullptr;
        Node* oddHead = nullptr;
        Node* oddTail = nullptr;

        Node* curr = head;
        while (curr) {
            Node* nextNode = curr->next; 
            curr->next = curr->prev = nullptr;

            if (curr->data % 2 == 0) { // even
                if (!evenHead) {
                    evenHead = evenTail = curr;
                } else {
                    evenTail->next = curr;
                    curr->prev = evenTail;
                    evenTail = curr;
                }
            }else { // odd
                if (!oddHead) {
                    oddHead = oddTail = curr;
                } else {
                    oddTail->next = curr;
                    curr->prev = oddTail;
                    oddTail = curr;
                }
            }
            curr = nextNode;
        }

        if (!evenHead || !oddHead) {
            if (evenHead) { head = evenHead; tail = evenTail; }
            else { head = oddHead; tail = oddTail; }
            return;
        }


        evenTail->next = oddHead;
        oddHead->prev = evenTail;

        head = evenHead;
        tail = oddTail;
    }
};

int main(){
    DoublyLinkedList dll;
    int n, val;

    cout << "Enter number of elements: ";
    cin >> n;

    cout << "Enter " << n << " integers: ";
    for (int i = 0; i < n; i++) {
        cin >> val;
        dll.insert(val);
    }

    cout << "\nOriginal List:" << endl;
    dll.display();

    dll.rearrangeEvenOdd();

    cout << "Modified List:" << endl;
    dll.display();

    return 0;
}
