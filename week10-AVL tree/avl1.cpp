#include <iostream>
using namespace std;

struct Student
{
    int rollNumber;
    Student *left;
    Student *right;
    int height;

    Student(int roll) : rollNumber(roll), left(nullptr), right(nullptr), height(1) {}
};

class AVLTree
{
private:
    Student *root;

    int max(int a, int b)
    {
        if (a > b)
        {
            return a;
        }
        else
            return b;
    }

    int getHeight(Student *node)
    {
        return node ? node->height : 0;
    }

    int getBalance(Student *node)
    {
        return node ? getHeight(node->left) - getHeight(node->right) : 0;
    }

    void updateHeight(Student *node)
    {
        if (node)
        {
            node->height = 1 + max(getHeight(node->left), getHeight(node->right));
        }
    }

    Student *leftRotate(Student *x)
    {
        cout << "Performing left rotation on node " << x->rollNumber << endl;
        Student *y = x->right;
        Student *T2 = y->left;

        y->left = x;
        x->right = T2;

        updateHeight(x);
        updateHeight(y);

        return y;
    }

    Student *rightRotate(Student *y)
    {
        cout << "Performing right rotation on node " << y->rollNumber << endl;
        Student *x = y->left;
        Student *T2 = x->right;

        x->right = y;
        y->left = T2;

        updateHeight(y);
        updateHeight(x);

        return x;
    }

    Student *insert(Student *node, int rollNumber)
    {
        if (!node)
        {
            cout << "Inserting " << rollNumber << " as new node" << endl;
            return new Student(rollNumber);
        }

        if (rollNumber < node->rollNumber)
        {
            cout << rollNumber << " < " << node->rollNumber << ", going left" << endl;
            node->left = insert(node->left, rollNumber);
        }
        else if (rollNumber > node->rollNumber)
        {
            cout << rollNumber << " > " << node->rollNumber << ", going right" << endl;
            node->right = insert(node->right, rollNumber);
        }
        else
        {
            return node;
        }

        updateHeight(node);

        int balance = getBalance(node);
        cout << "Node " << node->rollNumber << ": height=" << node->height
             << ", balance=" << balance << endl;

        if (balance > 1 && rollNumber < node->left->rollNumber)
        {
            cout << "Left-Left case detected at node " << node->rollNumber << endl;
            return rightRotate(node);
        }

        if (balance < -1 && rollNumber > node->right->rollNumber)
        {
            cout << "Right-Right case detected at node " << node->rollNumber << endl;
            return leftRotate(node);
        }

        if (balance > 1 && rollNumber > node->left->rollNumber)
        {
            cout << "Left-Right case detected at node " << node->rollNumber << endl;
            node->left = leftRotate(node->left);
            return rightRotate(node);
        }

        if (balance < -1 && rollNumber < node->right->rollNumber)
        {
            cout << "Right-Left case detected at node " << node->rollNumber << endl;
            node->right = rightRotate(node->right);
            return leftRotate(node);
        }

        return node;
    }

    void inorder(Student *node)
    {
        if (node)
        {
            inorder(node->left);
            cout << "Roll: " << node->rollNumber << " (h=" << node->height << ") ";
            inorder(node->right);
        }
    }

public:
    AVLTree() : root(nullptr) {}

    void insert(int rollNumber)
    {
        cout << "\n=== Inserting student with roll number " << rollNumber << " ===" << endl;
        root = insert(root, rollNumber);
    }

    void display()
    {
        cout << "\nInorder traversal: ";
        inorder(root);
        cout << endl;
    }

    int getTreeHeight()
    {
        return getHeight(root);
    }
};

int main()
{
    AVLTree tree;
    cout << "\n23P-0643" << endl;
    // Insert initial students
    cout << "Building initial AVL tree with students:" << endl;
    tree.insert(10);
    tree.insert(20);
    tree.insert(30);
    tree.insert(40);
    tree.insert(50);

    cout << "\n"
         << string(60, '=') << endl;
    cout << "INITIAL TREE (before inserting roll number 15):" << endl;
    cout << string(60, '=') << endl;
    tree.display();

    // Insert new student with roll number 15
    cout << "\n"
         << string(60, '=') << endl;
    cout << "INSERTING NEW STUDENT WITH ROLL NUMBER 15:" << endl;
    cout << string(60, '=') << endl;
    tree.insert(15);

    cout << "\n"
         << string(60, '=') << endl;
    cout << "FINAL TREE (after inserting roll number 15):" << endl;
    cout << string(60, '=') << endl;
    tree.display();

    cout << "\n=== ANSWER ===" << endl;
    cout << "Height of AVL tree after insertion: " << tree.getTreeHeight() << endl;

    return 0;
}