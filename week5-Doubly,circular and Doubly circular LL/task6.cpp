#include <iostream>
#include <string>
using namespace std;

class Node{
public:
    string data;
    Node* prev;
    Node* next;

    Node(string val){
        data=val;
        prev=next=nullptr;
    }
};

class DoublyLinkedList{
public:
    Node* head;
    Node* tail;

    DoublyLinkedList(){
        head=tail=nullptr;
    }

    void insert(string val){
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
            if (temp->next) cout << " ⇔ ";
            temp = temp->next;
        }
        cout << " ⇔ NULL" << endl;
    }

    bool isPalindrome() {
        if (!head) return true;

        Node* left = head;
        Node* right = tail;

        while (left != right && left->prev != right) {
            if (left->data != right->data) {
                return false;
            }
            left = left->next;
            right = right->prev;
        }
        return true;
    }
};

int main(){
    DoublyLinkedList dll;
    int n;
    string val;

    cout << "Enter number of elements: ";
    cin >> n;

    cout << "Enter " << n << " integers or strings: ";
    for (int i = 0; i < n; i++) {
        cin >> val;
        dll.insert(val);
    }

    cout << "\nLinked List: " << endl;
    dll.display();

    if (dll.isPalindrome())
        cout << "Linked List is a Palindrome" << endl;
    else
        cout << "Linked List is NOT a Palindrome" << endl;

    return 0;
}
