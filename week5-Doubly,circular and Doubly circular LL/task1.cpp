#include <iostream>
using namespace std;

// Doubly Linked List Node
struct DNode {
    int data;
    DNode* prev;
    DNode* next;
    DNode(int val) : data(val), prev(NULL), next(NULL) {}
};

// Circular Linked List Node
struct CNode {
    int data;
    CNode* next;
    CNode(int val) : data(val), next(NULL) {}
};
// Doubly Circular Linked List Node
struct DCNode {
    int data;
    DCNode* prev;
    DCNode* next;
    DCNode(int val) : data(val), prev(NULL), next(NULL) {}
};
// 1. Doubly Linked List Implementation
class DoublyLinkedList {
    DNode* head;
    DNode* tail;

public:
    DoublyLinkedList() : head(NULL), tail(NULL) {}

    void append(int data) {
        DNode* newNode = new DNode(data);
        if (!head) {
            head = tail = newNode;
            return;
        }
        tail->next = newNode;
        newNode->prev = tail;
        tail = newNode;
    }

    void prepend(int data) {
        DNode* newNode = new DNode(data);
        if (!head) {
            head = tail = newNode;
            return;
        }
        newNode->next = head;
        head->prev = newNode;
        head = newNode;
    }

    void insertAtPosition(int pos, int data) {
        if (pos <= 1) {
            prepend(data);
            return;
        }
        DNode* temp = head;
        int count = 1;
        while (temp && count < pos - 1) {
            temp = temp->next;
            count++;
        }
        if (!temp) { append(data); return; }
        DNode* newNode = new DNode(data);
        newNode->next = temp->next;
        if (temp->next) temp->next->prev = newNode;
        temp->next = newNode;
        newNode->prev = temp;
        if (temp == tail) tail = newNode;
    }

    void deleteNode(int data){
        DNode* temp = head;
        while (temp && temp->data != data) temp = temp->next;
        if (!temp) { cout << "Not Found\n"; return; }
        if (temp == head) head = head->next;
        if (temp == tail) tail = tail->prev;
        if (temp->prev) temp->prev->next = temp->next;
        if (temp->next) temp->next->prev = temp->prev;
        delete temp;
    }
    void search(int data){
        DNode* temp=head;
        int pos = 1;
        while (temp){
            if (temp->data == data) { cout << "Found at pos " << pos << endl; return; }
            temp = temp->next; pos++;}
        cout << "Not Found\n";
    }

    void display() {
        DNode* temp = head;
        while (temp) {
            cout << temp->data << " > ";
            temp = temp->next;}
        cout << "NULL\n";
    }
    void reverse(){
        DNode* current = head;
        DNode* temp = NULL;
        while(current){
            temp = current->prev;
            current->prev = current->next;
            current->next = temp;
            current = current->prev;
        }
        if(temp) {
            tail = head;
            head = temp->prev;}
    }
};

// 2. Circular Linked List Implementation
class CircularLinkedList {
    CNode* head;

public:
    CircularLinkedList() : head(NULL) {}

    void append(int data) {
        CNode* newNode = new CNode(data);
        if (!head) {
            head = newNode;
            head->next = head;
            return;
        }
        CNode* temp = head;
        while (temp->next != head) temp = temp->next;
        temp->next = newNode;
        newNode->next = head;
    }

    void prepend(int data) {
        CNode* newNode = new CNode(data);
        if (!head) {
            head = newNode;
            head->next = head;
            return;
        }
        CNode* temp = head;
        while (temp->next != head) temp = temp->next;
        temp->next = newNode;
        newNode->next = head;
        head = newNode;
    }

    void insertAtPosition(int pos, int data) {
        if (pos <= 1) { prepend(data); return; }
        CNode* temp = head;
        int count = 1;
        while (count < pos - 1 && temp->next != head) {
            temp = temp->next; count++;
        }
        CNode* newNode = new CNode(data);
        newNode->next = temp->next;
        temp->next = newNode;
    }

    void deleteNode(int data) {
        if (!head) return;
        CNode* curr = head, *prev = NULL;
        do {
            if (curr->data == data) {
                if (curr == head) {
                    CNode* temp = head;
                    while (temp->next != head) temp = temp->next;
                    if (head->next == head) { delete head; head = NULL; return; }
                    temp->next = head->next;
                    head = head->next;
                    delete curr;
                    return;
                } else {
                    prev->next = curr->next;
                    delete curr;
                    return;
                }
            }
            prev = curr;
            curr = curr->next;
        } while (curr != head);
        cout << "Not Found\n";
    }

