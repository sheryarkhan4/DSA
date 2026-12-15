#include <iostream>
using namespace std;

struct Node
{
    int key;
    Node *left;
    Node *right;
    Node(int k) : key(k), left(nullptr), right(nullptr) {}
};

// Right Rotation
Node *rightRotate(Node *y)
{
    Node *x = y->left;
    Node *t2 = x->right;

    x->right = y;
    y->left = t2;

    return x;
}

Node *convertBST_A(Node *root)
{

    root = rightRotate(root);
    return root;
}

Node *convertBST_B(Node *root)
{
    return root;
}

void inorder(Node *root)
{
    if (!root)
        return;
    inorder(root->left);
    cout << root->key << " ";
    inorder(root->right);
}

int main()
{
    cout << "\n23P-0643" << endl;
    Node *A = new Node(10);
    A->left = new Node(6);
    A->left->left = new Node(4);
    A->left->right = new Node(8);

    cout << "Original BST A (inorder): ";
    inorder(A);
    cout << endl;

    Node *AVL_A = convertBST_A(A);

    cout << "AVL Tree A (inorder): ";
    inorder(AVL_A);
    cout << endl;

    // ------- Build BST B from the given diagram -------
    Node *B = new Node(10);
    B->right = new Node(16);
    B->right->left = new Node(12);
    B->right->right = new Node(18);

    cout << "Original BST B (inorder): ";
    inorder(B);
    cout << endl;

    Node *AVL_B = convertBST_B(B);

    cout << "AVL Tree B (inorder): ";
    inorder(AVL_B);
    cout << endl;

    return 0;
}
