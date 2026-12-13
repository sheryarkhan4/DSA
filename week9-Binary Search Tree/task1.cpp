#include <iostream>
using namespace std;

struct Node
{
    int data;
    Node *left;
    Node *right;

    Node(int value)
    {
        data = value;
        left = right = nullptr;
    }
};

Node *insertNode(Node *root, int value)
{
    if (root == nullptr)
        return new Node(value);

    if (value < root->data)
        root->left = insertNode(root->left, value);
    else if (value > root->data)
        root->right = insertNode(root->right, value);

    return root;
}

bool searchNode(Node *root, int value)
{
    if (root == nullptr)
        return false;

    if (root->data == value)
        return true;

    if (value < root->data)
        return searchNode(root->left, value);
    else
        return searchNode(root->right, value);
}

Node *findMin(Node *root)
{
    while (root && root->left != nullptr)
        root = root->left;
    return root;
}

Node *deleteNode(Node *root, int value)
{
    if (root == nullptr)
        return root;

    if (value < root->data)
        root->left = deleteNode(root->left, value);
    else if (value > root->data)
        root->right = deleteNode(root->right, value);
    else
    {
        if (root->left == nullptr && root->right == nullptr)
        {
            delete root;
            return nullptr;
        }
        else if (root->left == nullptr)
        {
            Node *temp = root->right;
            delete root;
            return temp;
        }
        else if (root->right == nullptr)
        {
            Node *temp = root->left;
            delete root;
            return temp;
        }

        Node *temp = findMin(root->right);
        root->data = temp->data;
        root->right = deleteNode(root->right, temp->data);
    }
    return root;
}

void inorder(Node *root)
{
    if (root != nullptr)
    {
        inorder(root->left);
        cout << root->data << " ";
        inorder(root->right);
    }
}

void preorder(Node *root)
{
    if (root != nullptr)
    {
        cout << root->data << " ";
        preorder(root->left);
        preorder(root->right);
    }
}

void postorder(Node *root)
{
    if (root != nullptr)
    {
        postorder(root->left);
        postorder(root->right);
        cout << root->data << " ";
    }
}

int main()
{
    Node *root = nullptr;
    int choice, value;

    while (true)
    {
        cout << "\n23P-0643" << endl;
        cout << "\n--- Binary Search Tree Operations ---\n";
        cout << "1. Insert\n2. Delete\n3. Search\n4. Inorder Traversal\n";
        cout << "5. Preorder Traversal\n6. Postorder Traversal\n7. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            cout << "Enter value to insert: ";
            cin >> value;
            root = insertNode(root, value);
            break;
        case 2:
            cout << "Enter value to delete: ";
            cin >> value;
            root = deleteNode(root, value);
            break;
        case 3:
            cout << "Enter value to search: ";
            cin >> value;
            if (searchNode(root, value))
                cout << "Value found in BST.\n";
            else
                cout << "Value NOT found.\n";
            break;
        case 4:
            cout << "Inorder traversal: ";
            inorder(root);
            cout << endl;
            break;
        case 5:
            cout << "Preorder traversal: ";
            preorder(root);
            cout << endl;
            break;
        case 6:
            cout << "Postorder traversal: ";
            postorder(root);
            cout << endl;
            break;
        case 7:
            return 0;
        default:
            cout << "Invalid choice!\n";
        }
    }
}
