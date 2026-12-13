#include <iostream>
using namespace std;

struct Node
{
    char data;
    Node *left;
    Node *right;
};
// for newnode
Node *newNode(char value)
{
    Node *node = new Node;
    node->data = value;
    node->left = node->right = nullptr;
    return node;
}

void preorder(Node *root)
{
    if (root == nullptr)
        return;

    // 1- Visit the root node first
    cout << root->data << " ";

    // 2-Move to the left subtree
    preorder(root->left);

    // 3: Move to the right subtree
    preorder(root->right);
}

int main()
{

    cout << endl;
    cout << "23P-0643" << endl;
    Node *A = newNode('A');
    Node *B = newNode('B');
    Node *C = newNode('C');
    Node *D = newNode('D');
    Node *E = newNode('E');
    Node *F = newNode('F');
    Node *G = newNode('G');
    Node *H = newNode('H');

    A->left = B;
    A->right = C;
    B->left = D;
    B->right = E;
    C->right = F;
    E->left = G;
    E->right = H;

    cout << "Preorder Traversal (Root → Left → Right):\n";

    /*
       The traversal works as follows:
       1. Start with A -> print A
       2. Move left to B-> print B
       3. Move left to D-> print D (no children -> backtrack)
       4. Back to B, move right to E-> print E
       5. Move left to G print G (backtrack)
       6. Move right to H → print H (backtrack to E -> B -> A)
       7. From A, move right to C -> print C
       8. Move right to F -> print F
       End of traversal
    */
    cout << endl;
    cout << "23P-0643" << endl;
    preorder(A);
    return 0;
}
