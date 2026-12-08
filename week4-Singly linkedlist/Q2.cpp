#include<iostream>
using namespace std;

class Ticket{
public:
int ticketNumber;
	string passengerName;
	Ticket* next;
	Ticket(int tNum, string pName){
		ticketNumber = tNum;
		passengerName = pName;
	next = NULL;}
};

class TicketQueue{
public:
Ticket* head;
Ticket* tail;
	TicketQueue(){
		head = tail = NULL;
	}
	
void joinLine(int ticketNum, string name){
	Ticket* newTicket = new Ticket(ticketNum, name);
		if(head == NULL){
			head = tail = newTicket;
			cout << "Ticket #" << ticketNum << " for " << name << " added to queue (first in line)" << endl;
			return;
		}
		
		tail->next = newTicket;
		tail = newTicket;
		cout << "Ticket #" << ticketNum << " for " << name << " joined the line" << endl;
	}
	
	void joinAsVIP(int ticketNum, string name){
		if(head == NULL){
			this->joinLine(ticketNum, name);
			return;
		}
		
		Ticket* newTicket = new Ticket(ticketNum, name);
		newTicket->next = head;
		head = newTicket;
		cout << "VIP Ticket #" << ticketNum << " for " << name << " moved to front of line" << endl;
	}
	
	void takeSpecificPosition(int position, int ticketNum, string name){
		if(position < 0){
			cout << "Invalid position! Position must be 0 or greater." << endl;
			return;
		}
		
		if(head == NULL || position == 0){
			this->joinAsVIP(ticketNum, name);
			return;
		}
		
		Ticket* prev = NULL;
		Ticket* curr = head;
		int i;
		
		for(i = 0; i < position && curr != NULL; i++){
			prev = curr;
			curr = curr->next;
		}
		
		if(i < position){
			cout << "Position " << position << " is beyond current queue length. Adding to end instead." << endl;
			this->joinLine(ticketNum, name);
			return;
		}
		
		Ticket* newTicket = new Ticket(ticketNum, name);
		prev->next = newTicket;
		newTicket->next = curr;
		
		if(curr == NULL){
			tail = newTicket;
		}
		cout << "Ticket #" << ticketNum << " for " << name << " placed at position " << position << endl;}
	
	void cancelFromStart(){
		if(head == NULL){
			cout << "No tickets in queue to cancel" << endl;
		return;
		}
		Ticket* temp = head;
		cout << "Cancelled Ticket #" << temp->ticketNumber << " for " << temp->passengerName << " from front of line" << endl;
		head = temp->next;
		if(head == NULL) tail = NULL;	
		delete temp;}
	
	void cancelFromEnd(){
		if(head == NULL){
			cout << "No tickets in queue to cancel" << endl;
			return;
		}
		
		if(head->next == NULL){
			cout << "Cancelled Ticket #" << head->ticketNumber << " for " << head->passengerName << " from queue" << endl;
			delete head;
			head = tail = NULL;
			return;
		}
		
		Ticket* curr = head;
		Ticket* prev = NULL;
		
		while(curr->next != NULL){
			prev = curr;
			curr = curr->next;}
            cout << "Cancelled Ticket #" << curr->ticketNumber << " for " << curr->passengerName << " from end of line" << endl;
		tail = prev;
		tail->next = NULL;
		delete curr;
	}
	
