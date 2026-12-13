#include <iostream>
using namespace std;

struct Node
{
    int data;
    Node *next;

    Node(int val) : data(val), next(nullptr) {}
};

Node *insertAtEnd(Node *head, int value)
{
    if (head == nullptr)
    {
        return new Node(value);
    }

    head->next = insertAtEnd(head->next, value);
    return head;
}

void displayReverse(Node *head)
{
    if (head == nullptr)
    {
        return;
    }

    displayReverse(head->next);
    cout << head->data << " ";
}

void displayList(Node *head)
{
    if (head == nullptr)
    {
        cout << "List is empty" << endl;
        return;
    }

    Node *temp = head;
    while (temp != nullptr)
    {
        cout << temp->data << " ";
        temp = temp->next;
    }
    cout << endl;
}

void guessingGame(int secretNumber, int player, int minRange, int maxRange)
{
    cout << "\nPlayer " << player << "'s turn!" << endl;
    cout << "Guess a number between " << minRange << " and " << maxRange << ": ";

    int guess;
    cin >> guess;

    if (guess == secretNumber)
    {
        cout << "Congratulations! Player " << player << " wins! The number was " << secretNumber << endl;
        return;
    }

    if (guess < secretNumber)
    {
        cout << "Too low!" << endl;
        guessingGame(secretNumber, (player == 1) ? 2 : 1, guess + 1, maxRange);
    }
    else
    {
        cout << "Too high!" << endl;
        guessingGame(secretNumber, (player == 1) ? 2 : 1, minRange, guess - 1);
    }
}

void startGame()
{
    int secretNumber;

    cout << "=== Number Guessing Game ===" << endl;
    cout << "Player 1, please set a secret number between 1 and 100: ";
    cin >> secretNumber;

    for (int i = 0; i < 50; i++)
    {
        cout << endl;
    }

    cout << "Secret number has been set!" << endl;
    cout << "Two players will take turns guessing the number." << endl;

    guessingGame(secretNumber, 2, 1, 100);
}

int main()
{
    cout << endl;
    cout << "23P-0643" << endl;
    cout << "=== TASK-1: Insert at End and Display in Reverse ===" << endl;
    Node *head = nullptr;

    // Insert elements
    head = insertAtEnd(head, 10);
    head = insertAtEnd(head, 20);
    head = insertAtEnd(head, 30);
    head = insertAtEnd(head, 40);
    head = insertAtEnd(head, 50);

    cout << "Original List: ";
    displayList(head);

    cout << "List in Reverse: ";
    displayReverse(head);
    cout << endl
         << endl;

    // Task-2 Demo
    cout << "=== TASK-2: Number Guessing Game ===" << endl;
    startGame();

    // Clean up memory
    while (head != nullptr)
    {
        Node *temp = head;
        head = head->next;
        delete temp;
    }

    return 0;
}