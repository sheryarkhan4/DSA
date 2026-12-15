#include <iostream>
using namespace std;

class Node
{
public:
    int key;
    Node *left;
    Node *right;
    int height;

    Node(int k) : key(k), left(nullptr), right(nullptr), height(1) {}
};

class AVLTree
{
private:
    Node *root;

    int getHeight(Node *node)
    {
        return node ? node->height : 0;
    }

    int getBalance(Node *node)
    {
        return node ? getHeight(node->left) - getHeight(node->right) : 0;
    }

    void updateHeight(Node *node)
    {
        if (node)
        {
            node->height = 1 + max(getHeight(node->left), getHeight(node->right));
        }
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

    Node *insert(Node *node, int key)
    {
        if (!node)
            return new Node(key);

        if (key < node->key)
            node->left = insert(node->left, key);
        else if (key > node->key)
            node->right = insert(node->right, key);
        else
            return node;

        updateHeight(node);

        int balance = getBalance(node);

        // Left Left Case
        if (balance > 1 && key < node->left->key)
            return rightRotate(node);

        // Right Right Case
        if (balance < -1 && key > node->right->key)
            return leftRotate(node);

        // Left Right Case
        if (balance > 1 && key > node->left->key)
        {
            node->left = leftRotate(node->left);
            return rightRotate(node);
        }

        // Right Left Case
        if (balance < -1 && key < node->right->key)
        {
            node->right = rightRotate(node->right);
            return leftRotate(node);
        }

        return node;
    }

    void kthSmallestUtil(Node *node, int &k, int &result)
    {
        if (!node || k <= 0)
            return;

        kthSmallestUtil(node->left, k, result);

        k--;
        if (k == 0)
        {
            result = node->key;
            return;
        }

        kthSmallestUtil(node->right, k, result);
    }

    void kthLargestUtil(Node *node, int &k, int &result)
    {
        if (!node || k <= 0)
            return;

        kthLargestUtil(node->right, k, result);

        k--;
        if (k == 0)
        {
            result = node->key;
            return;
        }

        kthLargestUtil(node->left, k, result);
    }

    void printLeftSide(Node *node, int level, int &maxLevel)
    {
        if (!node)
            return;

        if (maxLevel < level)
        {
            cout << node->key << " ";
            maxLevel = level;
        }

        printLeftSide(node->left, level + 1, maxLevel);
        printLeftSide(node->right, level + 1, maxLevel);
    }

    void printRightSide(Node *node, int level, int &maxLevel)
    {
        if (!node)
            return;

        if (maxLevel < level)
        {
            cout << node->key << " ";
            maxLevel = level;
        }

        printRightSide(node->right, level + 1, maxLevel);
        printRightSide(node->left, level + 1, maxLevel);
    }

public:
    AVLTree() : root(nullptr) {}

    void insert(int key)
    {
        root = insert(root, key);
    }

    int kthSmallest(int k)
    {
        int result = -1;
        int kCopy = k;
        kthSmallestUtil(root, kCopy, result);

        if (result == -1)
        {
            cout << "Invalid k value!" << endl;
        }

        return result;
    }

    int kthLargest(int k)
    {
        int result = -1;
        int kCopy = k;
        kthLargestUtil(root, kCopy, result);

        if (result == -1)
        {
            cout << "Invalid k value!" << endl;
        }

        return result;
    }

    void printLeftSideView()
    {
        cout << "Left side view: ";
        int maxLevel = 0;
        printLeftSide(root, 1, maxLevel);
        cout << endl;
    }

    void printRightSideView()
    {
        cout << "Right side view: ";
        int maxLevel = 0;
        printRightSide(root, 1, maxLevel);
        cout << endl;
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

    // Insert elements
    tree.insert(50);
    tree.insert(30);
    tree.insert(70);
    tree.insert(20);
    tree.insert(40);
    tree.insert(60);
    tree.insert(80);
    tree.insert(10);
    tree.insert(25);

    cout << "AVL Tree created with elements: 50, 30, 70, 20, 40, 60, 80, 10, 25" << endl;
    cout << "Height of tree starting from root: " << tree.getTreeHeight() << endl
         << endl;

    // Find kth smallest
    int k = 3;
    int result = tree.kthSmallest(k);
    if (result != -1)
        cout << k << "rd smallest element: " << result << endl;

    // Find kth largest
    k = 2;
    result = tree.kthLargest(k);
    if (result != -1)
        cout << k << "nd largest element: " << result << endl
             << endl;

    tree.printLeftSideView();
    tree.printRightSideView();

    return 0;
}