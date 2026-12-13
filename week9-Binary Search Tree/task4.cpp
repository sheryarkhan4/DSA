#include <iostream>
using namespace std;

struct Product
{
    int productID;
    int quantity;
    Product *left;
    Product *right;

    Product(int id, int qty) : productID(id), quantity(qty), left(nullptr), right(nullptr) {}
};

class InventoryBST
{
private:
    Product *root;

    Product *insertHelper(Product *node, int id, int qty)
    {
        if (node == nullptr)
            return new Product(id, qty);

        if (id < node->productID)
            node->left = insertHelper(node->left, id, qty);
        else if (id > node->productID)
            node->right = insertHelper(node->right, id, qty);

        return node;
    }

    Product *searchHelper(Product *node, int id)
    {
        if (node == nullptr || node->productID == id)
            return node;

        if (id < node->productID)
            return searchHelper(node->left, id);

        return searchHelper(node->right, id);
    }

    void findMaxQuantityHelper(Product *node, int &maxQty, int &maxID)
    {
        if (node == nullptr)
            return;

        if (node->quantity > maxQty)
        {
            maxQty = node->quantity;
            maxID = node->productID;
        }

        findMaxQuantityHelper(node->left, maxQty, maxID);
        findMaxQuantityHelper(node->right, maxQty, maxID);
    }

    void inorderHelper(Product *node)
    {
        if (node == nullptr)
            return;

        inorderHelper(node->left);
        cout << "ID: " << node->productID << ", Quantity: " << node->quantity << endl;
        inorderHelper(node->right);
    }

public:
    InventoryBST() : root(nullptr) {}

    void insert(int id, int qty)
    {
        root = insertHelper(root, id, qty);
        cout << "Product " << id << " inserted with quantity " << qty << endl;
    }

    Product *search(int id)
    {
        return searchHelper(root, id);
    }

    void updateQuantity(int id, int newQty)
    {
        Product *product = search(id);

        if (product != nullptr)
        {
            product->quantity = newQty;
            cout << "Product " << id << " quantity updated to " << newQty << endl;
        }
        else
        {
            cout << "Product " << id << " not found!" << endl;
        }
    }

    void displayProduct(int id)
    {
        Product *product = search(id);

        if (product != nullptr)
        {
            cout << "Product ID: " << id << ", Quantity: " << product->quantity << endl;
        }
        else
        {
            cout << "Product " << id << " not found!" << endl;
        }
    }

    void getMaxQuantityProduct()
    {
        if (root == nullptr)
        {
            cout << "Inventory is empty!" << endl;
            return;
        }

        int maxQty = -1;
        int maxID = -1;

        findMaxQuantityHelper(root, maxQty, maxID);

        cout << "Product with highest quantity:" << endl;
        cout << "ID: " << maxID << ", Quantity: " << maxQty << endl;
    }

    void displayInventory()
    {
        if (root == nullptr)
        {
            cout << "Inventory is empty!" << endl;
            return;
        }

        cout << "\nCurrent Inventory:" << endl;
        inorderHelper(root);
    }
};

int main()
{
    InventoryBST inventory;
    int choice, id, qty;

    while (true)
    {
        cout << "\n23P-0643" << endl;
        cout << "\n=== Inventory Management System ===" << endl;
        cout << "1. Insert Product" << endl;
        cout << "2. Search Product" << endl;
        cout << "3. Update Quantity" << endl;
        cout << "4. Display All Products" << endl;
        cout << "5. Get Product with Highest Quantity" << endl;
        cout << "6. Exit" << endl;
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            cout << "Enter Product ID: ";
            cin >> id;
            cout << "Enter Quantity: ";
            cin >> qty;
            inventory.insert(id, qty);
            break;

        case 2:
            cout << "Enter Product ID to search: ";
            cin >> id;
            inventory.displayProduct(id);
            break;

        case 3:
            cout << "Enter Product ID: ";
            cin >> id;
            cout << "Enter New Quantity: ";
            cin >> qty;
            inventory.updateQuantity(id, qty);
            break;

        case 4:
            inventory.displayInventory();
            break;

        case 5:
            inventory.getMaxQuantityProduct();
            break;

        case 6:
            cout << "Exiting..." << endl;
            return 0;

        default:
            cout << "Invalid choice! Please try again." << endl;
        }
    }

    return 0;
}