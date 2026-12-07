    #include <iostream>
using namespace std;

class ShoppingCart {
private:
    int products[50];  // maximum 50 products
    int length;        // current number of products

public:
    ShoppingCart() {
        length = 0;    // cart starts empty
    }

    bool isFull() {
        return length == 50;
    }

    bool isEmpty() {
        return length == 0;
    }

    // 1. Insert product at end
    void insertEnd(int productID) {
        if (isFull()) {
            cout << "Cart is full! Cannot add product " << productID << ".\n";
            return;
        }
        products[length] = productID;
        length++;
        cout << "Product " << productID << " added at the end of cart.\n";
    }

    // 2. Insert product at specific position
    void insertAtPosition(int productID, int pos) {
        if (isFull()) {
            cout << "Cart is full! Cannot insert product.\n";
            return;
        }
        if (pos < 0 || pos > length) {
            cout << "Invalid position! Use 0 to " << length << ".\n";
            return;
        }
        for (int i = length; i > pos; i--) {
            products[i] = products[i - 1];
        }
        products[pos] = productID;
        length++;
        cout << "Product " << productID << " inserted at position " << pos << ".\n";
    }

    // 3. Delete product by ID
    void deleteProduct(int productID) {
        if (isEmpty()) {
            cout << "Cart is empty! Nothing to delete.\n";
            return;
        }
        int index = -1;
        for (int i = 0; i < length; i++) {
            if (products[i] == productID) {
                index = i;
                break;
            }
        }
        if (index == -1) {
            cout << "Product " << productID << " not found in cart.\n";
            return;
        }
        for (int i = index; i < length - 1; i++) {
            products[i] = products[i + 1];
        }
        length--;
        cout << "Product " << productID << " removed from cart.\n";
    }

    // 4. Sort cart (ascending order)
    void sortCart() {
        if (isEmpty()) {
            cout << "Cart is empty! Nothing to sort.\n";
            return;
        }
        for (int i = 0; i < length - 1; i++) {
            for (int j = i + 1; j < length; j++) {
                if (products[i] > products[j]) {
                    int temp = products[i];
                    products[i] = products[j];
                    products[j] = temp;
                }
            }
        }
        cout << "Cart sorted in ascending order.\n";
    }

    // 5. Reverse cart
    void reverseCart() {
        if (isEmpty()) {
            cout << "Cart is empty! Nothing to reverse.\n";
            return;
        }
        for (int i = 0; i < length / 2; i++) {
            int temp = products[i];
            products[i] = products[length - 1 - i];
            products[length - 1 - i] = temp;
        }
        cout << "Cart reversed.\n";
    }

    // 6. Display products
    void displayCart() {
        if (isEmpty()) {
            cout << "Cart is empty.\n";
            return;
        }
        cout << "Products in cart: ";
        for (int i = 0; i < length; i++) {
            cout << products[i] << " ";
        }
        cout << endl;
    }
};

int main() {
    ShoppingCart cart;
    int choice, productID, pos;

    do {
        cout << "\n===== Shopping Cart Menu =====\n";
        cout << "1. Insert Product at End\n";
        cout << "2. Insert Product at Position\n";
        cout << "3. Delete Product\n";
        cout << "4. Sort Cart\n";
        cout << "5. Reverse Cart\n";
        cout << "6. Display Cart\n";
        cout << "7. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            cout << "Enter product ID: ";
            cin >> productID;
            cart.insertEnd(productID);
            break;
        case 2:
            cout << "Enter product ID: ";
            cin >> productID;
            cout << "Enter position (0 = first): ";
            cin >> pos;
            cart.insertAtPosition(productID, pos);
            break;
        case 3:
            cout << "Enter product ID to delete: ";
            cin >> productID;
            cart.deleteProduct(productID);
            break;
        case 4:
            cart.sortCart();
            break;
        case 5:
            cart.reverseCart();
            break;
        case 6:
            cart.displayCart();
            break;
        case 7:
            cout << "Exiting system...\n";
            break;
        default:
            cout << "Invalid choice! Try again.\n";
        }

    } while (choice != 7);

    return 0;
}
