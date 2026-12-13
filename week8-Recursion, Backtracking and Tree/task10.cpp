#include <iostream>
using namespace std;

struct Node
{
    int data;
    Node *left;
    Node *right;
};

// Function to create a new node
Node *newNode(int value)
{
    Node *node = new Node;
    node->data = value;
    node->left = node->right = nullptr;
    return node;
}

// Recursive function for Inorder Traversal
void inorder(Node *root)
{
    if (root == nullptr)
        return;
    inorder(root->left);

    // Step 2: Visit current node (Root)
    cout << root->data << " ";

    inorder(root->right);
}

int main()
{
    cout << endl;
    cout << "23P-0643" << endl;

    Node *A = newNode(40);
    Node *B = newNode(30);
    Node *C = newNode(50);
    Node *D = newNode(25);
    Node *E = newNode(35);
    Node *F = newNode(45);
    Node *G = newNode(60);
    Node *H = newNode(15);
    Node *I = newNode(28);
    Node *J = newNode(55);
    Node *K = newNode(70);

    // Linking the nodes to match the given tree
    A->left = B;
    A->right = C;

    B->left = D;
    B->right = E;

    D->left = H;
    D->right = I;

    C->left = F;
    C->right = G;

    G->left = J;
    G->right = K;

    cout << "Inorder Traversal (Left → Root → Right):\n\n";
    cout << "23P-0643\n";
    inorder(A);

    cout << "\n\nFinal Inorder Sequence: 15 25 28 30 35 40 45 50 55 60 70\n";

    return 0;
}
