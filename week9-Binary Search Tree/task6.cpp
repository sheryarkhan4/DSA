#include <iostream>
using namespace std;

struct Node
{
    int data;
    Node *left;
    Node *right;

    Node(int val) : data(val), left(nullptr), right(nullptr) {}
};

class BST
{
private:
    Node *root;

    Node *insertHelper(Node *node, int val)
    {
        if (node == nullptr)
            return new Node(val);

        if (val < node->data)
            node->left = insertHelper(node->left, val);
        else if (val > node->data)
            node->right = insertHelper(node->right, val);

        return node;
    }

    int countInRangeHelper(Node *node, int a, int b)
    {
        if (node == nullptr)
            return 0;

        if (node->data < a)
            return countInRangeHelper(node->right, a, b);

        if (node->data > b)
            return countInRangeHelper(node->left, a, b);

        return 1 + countInRangeHelper(node->left, a, b) + countInRangeHelper(node->right, a, b);
    }

    void displayHelper(Node *node)
    {
        if (node == nullptr)
            return;

        displayHelper(node->left);
        cout << node->data << " ";
        displayHelper(node->right);
    }

    void displayInRangeHelper(Node *node, int a, int b)
    {
        if (node == nullptr)
            return;

        if (node->data > a)
            displayInRangeHelper(node->left, a, b);

        if (node->data >= a && node->data <= b)
            cout << node->data << " ";

        if (node->data < b)
            displayInRangeHelper(node->right, a, b);
    }

public:
    BST() : root(nullptr) {}

    void insert(int val)
    {
        root = insertHelper(root, val);
    }

    int countInRange(int a, int b)
    {
        return countInRangeHelper(root, a, b);
    }

    void display()
    {
        if (root == nullptr)
        {
            cout << "Tree is empty!" << endl;
            return;
        }

        cout << "BST (Inorder): ";
        displayHelper(root);
        cout << endl;
    }

    void displayInRange(int a, int b)
    {
        if (root == nullptr)
        {
            cout << "Tree is empty!" << endl;
            return;
        }

        cout << "Nodes in range [" << a << ", " << b << "]: ";
        displayInRangeHelper(root, a, b);
        cout << endl;
    }
};

int main()
{
    BST bst;
    int choice, value, a, b;
    cout << "\n23P-0643" << endl;
    while (true)
    {
        cout << "\n=== BST Range Count ===" << endl;
        cout << "1. Insert Value" << endl;
        cout << "2. Display BST" << endl;
        cout << "3. Count Nodes in Range" << endl;
        cout << "4. Run Example (a=5, b=45)" << endl;
        cout << "5. Exit" << endl;
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            cout << "Enter value to insert: ";
            cin >> value;
            bst.insert(value);
            cout << "Value " << value << " inserted!" << endl;
            break;

        case 2:
            bst.display();
            break;

        case 3:
            cout << "Enter range [a, b]" << endl;
            cout << "Enter a: ";
            cin >> a;
            cout << "Enter b: ";
            cin >> b;

            bst.displayInRange(a, b);
            cout << "Count: " << bst.countInRange(a, b) << endl;
            break;

        case 4:
        {
            BST exampleBst;
            exampleBst.insert(5);
            exampleBst.insert(3);
            exampleBst.insert(40);
            exampleBst.insert(1);
            exampleBst.insert(10);
            exampleBst.insert(100);

            cout << "\nExample BST created:" << endl;
            exampleBst.display();

            int rangeA = 5, rangeB = 45;
            cout << "\nInput: a = " << rangeA << ", b = " << rangeB << endl;
            exampleBst.displayInRange(rangeA, rangeB);

            int count = exampleBst.countInRange(rangeA, rangeB);
            cout << "Output: " << count << endl;
            cout << "Explanation: There are " << count << " nodes in range [" << rangeA << ", " << rangeB << "]" << endl;
            break;
        }

        case 5:
            cout << "Exiting..." << endl;
            return 0;

        default:
            cout << "Invalid choice! Please try again." << endl;
        }
    }

    return 0;
}