#include<iostream>
using namespace std;

class Node{
	public:
		int data;
		Node* next;
		Node(int pdata){
			data = pdata;
			next = NULL;}
};

class Singly{
public:
Node* head;
Node* tail;
Singly(){
	head = tail = NULL;}

void append(int value){
	Node* nw = new Node(value);
	if(head==NULL){
		head = tail = nw;
		cout<<"Data is Inserted at head"<<endl;
		return;}
		
	tail->next = nw;
	tail = nw;
	cout<<"Data is Appended"<<endl;}
	
void prepand(int value){
if(head==NULL){
		this->append(value);
		return;}
	Node* nw = new Node(value);
		nw->next = head;
		head = nw;
		cout<<"Data is Prepended"<<endl;
}
	void Display(){
		if(head==NULL){
			cout<<"List is Empty"<<endl;
			return;
		}
		Node* temp = head;
		cout<<head<<" -> ";
		while(temp != NULL){
			cout<<" [ "<<temp->data<<" | "<<temp->next <<" ] ->";
			temp= temp->next;
		}
		cout<<endl;}
	void PushAt(int pos , int value){
		if(pos < 0){
			cout<<"Invalid Position"<<endl;
			return;
		}
		if(head==NULL || pos ==0){
			this->prepand(value);
			return;}
		Node* pre = NULL;
		Node* curr = head;
		int i;
		for( i=0 ; i<pos && curr != NULL; i++){
			pre = curr;
			curr = curr->next;}
		if(i < pos){
			cout<<"Invalid Position"<<endl;
			return;
		}
		Node* nw = new Node(value);
		pre->next = nw;
		nw->next = curr;
		if(curr == NULL){
			tail = nw;
		}
		cout<<"Data is Pushed at Given Position"<<endl;}
void deleteAtFront(){
		if(head==NULL){
			cout<<"List is Empty"<<endl;
			return ;
		}
		Node* temp = head;
		head = temp->next;
		if(head == NULL) tail = NULL;
		delete temp;
		cout<<"deleted from front"<<endl;
	}
void DeleteAtend(){
		if(head==NULL){
			cout<<"List is Empty"<<endl;
			return ;
		}
		if(head->next == NULL){
			delete head;
			head = tail = NULL;
			cout<<"Data Deleted from end"<<endl;
			return;
		}
		Node* curr = head;
		Node* pre = NULL;
		while(curr->next != NULL){
			pre = curr;
			curr = curr->next;
		} 
		tail = pre;
		tail->next = NULL;
		delete curr;
		cout<<"Data Deleted from end"<<endl;
	}
	void deleteAt(int pos) {
        if (head == NULL) {
            cout << "List is empty, cannot delete" << endl;
            return;}

        if (pos < 0) {
            cout << "Invalid position (negative)" << endl;
            return;}
if (pos == 0) { 
            this->deleteAtFront();
            return;
        }
        Node* pre = NULL;
        Node* curr = head;
        int i;
        for (i = 0; i < pos && curr != NULL; i++) {
        pre = curr;
            curr = curr->next;
        }
    if (i < pos || curr == NULL) {
         cout << "Invalid position (beyond list length)" << endl;
        return;
        }
        pre->next = curr->next;
        if (curr == tail) { 
            tail = pre;
        }
        delete curr;
        cout << "Data deleted at position " << pos << endl;
    }
bool search(int val) {
        Node* temp = head;
        while (temp != NULL) {
            if (temp->data == val) {
                cout << "Found" << endl;
                return true;
            }
            temp = temp->next;
        }
        cout << "Not Found" << endl;
        return false;
    }
void updateAtPos(int pos, int newValue) {
		if (pos < 0) {
			cout << "Invalid position (negative)" << endl;
			return;}
		
		if (head == NULL) {
			cout << "List is empty, cannot update" << endl;
			return;
		}
		Node* curr = head;
		int i;
		for (i = 0; i < pos && curr != NULL; i++) {
			curr = curr->next;
		}
		if (i < pos || curr == NULL) {
			cout << "Invalid position (beyond list length)" << endl;
			return;
		}
		int oldValue = curr->data;
		curr->data = newValue;
		cout << "Updated value at position " << pos << " from " << oldValue 
			 << " to " << newValue << endl;}
void reverse(){
		if (head == NULL || head->next == NULL) {
			cout << "List is empty or has only one element, no reversal needed" << endl;
			return;
		}
			tail = head;
	Node* prev = NULL;
		Node* curr = head;
		Node* next = NULL;
		
		while (curr != NULL) {
			next = curr->next;
			curr->next = prev;
			prev = curr;
			curr = next;
		}
		
		head = prev;
		cout << "List has been reversed successfully" << endl;}
	
    ~Singly(){
		Node* curr = head;
		while(curr != NULL){
			Node* temp = curr;
			curr = curr->next;
			delete temp;
		}
		head = tail = NULL;
	}
};
int main(){
	Singly s;
	int choice;
	do {
		cout << "\nMenu:\n";
		cout << "1. Append value\n";
		cout << "2. Prepend value\n";
		cout << "3. Push at position\n";
		cout << "4. Delete at front\n";
		cout << "5. Delete at end\n";
		cout << "6. Delete at position\n";
		cout << "7. Search value\n";
		cout << "8. Display list\n";
		cout << "9. Update value at position\n";
		cout << "10. Reverse list\n";
		cout << "11. Exit\n";
		cout << "Enter your choice: ";
		cin >> choice;
		
		switch(choice) {
			case 1: {
				int val;
				cout << "Enter value to append: ";
				cin >> val;
				s.append(val);
				break;
			}
			case 2: {
				int val;
				cout << "Enter value to prepend: ";
				cin >> val;
				s.prepand(val);
				break;
			}
			case 3: {
				int pos, val;
				cout << "Enter position: ";
				cin >> pos;
				cout << "Enter value: ";
				cin >> val;
				s.PushAt(pos, val);
				break;}
			case 4: {
				s.deleteAtFront();
				break;}
			case 5: {
				s.DeleteAtend();
				break;}
			case 6: {
				int pos;
				cout << "Enter position: ";
				cin >> pos;
				s.deleteAt(pos);
				break;}
			case 7: {
				int val;
				cout << "Enter value to search: ";
				cin >> val;
				s.search(val);
				break;}
			case 8:{
				s.Display();
				break;}
			case 9: {
				int pos, newVal;
				cout << "Enter position to update: ";
				cin >> pos;
				cout << "Enter new value: ";
				cin >> newVal;
				s.updateAtPos(pos, newVal);
				break;}
			case 10: {
				s.reverse();
				break;}
			case 11: {
				cout << "Exiting...\n";
				break;}
			default: {
				cout << "Invalid choice!\n";
				break;}}
	}while(choice != 11);
	return 0;
}