    void search(int data) {
        if (!head) return;
        CNode* temp = head;
        int pos = 1;
        do {
            if (temp->data == data) { cout << "Found at pos " << pos << endl; return; }
            temp = temp->next; pos++;
        } while (temp != head);
        cout << "Not Found\n";
    }

    void display() {
        if (!head) { cout << "Empty\n"; return; }
        CNode* temp = head;
        do {
            cout << temp->data << " → ";
            temp = temp->next;
        } while (temp != head);
        cout << "(back to " << head->data << ")\n";
    }

    void reverse() {
        if (!head || head->next == head) return;
        CNode* prev = NULL, *curr = head, *nextNode = NULL;
        CNode* tail = head;
        while (tail->next != head) tail = tail->next;
        do {
            nextNode = curr->next;
            curr->next = prev ? prev : head;
            prev = curr;
            curr = nextNode;
        } while (curr != head);
        head->next = prev;
        head = prev;
    }
};

// 3. Doubly Circular Linked List Implementation
class DoublyCircularLinkedList {
    DCNode* head;

public:
    DoublyCircularLinkedList() : head(NULL) {}

    void append(int data) {
        DCNode* newNode = new DCNode(data);
        if (!head) {
            head = newNode;
            head->next = head->prev = head;
            return;
        }
        DCNode* tail = head->prev;
        tail->next = newNode;
        newNode->prev = tail;
        newNode->next = head;
        head->prev = newNode;
    }

    void prepend(int data) {
        append(data);
        head = head->prev;
    }

    void insertAtPosition(int pos, int data) {
        if (pos <= 1) { prepend(data); return; }
        DCNode* temp = head;
        int count = 1;
        while (count < pos - 1 && temp->next != head) {
            temp = temp->next; count++;
        }
        DCNode* newNode = new DCNode(data);
        newNode->next = temp->next;
        newNode->prev = temp;
        temp->next->prev = newNode;
        temp->next = newNode;
    }

    void deleteNode(int data) {
        if (!head) return;
        DCNode* curr = head;
        do {
            if (curr->data == data) {
                if (curr->next == curr) { delete curr; head = NULL; return; }
                curr->prev->next = curr->next;
                curr->next->prev = curr->prev;
                if (curr == head) head = curr->next;
                delete curr;
                return;
            }
            curr = curr->next;
        } while (curr != head);
        cout << "Not Found\n";
    }

    void search(int data) {
        if (!head) return;
        DCNode* temp = head;
        int pos = 1;
        do {
            if (temp->data == data) { cout << "Found at pos " << pos << endl; return; }
            temp = temp->next; pos++;
        } while (temp != head);
        cout << "Not Found\n";
    }

    void display() {
        if (!head) { cout << "Empty\n"; return; }
        DCNode* temp = head;
        do {
            cout << temp->data << " ⇔ ";
            temp = temp->next;
        } while (temp != head);
        cout << "(back to " << head->data << ")\n";
    }

    void reverse(){
        if (!head || head->next == head) return;
        DCNode* curr = head;
        DCNode* temp = NULL;
        do{
            temp = curr->next;
            curr->next = curr->prev;
            curr->prev = temp;
            curr = temp;
        } while(curr != head);
        head = head->prev;}
};
int main() {
    cout << "Doubly Linked List Demo:\n";
    DoublyLinkedList dll;
    dll.append(10); dll.append(20); dll.append(30);
    dll.display();
    dll.prepend(5); dll.display();
    dll.insertAtPosition(3, 15); dll.display();
    dll.deleteNode(20); dll.display();
    dll.reverse(); dll.display();

    cout << "\nCircular Linked List Demo:\n";
    CircularLinkedList cll;
    cll.append(1); cll.append(2);
    cll.display();
    cll.prepend(0); cll.display();
    cll.insertAtPosition(3, 9); cll.display();
    cll.reverse(); cll.display();

    cout << "\nDoubly Circular Linked List Demo:\n";
    DoublyCircularLinkedList dcll;
    dcll.append(100); dcll.append(200); dcll.append(300);
    dcll.display();
    dcll.prepend(50); dcll.display();
    dcll.insertAtPosition(3, 150); dcll.display();
    dcll.deleteNode(200); dcll.display();
    dcll.reverse(); dcll.display();

    return 0;
}
