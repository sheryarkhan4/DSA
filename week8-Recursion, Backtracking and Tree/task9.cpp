#include <iostream>
using namespace std;

struct Node
{
    int data;
    Node *left;
    Node *right;
};

Node *newNode(int value)
{
    Node *node = new Node;
    node->data = value;
    node->left = node->right = nullptr;
    return node;
}

void postorder(Node *root)
{
    if (root == nullptr)
        return;

    // Step 1: Traverse left subtree
    postorder(root->left);

    // Step 2: Traverse right subtree
    postorder(root->right);

    // Step 3: Visit the root node
    cout << root->data << " ";
}

int main()
{
    cout << endl;
    cout << "23P-0643" << endl;

    Node *A = newNode(30);
    Node *B = newNode(20);
    Node *C = newNode(90);
    Node *D = newNode(9);
    Node *E = newNode(29);
    Node *F = newNode(120);
    Node *G = newNode(50);
    Node *H = newNode(100);

    A->left = B;
    A->right = C;
    B->left = D;
    B->right = E;
    C->left = G;
    C->right = F;
    F->left = H;

    cout << "Postorder Traversal (Left → Right → Root):\n";

    cout << "\n23P-0643\n";
    postorder(A);

    return 0;
}