	void cancelFromPosition(int position){
		if(head == NULL){
			cout << "No tickets in queue to cancel" << endl;
			return;}
		if(position < 0){
			cout << "Invalid position! Position must be 0 or greater." << endl;
			return;}
		if(position == 0){
			this->cancelFromStart();
			return;}
		Ticket* prev = NULL;
		Ticket* curr = head;
		int i;
		
		for(i = 0; i < position && curr != NULL; i++){
			prev = curr;
			curr = curr->next;}
		if(i < position || curr == NULL){
			cout << "Position " << position << " is beyond current queue length" << endl;
			return;}
cout << "Cancelled Ticket #" << curr->ticketNumber << " for " << curr->passengerName << " from position " << position << endl;		
		prev->next = curr->next;
		if(curr == tail){
			tail = prev;
		}
		
		delete curr;}
	
bool searchTicket(int ticketNum){
	Ticket* temp = head;
	int position = 0;
		
	while(temp != NULL){
		if(temp->ticketNumber == ticketNum){
			cout << "Ticket #" << ticketNum << " found at position " << position << " (Passenger: " << temp->passengerName << ")" << endl;
			return true;}
			temp = temp->next;
			position++;
		}
		cout << "Ticket #" << ticketNum << " not found in queue" << endl;
		return false;
	}
void displayQueue(){
	if(head == NULL){
		cout << "\n=== TICKET QUEUE STATUS ===" << endl;
		cout << "Queue is empty - No tickets in line" << endl;
		cout << "===========================" << endl;
        return;}
	cout << "\n=== CURRENT TICKET QUEUE ===" << endl;
	cout << "Position | Ticket # | Passenger Name" << endl;
	cout << "---------|----------|---------------" << endl;
		
	Ticket* temp = head;
	int position = 0;	
while(temp != NULL){
		cout << "   " << position << "     |   " << temp->ticketNumber << "    | " << temp->passengerName << endl;
		temp = temp->next;
		position++;}
		cout << "============================" << endl;
		cout << "Total tickets in queue: " << position << endl;
	}
	~TicketQueue(){
		Ticket* curr = head;
		while(curr != NULL){
			Ticket* temp = curr;
			curr = curr->next;
			delete temp;}
		head = tail = NULL;}
};

int main(){
	TicketQueue busQueue;
	int choice;
	cout << "=== BUS TERMINAL TICKET MANAGEMENT SYSTEM ===" << endl;
	cout << "Welcome to the Ticket Management System!" << endl;
	do {
		cout << "\n--- TICKET OPERATIONS MENU ---" << endl;
		cout << "1. Join the line normally" << endl;
		cout << "2. Join at front (VIP)" << endl;
		cout << "3. Take specific position in line" << endl;
		cout << "4. Cancel ticket from start" << endl;
		cout << "5. Cancel ticket from end" << endl;
		cout << "6. Cancel ticket from specific position" << endl;
		cout << "7. Search for a ticket" << endl;
		cout << "8. Display current ticket queue" << endl;
		cout << "9. Exit system" << endl;
		cout << "Enter your choice (1-9): ";
		cin >> choice;
		
		switch(choice) {
			case 1: {
				int ticketNum;
				string passengerName;
				cout << "Enter ticket number: ";
				cin >> ticketNum;
				cout << "Enter passenger name: ";
				cin.ignore();
				getline(cin, passengerName);
				busQueue.joinLine(ticketNum, passengerName);
				break;}
			case 2: {
				int ticketNum;
				string passengerName;
				cout << "Enter VIP ticket number: ";
				cin >> ticketNum;
				cout << "Enter VIP passenger name: ";
				cin.ignore();
				getline(cin, passengerName);
				busQueue.joinAsVIP(ticketNum, passengerName);
				break;}
			case 3: {
				int position, ticketNum;
				string passengerName;
				cout << "Enter desired position (0 = front): ";
				cin >> position;
				cout << "Enter ticket number: ";
				cin >> ticketNum;
				cout << "Enter passenger name: ";
				cin.ignore();
				getline(cin, passengerName);
				busQueue.takeSpecificPosition(position, ticketNum, passengerName);
				break;}
			case 4: {
				busQueue.cancelFromStart();
				break;}
			case 5: {
				busQueue.cancelFromEnd();
				break;}
			case 6: {
				int position;
				cout << "Enter position to cancel from: ";
				cin >> position;
				busQueue.cancelFromPosition(position);
				break;}
			case 7: {
				int ticketNum;
				cout << "Enter ticket number to search: ";
				cin >> ticketNum;
				busQueue.searchTicket(ticketNum);
				break;}
			case 8: {
				busQueue.displayQueue();
				break;}
			case 9: {
				cout << "\nThank you for using the Bus Terminal Ticket Management System!" << endl;
				cout << "Exiting system..." << endl;
				break;}
			default: {
				cout << "Invalid choice! Please enter a number between 1 and 9." << endl;
				break;
			}
		}
	} while(choice != 9);
	
	return 0;
}