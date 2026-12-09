#include <iostream>
using namespace std;

class Node{
public:
    int data;
    Node* next;
Node(int value){
        data=value;
        next=nullptr;}
};

class CircularList{
public:
    Node* head;
    Node* tail;
    CircularList(){
        head = nullptr;
        tail = nullptr;
    }


    void insertEnd(int value){
        Node* newnode = new Node(value);
        if (head == nullptr){
            head = tail = newnode;
            tail->next = head;
        } else {
            tail->next = newnode;
            tail = newnode;
            tail->next = head;
        }
    }

    void insertFront(int value) {
        Node* newnode = new Node(value);
        if (head == nullptr) {
            head = tail = newnode;
            tail->next = head;
        } else {
            newnode->next = head;
            head = newnode;
            tail->next = head;
        }
    }

    void insertAtPos(int value, int pos) {
        if (pos <= 1) {
            insertFront(value);
            return;
        }
        Node* newnode = new Node(value);
        Node* temp = head;
        for (int i = 1; i < pos - 1 && temp->next != head; i++) {
            temp = temp->next;
        }
        newnode->next = temp->next;
        temp->next = newnode;
        if (temp == tail) {
            tail = newnode;
        }
    }

    void removeValue(int value){
        if (head == nullptr) return;

        Node* curr = head;
        Node* prev = tail;
        do {
            if (curr->data == value){
                if (curr == head){
                    head = head->next;
                    tail->next = head;
                }
                if (curr == tail){
                    tail = prev;
                    tail->next = head;
                }
                prev->next = curr->next;
                delete curr;
                return;
            }
            prev = curr;
            curr = curr->next;
        } while (curr != head);
    }

    void display() {
        if(head == nullptr) {
            cout << "Empty list" << endl;
            return;
        }
        Node* temp = head;
        do{
            cout << temp->data << " ";
            temp = temp->next;
        } while(temp != head);
        cout << "(back to " << head->data << ")" << endl;
    }
};

int main(){
    int arr[5]={3, 1, 2, 5, 8};

    cout<<"Original array: ";
    for(int i = 0; i < 5; i++) {
        cout << arr[i] << " ";
    }
    cout << endl;

    CircularList cl;

    for (int i = 0; i < 5; i++) {
        cl.insertEnd(arr[i]);
    }

    cout << "Circular list after array insertion: ";
    cl.display();

    cl.insertEnd(9);

    cl.insertAtPos(11, 3);

    cl.insertFront(4);

    cl.removeValue(1);
    cl.removeValue(2);
    cl.removeValue(5);

    cout << "Updated circular linked list: ";
    cl.display();

    return 0;
}
