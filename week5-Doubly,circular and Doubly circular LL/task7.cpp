#include <iostream>
#include <string>
using namespace std;

struct Node {
string song;
    Node* prev;
    Node* next;

    Node(string s){
        song=s;
        prev=NULL;
        next=NULL;}
};

class Playlist{
private:
    Node* head;
    Node* tail;

public:
    Playlist() {
        head = NULL;
        tail = NULL;
    }
    void addSongEnd(string song) {
        Node* newNode = new Node(song);
        if(!head) {
            head = tail = newNode;
            return;
        }
        tail->next = newNode;
        newNode->prev = tail;
        tail = newNode;
    }

    void addSongBegin(string song) {
        Node* newNode = new Node(song);
        if (!head) {
            head = tail = newNode;
            return;
        }
        newNode->next = head;
        head->prev = newNode;
        head = newNode;
    }

    // 3. Insert a song at a given position
    void insertSongAt(string song, int pos) {
        if (pos <= 0) {
            cout << "Invalid position!" << endl;
            return;
        }
        if (pos == 1) {
            addSongBegin(song);
            return;
        }

        Node* newNode=new Node(song);
        Node* temp=head;
        int count=1;

        while(temp && count < pos - 1) {
            temp=temp->next;
            count++;
        }
        if (!temp){
            cout<<"Position out of range! Adding at the end."<<endl;
            addSongEnd(song);
        return;
        }

        newNode->next = temp->next;
        if (temp->next) temp->next->prev = newNode;
        temp->next = newNode;
        newNode->prev = temp;

        if (!newNode->next) tail = newNode; // update tail if added at end
    }

    void deleteSong(string song){
        Node* temp = head;

        while(temp && temp->song != song) {
            temp = temp->next;
        }
        if (!temp){
            cout << "Song not found in playlist!" << endl;
            return;
    }
        if (temp == head) head = temp->next;
        if (temp == tail) tail = temp->prev;
        if (temp->prev) temp->prev->next = temp->next;
        if (temp->next) temp->next->prev = temp->prev;

        delete temp;
        cout << "Song \"" << song << "\" deleted successfully!" << endl;
    }

    void displayForward() {
        Node* temp = head;
        cout << "Playlist (Forward): ";
        while (temp) {
            cout << temp->song;
            if (temp->next) cout << " ⇔ ";
            temp = temp->next;
        }
        cout << " ⇔ NULL" << endl;
    }

    void displayBackward() {
        Node* temp = tail;
        cout << "Playlist (Backward): ";
        while (temp) {
            cout << temp->song;
            if (temp->prev) cout << " ⇔ ";
            temp = temp->prev;
        }
        cout << " ⇔ NULL" << endl;
    }
};

int main() {
    Playlist playlist;

    playlist.addSongEnd("SongA");
    playlist.addSongEnd("SongB");
    playlist.addSongEnd("SongC");

    playlist.displayForward();

    playlist.addSongEnd("SongD");
    playlist.displayForward();

    playlist.addSongBegin("SongX");
    playlist.displayForward();

    playlist.insertSongAt("SongY", 3);
    playlist.displayForward();

    // Delete Song
    playlist.deleteSong("SongB");
    playlist.displayForward();

    // Display backward
    playlist.displayBackward();

    return 0;
}
