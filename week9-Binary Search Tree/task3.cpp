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
public:
    Node *root;

    BST() : root(nullptr) {}

    bool isBSTUtil(Node *node, long long minVal, long long maxVal)
    {
        if (node == nullptr)
            return true;

        if (node->data <= minVal || node->data >= maxVal)
            return false;

        return isBSTUtil(node->left, minVal, node->data) &&
               isBSTUtil(node->right, node->data, maxVal);
    }

    bool isBST()
    {
        return isBSTUtil(root, -9223372036854775807LL - 1, 9223372036854775807LL);
    }
};

int main()
{
    BST bst1;
    bst1.root = new Node(2002);
    bst1.root->left = new Node(2001);
    bst1.root->right = new Node(2003);
    bst1.root->right->right = new Node(2006);
    cout << "23P-0643" << endl;
    cout << "Tree 1 (2002, 2001, 2003, 2006): ";
    if (bst1.isBST())
        cout << "IS a Binary Search Tree" << endl;
    else
        cout << "IS NOT a Binary Search Tree" << endl;

    BST bst2;
    bst2.root = new Node(10);
    bst2.root->left = new Node(5);
    bst2.root->right = new Node(20);
    bst2.root->right->left = new Node(9);
    bst2.root->right->right = new Node(25);

    cout << "Tree 2 (10, 5, 20, 9, 25): ";
    if (bst2.isBST())
        cout << "IS a Binary Search Tree" << endl;
    else
        cout << "IS NOT a Binary Search Tree" << endl;

    BST bst3;
    bst3.root = new Node(10);
    bst3.root->left = new Node(5);
    bst3.root->right = new Node(20);
    bst3.root->right->left = new Node(25);
    bst3.root->right->right = new Node(30);

    cout << "Tree 3 (from code): ";
    if (bst3.isBST())
        cout << "IS a Binary Search Tree" << endl;
    else
        cout << "IS NOT a Binary Search Tree" << endl;

    return 0;
}