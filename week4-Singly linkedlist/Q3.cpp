#include <iostream>
using namespace std;

struct Node {
    int token;
    Node* next;
    Node(int t) : token(t), next(nullptr) {}
};

class CanteenQueue {
private:
    Node* head;
    int size;

public:
    CanteenQueue() : head(nullptr), size(0) {}
    
    ~CanteenQueue() {
        while (head) {
            Node* temp = head;
            head = head->next;
            delete temp;
        }
    }
    
    // 1. Join normally (at end)
    void joinNormal(int token) {
        Node* newNode = new Node(token);
        if (!head) {
            head = newNode;
        } else {
            Node* curr = head;
            while (curr->next) curr = curr->next;
            curr->next = newNode;
        }
        size++;
        cout << "Token " << token << " added at position " << size-1 << endl; // Fixed: now shows correct position
    }
    
    // 2. Join at front (priority)
    void joinPriority(int token) {
        Node* newNode = new Node(token);
        newNode->next = head;
        head = newNode;
        size++;
        cout << "Priority token " << token << " added at front" << endl;
    }
    
    // 3. Join at specific position
    void joinAtPosition(int token, int pos) {
        if (pos < 0 || pos > size) {
            cout << "Invalid position" << endl;
            return;
        }
        if (pos == 0) {
            joinPriority(token);
            return; // Fixed: avoid double size increment
        }
        
        Node* newNode = new Node(token);
        Node* curr = head;
        for (int i = 0; i < pos-1; i++) curr = curr->next;
        newNode->next = curr->next;
        curr->next = newNode;
        size++;
        cout << "Token " << token << " inserted at position " << pos << endl;
    }
    
    // 4. Update token at position
    void updateToken(int pos, int newToken) {
        if (pos < 0 || pos >= size) {
            cout << "Invalid position" << endl;
            return;
        }
        Node* curr = head;
        for (int i = 0; i < pos; i++) curr = curr->next;
        int old = curr->token;
        curr->token = newToken;
        cout << "Updated position " << pos << " from " << old << " to " << newToken << endl;
    }
    
    // 5. Cancel operations
    void cancelFromStart() {
        if (!head) {
            cout << "Queue empty" << endl;
            return;
        }
        Node* temp = head;
        cout << "Cancelled token " << head->token << " from start" << endl;
        head = head->next;
        delete temp;
        size--;
    }
    
    void cancelFromEnd() {
        if (!head) {
            cout << "Queue empty" << endl;
            return;
        }
        if (!head->next) {
            cout << "Cancelled token " << head->token << " from end" << endl;
            delete head;
            head = nullptr;
            size--;
            return;
        }
        Node* curr = head;
        while (curr->next->next) curr = curr->next;
        cout << "Cancelled token " << curr->next->token << " from end" << endl;
        delete curr->next;
        curr->next = nullptr;
        size--;
    }
    
    void cancelFromPosition(int pos) {
        if (pos < 0 || pos >= size) {
            cout << "Invalid position" << endl;
            return;
        }
        if (pos == 0) {
            cancelFromStart();
            return;
        }
        Node* curr = head;
        for (int i = 0; i < pos-1; i++) curr = curr->next;
        Node* toDelete = curr->next;
        cout << "Cancelled token " << toDelete->token << " from position " << pos << endl;
        curr->next = toDelete->next;
        delete toDelete;
        size--;
    }
    
    // 6. Search
    void searchToken(int token) {
        Node* curr = head;
        for (int i = 0; i < size; i++) {
            if (curr->token == token) {
                cout << "Token " << token << " found at position " << i << endl;
                return;
            }
            curr = curr->next;
        }
        cout << "Token " << token << " not found" << endl;
    }
    
    // 7. Display
    void displayQueue() {
        cout << "\n--- Queue Status ---" << endl;
        if (!head) {
            cout << "Queue is empty" << endl;
            return;
        }
        cout << "Size: " << size << endl;
        Node* curr = head;
        for (int i = 0; i < size; i++) {
            cout << "Pos " << i << ": Token " << curr->token << endl;
            curr = curr->next;
        }
        cout << "-------------------" << endl;
    }

    // 8. Reverse queue - Fixed formatting
    void reverseQueue() {
        if (size < 2) {
            cout << "Nothing to reverse" << endl;
            return;
        }
        Node* prev = nullptr;
        Node* curr = head;
        while (curr) {
            Node* next = curr->next;
            curr->next = prev;
            prev = curr;
            curr = next;
        }
        head = prev;
        cout << "Queue reversed" << endl;
    }
    
    int getSize() { return size; }
};

int main() {
    CanteenQueue queue;
    int choice;
    cout << "=== Canteen Queue Management ===" << endl;
    
    while (true) {
        cout << "\n1.Join Normal \n2.Join Priority \n3.Join@Pos\n 4.Update\n 5.Cancel\n 6.Search \n7.Display\n8.Reverse \n9.Exit" << endl;
        cout << "Choice: ";
        cin >> choice;
        
        switch (choice) {
            case 1: {
                int token;
                cout << "Token: ";
                cin >> token;
                queue.joinNormal(token);
                break;
            }
            case 2: {
                int token;
                cout << "Priority token: ";
                cin >> token;
                queue.joinPriority(token);
                break;
            }
            case 3: {
                int token, pos;
                cout << "Token: ";
                cin >> token;
                cout << "Position (0-" << queue.getSize() << "): ";
                cin >> pos;
                queue.joinAtPosition(token, pos);
                break;
            }
            case 4: {
                int pos, token;
                cout << "Position (0-" << queue.getSize()-1 << "): ";
                cin >> pos;
                cout << "New token: ";
                cin >> token;
                queue.updateToken(pos, token);
                break;
            }
            case 5: {
                cout << "Cancel: (s)tart, (e)nd, (p)osition? ";
                char sub;
                cin >> sub;
                if (sub == 's') queue.cancelFromStart();
                else if (sub == 'e') queue.cancelFromEnd();
                else if (sub == 'p') {
                    int pos;
                    cout << "Position: ";
                    cin >> pos;
                    queue.cancelFromPosition(pos);
                }
                break;
            }
            case 6: {
                int token;
                cout << "Search token: ";
                cin >> token;
                queue.searchToken(token);
                break;
            }
            case 7:
                queue.displayQueue();
                break;
            case 8:
                queue.reverseQueue();
                break;
            case 9:
                cout << "Goodbye!" << endl;
                return 0;
            default:
                cout << "Invalid choice" << endl;
        }
    }
}