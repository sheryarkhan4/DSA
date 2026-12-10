#include <iostream>
using namespace std;

struct Action
{
    char type;
    string text;
};

class ActionStack
{
    Action *arr;
    int top;
    int capacity;

public:
    ActionStack(int size)
    {
        capacity = size;
        arr = new Action[capacity];
        top = -1;
    }

    ~ActionStack()
    {
        delete[] arr;
    }

    bool isEmpty() const
    {
        return top == -1;
    }

    bool isFull() const
    {
        return top == capacity - 1;
    }

    void push(Action a)
    {
        if (isFull())
            return;
        arr[++top] = a;
    }

    Action pop()
    {
        Action dummy = {'X', ""};
        if (isEmpty())
            return dummy;
        return arr[top--];
    }

    void clear()
    {
        top = -1;
    }
};

void applyAction(Action a, string *doc)
{
    if (a.type == 'I')
    {
        *doc += a.text;
    }
    else if (a.type == 'D')
    {
        int len = (int)a.text.size();
        if (len <= (int)doc->size())
            doc->erase(doc->size() - len, len);
    }
}

void applyInverse(Action a, string *doc)
{
    if (a.type == 'I')
    {
        Action inv = {'D', a.text};
        applyAction(inv, doc);
    }
    else if (a.type == 'D')
    {
        Action inv = {'I', a.text};
        applyAction(inv, doc);
    }
}

void insertText(ActionStack *undoStack, ActionStack *redoStack, string *doc)
{
    string txt;
    cout << "Enter text to insert: ";
    cin.ignore();
    getline(cin, txt);
    Action a = {'I', txt};
    applyAction(a, doc);
    undoStack->push(a);
    redoStack->clear();
    cout << "Document: \"" << *doc << "\"\n";
}

void deleteText(ActionStack *undoStack, ActionStack *redoStack, string *doc)
{
    int k;
    cout << "Enter number of characters to delete: ";
    cin >> k;
    if (k <= 0 || doc->empty())
    {
        cout << "Invalid delete operation.\n";
        return;
    }
    if (k > (int)doc->size())
        k = doc->size();
    string deleted = doc->substr(doc->size() - k);
    Action a = {'D', deleted};
    applyAction(a, doc);
    undoStack->push(a);
    redoStack->clear();
    cout << "Document: \"" << *doc << "\"\n";
}

void undo(ActionStack *undoStack, ActionStack *redoStack, string *doc)
{
    if (undoStack->isEmpty())
    {
        cout << "Nothing to undo.\n";
        return;
    }
    Action a = undoStack->pop();
    applyInverse(a, doc);
    redoStack->push(a);
    cout << "Undo -> \"" << *doc << "\"\n";
}

void redo(ActionStack *undoStack, ActionStack *redoStack, string *doc)
{
    if (redoStack->isEmpty())
    {
        cout << "Nothing to redo.\n";
        return;
    }
    Action a = redoStack->pop();
    applyAction(a, doc);
    undoStack->push(a);
    cout << "Redo -> \"" << *doc << "\"\n";
}

int main()
{
    string doc = "";
    int size;
    cout << "23P-0643" << endl;
    cout << "Enter stack capacity: ";
    cin >> size;

    ActionStack undoStack(size);
    ActionStack redoStack(size);

    int choice;
    do
    {
        cout << "\n---- Mini Text Editor ----\n";
        cout << "1. Insert Text\n";
        cout << "2. Delete Text\n";
        cout << "3. Undo\n";
        cout << "4. Redo\n";
        cout << "5. Show Document\n";
        cout << "6. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            insertText(&undoStack, &redoStack, &doc);
            break;
        case 2:
            deleteText(&undoStack, &redoStack, &doc);
            break;
        case 3:
            undo(&undoStack, &redoStack, &doc);
            break;
        case 4:
            redo(&undoStack, &redoStack, &doc);
            break;
        case 5:
            cout << "Current Document: \"" << doc << "\"\n";
            break;
        case 6:
            cout << "Exiting...\n";
            break;
        default:
            cout << "Invalid choice.\n";
        }
    } while (choice != 6);

    return 0;
}
