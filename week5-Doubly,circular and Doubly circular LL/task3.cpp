#include <iostream>
using namespace std;

class Node{
public:
    int data;
    Node* next;

    Node(int value){
        data=value;
        next=nullptr;
    }
};

class CircularList{
public:
    Node* head;
    Node* tail;

    CircularList(){
        head =nullptr;
        tail= nullptr;
    }
    
    void insert(int value) {
        Node* newnode = new Node(value);
        if(head == nullptr) {
            head = newnode;
            tail = newnode;
            tail->next = head; // circular link
        }
        else{
            tail->next = newnode;
            tail = newnode;
            tail->next = head; // maintain circular
        }
    }
    
    void display(){
        if(head==nullptr) {
            cout<<"Empty list" << endl;
            return;
        }
Node* temp = head;
        do{
            cout << temp->data << " ";
            temp = temp->next;
        } while (temp != head);
        cout << "(back to " << head->data << ")" << endl;
    }

    // Rotate list by k positions
    void shift(int k) {
        if (head == nullptr || k == 0) return;

        // Move head forward k times
        for (int i = 0; i < k; i++) {
            head = head->next;
            tail = tail->next;
        }
    }
};

int main() {
    CircularList cl;

    cl.insert(3);
    cl.insert(5);
    cl.insert(9);
    cl.insert(2);
    cl.insert(3);
    cl.insert(5);
    cl.insert(8);
    cout << "Original Circular List: ";
    cl.display();

    int number;
    cout << "Enter the number: ";
    cin >> number;

    cl.shift(number);

    cout << "After rotation: ";
    cl.display();

    return 0;
}
