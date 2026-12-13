#include <iostream>
using namespace std;

struct Node
{
    int data;
    Node *left;
    Node *right;

    Node(int val) : data(val), left(nullptr), right(nullptr) {}
};

Node *insertNode(Node *root, int val)
{
    if (!root)
        return new Node(val);
    if (val < root->data)
        root->left = insertNode(root->left, val);
    else if (val > root->data)
        root->right = insertNode(root->right, val);
    return root;
}

bool searchValue(Node *root, int val)
{
    if (!root)
        return false;
    if (root->data == val)
        return true;
    else if (val < root->data)
        return searchValue(root->left, val);
    else
        return searchValue(root->right, val);
}

void inorder(Node *root)
{
    if (!root)
        return;
    inorder(root->left);
    cout << root->data << " ";
    inorder(root->right);
}

int main()
{
    Node *root = nullptr;

    root = insertNode(root, 50);
    root = insertNode(root, 30);
    root = insertNode(root, 70);
    root = insertNode(root, 20);
    root = insertNode(root, 40);
    root = insertNode(root, 60);
    root = insertNode(root, 80);

    int value;
    cout << "23P-0643" << endl;
    cout << "Enter value to search: ";
    cin >> value;

    if (searchValue(root, value))
    {
        cout << "Value exists in the tree.\n";
    }
    else
    {
        cout << "Value not found. Inserting...\n";
        root = insertNode(root, value);
    }

    cout << "Updated tree (Inorder traversal): ";
    inorder(root);
    cout << endl;

    return 0;
}
