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

    int countNodes(Node *node)
    {
        if (node == nullptr)
            return 0;
        return 1 + countNodes(node->left) + countNodes(node->right);
    }

    void inorderHelper(Node *node, int arr[], int &index)
    {
        if (node == nullptr)
            return;

        inorderHelper(node->left, arr, index);
        arr[index++] = node->data;
        inorderHelper(node->right, arr, index);
    }

    void displayHelper(Node *node)
    {
        if (node == nullptr)
            return;

        displayHelper(node->left);
        cout << node->data << " ";
        displayHelper(node->right);
    }

public:
    BST() : root(nullptr) {}

    void insert(int val)
    {
        root = insertHelper(root, val);
    }

    double findMedian()
    {
        if (root == nullptr)
        {
            cout << "Tree is empty!" << endl;
            return -1;
        }

        int n = countNodes(root);
        int *arr = new int[n];
        int index = 0;

        inorderHelper(root, arr, index);

        double median;

        if (n % 2 == 0)
        {
            int mid1 = arr[n / 2 - 1];
            int mid2 = arr[n / 2];
            median = (mid1 + mid2) / 2.0;
        }
        else
        {
            median = arr[n / 2];
        }

        delete[] arr;
        return median;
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

    int getCount()
    {
        return countNodes(root);
    }
};

int main()
{
    BST bst;
    int choice, value;
    cout << "\n23P-0643" << endl;
    while (true)
    {

        cout << "\n=== BST Median Finder ===" << endl;
        cout << "1. Insert Value" << endl;
        cout << "2. Display BST" << endl;
        cout << "3. Find Median" << endl;
        cout << "4. Exit" << endl;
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
            cout << "Total nodes: " << bst.getCount() << endl;
            break;

        case 3:
        {
            int n = bst.getCount();
            double median = bst.findMedian();

            if (median != -1)
            {
                cout << "Total nodes: " << n << endl;

                if (n % 2 == 0)
                {
                    cout << "Number of nodes is EVEN" << endl;
                    cout << "Median = (n/2)th + (n/2 + 1)th element / 2" << endl;
                }
                else
                {
                    cout << "Number of nodes is ODD" << endl;
                    cout << "Median = (n+1)/2)th element" << endl;
                }

                cout << "Median = " << median << endl;
            }
            break;
        }
        case 4:
            cout << "Exiting..." << endl;
            return 0;
        default:
            cout << "Invalid choice! Please try again." << endl;
        }
    }
    return 0;
}