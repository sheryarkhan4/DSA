#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* prev;
    Node* next;
    Node(int val) : data(val), prev(NULL), next(NULL){}
};

void insertEnd(Node*& head, int val){
    Node* newNode = new Node(val);
    if(!head){
        head = newNode;
        head->next = head;
        head->prev = head;
        return;
    }
    Node* tail=head->prev;
    tail->next = newNode;
    newNode->prev = tail;
    newNode->next = head;
    head->prev = newNode;
}

void printList(Node* head){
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

Node* concatenate(Node* headL, Node* headM) {
    if (!headL) return headM;
    if (!headM) return headL;

    Node* tailL = headL->prev;
    Node* tailM = headM->prev;

    // Join L and M
    tailL->next = headM;
    headM->prev = tailL;

    tailM->next = headL;
    headL->prev = tailM;

    return headL;
}

void rearrangeList(Node*& head) {
    if (!head || head->next == head) return;

    Node* altHead = NULL; 
    Node* curr = head->next; 
    bool take = true;

    while (curr != head) {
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
    Node* L = NULL;
    Node* M = NULL;

    int n1, n2, val;

    cout << "Enter number of elements in List L: ";
    cin >> n1;
    cout << "Enter elements of List L: ";
    for (int i = 0; i < n1; i++) {
        cin >> val;
        insertEnd(L, val);
    }

    cout << "Enter number of elements in List M: ";
    cin >> n2;
    cout << "Enter elements of List M: ";
    for (int i = 0; i < n2; i++) {
        cin >> val;
        insertEnd(M, val);
    }

    cout << "\nList L: "; printList(L);
    cout << "List M: "; printList(M);

    Node* finalList = concatenate(L, M);
    cout << "After Concatenation: "; printList(finalList);

    cout << "\nNow testing rearrangement operation...\n";
    int n3;
    Node* example = NULL;
    cout << "Enter number of elements in example list: ";
    cin >> n3;
    cout << "Enter elements: ";
    for (int i = 0; i < n3; i++) {
        cin >> val;
        insertEnd(example, val);
    }

    cout << "\nOriginal List:\n";
    printList(example);

    rearrangeList(example);

    cout << "After Rearrangement:\n";
    printList(example);

    return 0;
}
