#include <iostream>
using namespace std;

struct Node
{
    string key;
    Node *next;
    Node(string k)
    {
        key = k;
        next = nullptr;
    }
};

class Dictionary
{
private:
    Node *table[100]; // 100 buckets

    int hashFunction(const string &word)
    {
        int sum = 0;
        for (int i = 0; i < word.length(); i++)
            sum += (int)word[i];
        return sum % 100;
    }

public:
    Dictionary()
    {
        for (int i = 0; i < 100; i++)
            table[i] = nullptr;
    }

    // a) Add_Record()
    void Add_Record(const string &word)
    {
        int index = hashFunction(word);

        Node *newNode = new Node(word);
        newNode->next = table[index];
        table[index] = newNode;
    }

    // b) Word_Search()
    void Word_Search(const string &word)
    {
        int index = hashFunction(word);
        Node *curr = table[index];

        while (curr != nullptr)
        {
            if (curr->key == word)
            {
                cout << "search key " << word << ": FOUND" << endl;
                return;
            }
            curr = curr->next;
        }
        cout << "Error: key " << word << " not found!" << endl;
    }

    // Delete a word
    void Delete_Record(const string &word)
    {
        int index = hashFunction(word);
        Node *curr = table[index];
        Node *prev = nullptr;

        while (curr != nullptr)
        {
            if (curr->key == word)
            {
                if (prev == nullptr)
                    table[index] = curr->next;
                else
                    prev->next = curr->next;

                delete curr;
                cout << "key " << word << " deleted successfully !" << endl;
                return;
            }
            prev = curr;
            curr = curr->next;
        }

        cout << "Error: key " << word << " not found!" << endl;
    }

    // c) Print_Dictionary()
    void Print_Dictionary()
    {
        for (int i = 0; i < 100; i++)
        {
            if (table[i] != nullptr)
            {
                cout << "index " << i << ": (";
                Node *curr = table[i];

                while (curr != nullptr)
                {
                    cout << curr->key;
                    if (curr->next != nullptr)
                        cout << ", ";
                    curr = curr->next;
                }

                cout << ")" << endl;
            }
        }
    }
};

int main()
{
    Dictionary dict;
    cout << "\nsheryar khan 23P-0643" << endl;
    // used same example
    dict.Add_Record("AB");
    dict.Add_Record("FASTNU");
    dict.Add_Record("CD");
    dict.Add_Record("CS");

    dict.Word_Search("AB");

    dict.Delete_Record("EF");

    dict.Print_Dictionary();

    return 0;
}
