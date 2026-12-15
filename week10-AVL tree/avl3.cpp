#include <iostream>
using namespace std;

struct Node
{
    int data;
    Node *left;
    Node *right;
    int height;

    Node(int value)
    {
        data = value;
        left = nullptr;
        right = nullptr;
        height = 1;
    }
};

class AVLTree
{
private:
    Node *root;

    int max(int a, int b)
    {
        if (a > b)
        {
            return a;
        }
        else
        {
            return b;
        }
    }

    int getHeight(Node *node)
    {
        if (node == nullptr)
        {
            return 0;
        }
        else
        {
            return node->height;
        }
    }

    int getBalance(Node *node)
    {
        if (node == nullptr)
        {
            return 0;
        }
        else
        {
            return getHeight(node->left) - getHeight(node->right);
        }
    }

    void updateHeight(Node *node)
    {
        if (node != nullptr)
        {
            node->height = 1 + max(getHeight(node->left), getHeight(node->right));
        }
    }

    Node *leftRotate(Node *x)
    {
        Node *y = x->right;
        Node *T2 = y->left;

        y->left = x;
        x->right = T2;

        updateHeight(x);
        updateHeight(y);

        return y;
    }

    Node *rightRotate(Node *y)
    {
        Node *x = y->left;
        Node *T2 = x->right;

        x->right = y;
        y->left = T2;

        updateHeight(y);
        updateHeight(x);

        return x;
    }

    Node *insert(Node *node, int value)
    {
        if (node == nullptr)
        {
            return new Node(value);
        }

        if (value < node->data)
        {
            node->left = insert(node->left, value);
        }
        else if (value > node->data)
        {
            node->right = insert(node->right, value);
        }
        else
        {
            return node;
        }

        updateHeight(node);

        int balance = getBalance(node);

        if (balance > 1 && value < node->left->data)
        {
            return rightRotate(node);
        }

        if (balance < -1 && value > node->right->data)
        {
            return leftRotate(node);
        }

        if (balance > 1 && value > node->left->data)
        {
            node->left = leftRotate(node->left);
            return rightRotate(node);
        }

        if (balance < -1 && value < node->right->data)
        {
            node->right = rightRotate(node->right);
            return leftRotate(node);
        }

        return node;
    }

    void inorder(Node *node)
    {
        if (node != nullptr)
        {
            inorder(node->left);
            cout << node->data << " ";
            inorder(node->right);
        }
    }

    void displayBalanceFactors(Node *node)
    {
        if (node != nullptr)
        {
            displayBalanceFactors(node->left);
            cout << "Node " << node->data << ": Balance Factor = " << getBalance(node) << endl;
            displayBalanceFactors(node->right);
        }
    }

public:
    AVLTree()
    {
        root = nullptr;
    }

    void insert(int value)
    {
        root = insert(root, value);
    }

    void display()
    {
        inorder(root);
        cout << endl;
    }

    void showBalanceFactors()
    {
        displayBalanceFactors(root);
    }

    int getTreeHeight()
    {
        return getHeight(root);
    }
};

int main()
{
    cout << "\n23P-0643" << endl;
    AVLTree tree;
    int elements[] = {10, 5, 15, 3, 7};

    cout << "Building tree with nodes: 10, 5, 15, 3, 7" << endl;
    for (int i = 0; i < 5; i++)
    {
        tree.insert(elements[i]);
    }

    cout << "\nStep 1: Insert value 12" << endl;
    tree.insert(12);
    cout << "Inorder: ";
    tree.display();

    cout << "\nStep 2: Balance factor for each node" << endl;
    tree.showBalanceFactors();

    cout << "\nStep 3: Tree height" << endl;
    cout << "Height: " << tree.getTreeHeight() << endl;

    cout << "\nStep 5: Final balanced AVL tree" << endl;
    cout << "Inorder: ";
    tree.display();

    return 0;
}